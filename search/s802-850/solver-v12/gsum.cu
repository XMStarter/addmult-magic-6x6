// gsum.cu (v7): CUDA port of the 6a pair solver (step446/filtered + large-groups + round2, mode --pairs).
// Usage: gsum PAIRSFILE M        lines of the file: "S P"
//
// The host builds each group exactly as sum.cpp --pairs does (same divisor enumeration, same
// value order, same arrange()), and lists every start(r,c) call of Engine<K>::solve().
// Each start is an independent search. On the GPU one warp takes one start and runs the
// local engine of local.hpp (compact re-indexing of rows, columns and diagonals + diagonal-pair
// filter at depth >= 2) as an iterative depth-first search. Bit sets of the local engine are
// spread over the 32 lanes (word t*32+lane of a set lives in lane "lane", register t).
// The search visits the same nodes in the same order as Local<LW>::dfs, so the counters
// calls / nodes / leaves equal those of the CPU solver whenever the CPU also uses the local
// engine (groups of more than 1536 lines, or any group with -DLOCAL_MIN_K=1).
//
// Sizes: local sets up to 1024*W lines with W = 1, 2, 4, 8 (a start whose sets do not fit is
// passed to the next W); groups up to 32768 lines; at most 64*MASKW-1 distinct values (MASKW=4 by default; -DMASKW=8 for up to 511).
// v9 (22.12.2026): any value may be a pivot (ALLPIV, fewer starts).
// v8 (22.12.2026): diagonal-cells test in the filter (every value of both diagonals needs a placed or candidate
// row and column crossing both diagonals once), filter from depth 1 (FILTER_DEPTH), MC=10 cells in registers.
// Counters equal the CPU solver with the same change (6a-filter-ideas/diagcells.patch, LOCAL_MIN_K=1).
// v7: diagonal sets get their own width WD (1024 lines are enough below W=8), the filter keeps
// its fallback masks out of the hot loop, and the host builds the next pair while the GPU
// searches the current one (GNOPIPE=1 turns that off).
#ifndef ALLPIV
#define ALLPIV 1
#endif
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <cstring>
#include <cmath>
#include <vector>
#include <algorithm>
#include <chrono>
#include <climits>
#include <future>
#include <string>
#include <unistd.h>
using namespace std;
typedef unsigned long long u64;
typedef uint32_t u32;
typedef unsigned __int128 W128;

#define CK(x) do{cudaError_t e_=(x); if(e_!=cudaSuccess){fprintf(stderr,"CUDA %s at %s:%d\n",cudaGetErrorString(e_),__FILE__,__LINE__); exit(3);} }while(0)

constexpr int MAXS=2000;
#ifndef MASKW
#define MASKW 4
#endif
constexpr int NV=64*MASKW;
constexpr int MAXN=32768;
constexpr int MAXLVL=12;

// ---------------------------------------------------------------- value masks (256 bits)
struct DM{u64 m[MASKW];};
__host__ __device__ inline int pc64(u64 x){
#ifdef __CUDA_ARCH__
  return __popcll(x);
#else
  return __builtin_popcountll(x);
#endif
}
__host__ __device__ inline int ctz64(u64 x){
#ifdef __CUDA_ARCH__
  return __ffsll((long long)x)-1;
#else
  return __builtin_ctzll(x);
#endif
}
__host__ __device__ inline DM dzero(){DM r;for(int j=0;j<MASKW;j++)r.m[j]=0;return r;}
__host__ __device__ inline DM dbit(int i){DM r=dzero();r.m[i>>6]=1ULL<<(i&63);return r;}
__host__ __device__ inline DM operator&(const DM&a,const DM&b){DM r;for(int j=0;j<MASKW;j++)r.m[j]=a.m[j]&b.m[j];return r;}
__host__ __device__ inline DM operator|(const DM&a,const DM&b){DM r;for(int j=0;j<MASKW;j++)r.m[j]=a.m[j]|b.m[j];return r;}
__host__ __device__ inline DM operator~(const DM&a){DM r;for(int j=0;j<MASKW;j++)r.m[j]=~a.m[j];return r;}
__host__ __device__ inline DM&operator|=(DM&a,const DM&b){for(int j=0;j<MASKW;j++)a.m[j]|=b.m[j];return a;}
__host__ __device__ inline bool dany(const DM&a){u64 x=0;for(int j=0;j<MASKW;j++)x|=a.m[j];return x!=0;}
__host__ __device__ inline int dpc(const DM&a){int c=0;for(int j=0;j<MASKW;j++)c+=pc64(a.m[j]);return c;}
__host__ __device__ inline int dpos(const DM&a){for(int j=0;j<MASKW;j++)if(a.m[j])return j*64+ctz64(a.m[j]);return -1;}
__host__ __device__ inline int dtake(DM&a){for(int j=0;j<MASKW;j++)if(a.m[j]){int i=ctz64(a.m[j]);a.m[j]&=a.m[j]-1;return j*64+i;}return -1;}
__host__ __device__ inline bool dgt(const DM&a,const DM&b){for(int j=MASKW-1;j>=0;j--)if(a.m[j]!=b.m[j])return a.m[j]>b.m[j];return false;}

// ---------------------------------------------------------------- host: group construction (sum.cpp / order.hpp)
struct Line{int a[6];};
struct HCode{DM mask;int i[6];};
static int S,M;static u64 currP;
static int lp[MAXS+1];
static int val[NV],id[MAXS+1];static bool pivot[NV];
static HCode codes[MAXN];

static int arrange(const vector<Line>&a,int n,int sz){
   static int next[MAXN*6];static bool gone[MAXN];
   int first[NV]{},degree[NV]{};
   fill(gone,gone+n,false);
   int list[NV],nchoices=0,queue[NV],head=0,tail=0;
   for(int i=0;i<n;i++)for(int j=0;j<6;j++){
      int x=id[a[i].a[j]],p=i*6+j;
      next[p]=first[x];first[x]=p+1;degree[x]++;
   }
   bool include_low=false;
   if(n>1000){
      int covered=0;
      for(const Line &t:a)covered+=t.a[5]>=M;
      include_low=20*covered>=9*n;
   }
   for(int x=0;x<sz;x++){
      pivot[x]=false;
#if ALLPIV
      list[nchoices++]=x;   // any value may be a pivot (22.12.2026): fewer starts, the same solutions
#else
      if(val[x]>=M||(include_low&&degree[x]<=100))list[nchoices++]=x;
#endif
      if(degree[x]==1)queue[tail++]=x;
   }
   auto encode=[&](int dst,int i,int lead){
      auto &b=codes[dst]; b.mask=dzero();
      for(int k=0;k<6;k++){
         int x=id[a[i].a[k]];b.i[k]=x;b.mask|=dbit(x);
      }
      swap(b.i[5],b.i[lead]);
   };
   int end=n,keep=0;
   for(;;){
      int x;
      if(head!=tail){
         x=queue[head++];
         if(!degree[x])continue;
      }else{
         x=-1;bool tall=false;
         long long best=LLONG_MAX;
         for(int u=0;u<nchoices;u++){
            int y=list[u];if(!degree[y])continue;
            if(val[y]>=M)tall=true;
            long long score=degree[y];
            if(n>500){
               score=0;
               for(int k=first[y];k;k=next[k-1]){
                  int i=(k-1)/6;
                  if(gone[i])continue;
                  int a1=INT_MAX,a2=INT_MAX;
                  for(int z:a[i].a)if(z!=val[y]){
                    int f=degree[id[z]];
                    if(f<a1)a2=a1,a1=f;
                    else if(f<a2)a2=f;
                  }
                  score+=a1*a2;
               }
            }
            if(score<best)x=y,best=score;
         }
         if(!tall)break;
         pivot[x]=true;
         if(!keep)keep=end;
      }
      for(int k=first[x];k;k=next[k-1]){
         int i=(k-1)/6;
         if(gone[i])continue;
         gone[i]=1;
         --end;if(keep)encode(end,i,(k-1)%6);
         for(int y:a[i].a){
            int z=id[y];
            if(--degree[z]==1)queue[tail++]=z;
         }
      }
   }
   if(!keep)return 0;
   for(int i=0;i<n;i++)if(!gone[i])encode(--end,i,5);
   return keep;
}

static vector<int> pdiv;static vector<Line> pout;
static void pairs_rec(int start,int k,int sum,u64 R,int*cur){
 int r=6-k,rem=S-sum;
 if(r==1){
   if(R==u64(rem)&&rem>cur[k-1]&&rem<=S-15&&6*lp[rem]<=S-15){cur[5]=rem;Line q;copy_n(cur,6,q.a);pout.push_back(q);}
   return;
 }
 for(int i=start;i<(int)pdiv.size();i++){
   int d=pdiv[i];
   if(r*d+r*(r-1)/2>rem)break;
   if(R%d)continue;
   cur[k]=d;pairs_rec(i+1,k+1,sum+d,R/d,cur);
 }
}

// ---------------------------------------------------------------- device data
__constant__ int c_val[NV];
struct Counters{unsigned long long calls,ac,branch,nodes,leaves,pruned,dpruned,windows,overflow;};
struct Params{
  int n,sz,nw,M,S; u64 P;
  const u32*gInc;      // sz rows of nw words: line i contains value v
  const DM*cmask;      // n masks
  const int*cval;      // n*6 value ids (codes[].i)
  const int*tasks;     // 3 ints per task: r, c, end of limit
  int ntasks;
  int*next;            // work counter
  int*ovf;int*novf;    // tasks that do not fit, passed to the next W
  u32*scratch;size_t perWarp;
  u32 genBase;
  Counters*cnt;
  int*solved;int*solution; // solution: S, P lo, P hi, 36 values
};

__device__ __forceinline__ int lane(){return threadIdx.x&31;}
#define FULL 0xffffffffu

template<int W> struct L{
  u32 w[W];
  __device__ __forceinline__ static L zero(){L r;
#pragma unroll
    for(int t=0;t<W;t++)r.w[t]=0;return r;}
  // rows are stored with stride cw words (cw <= 32*W); words >= cw read as 0
  __device__ __forceinline__ static L load(const u32*p,int cw){L r;int ln=lane();
#pragma unroll
    for(int t=0;t<W;t++){int wi=t*32+ln;r.w[t]=wi<cw?p[wi]:0u;}return r;}
  __device__ __forceinline__ void store(u32*p,int cw)const{int ln=lane();
#pragma unroll
    for(int t=0;t<W;t++){int wi=t*32+ln;if(wi<cw)p[wi]=w[t];}}
  __device__ __forceinline__ static L first(int n){L r;int ln=lane();
#pragma unroll
    for(int t=0;t<W;t++){int b=n-(t*32+ln)*32;r.w[t]=b>=32?~0u:(b<=0?0u:((1u<<b)-1));}return r;}
  __device__ __forceinline__ static L above(int u){L r;int ln=lane(),wu=u>>5;
#pragma unroll
    for(int t=0;t<W;t++){int wi=t*32+ln;r.w[t]=wi>wu?~0u:(wi<wu?0u:((u&31)==31?0u:(~0u<<((u&31)+1))));}return r;}
  __device__ __forceinline__ L operator&(const L&z)const{L r;
#pragma unroll
    for(int t=0;t<W;t++)r.w[t]=w[t]&z.w[t];return r;}
  __device__ __forceinline__ L operator|(const L&z)const{L r;
#pragma unroll
    for(int t=0;t<W;t++)r.w[t]=w[t]|z.w[t];return r;}
  __device__ __forceinline__ L operator~()const{L r;
#pragma unroll
    for(int t=0;t<W;t++)r.w[t]=~w[t];return r;}
  __device__ __forceinline__ bool any()const{u32 x=0;
#pragma unroll
    for(int t=0;t<W;t++)x|=w[t];return __any_sync(FULL,x!=0);}
  __device__ __forceinline__ int size()const{int s=0;
#pragma unroll
    for(int t=0;t<W;t++)s+=__popc(w[t]);return __reduce_add_sync(FULL,s);}
  // lowest set bit removed and returned, -1 if empty
  __device__ __forceinline__ int pop(){
#pragma unroll
    for(int t=0;t<W;t++){
      u32 b=__ballot_sync(FULL,w[t]!=0);
      if(b){int ln=__ffs(b)-1;u32 x=__shfl_sync(FULL,w[t],ln);int bit=__ffs(x)-1;if(lane()==ln)w[t]&=w[t]-1;return (t*32+ln)*32+bit;}
    }
    return -1;
  }
  __device__ __forceinline__ void set(int u){int wi=u>>5,ln=lane();
#pragma unroll
    for(int t=0;t<W;t++)if(t*32+ln==wi)w[t]|=1u<<(u&31);}
};

// ---------------------------------------------------------------- window / blocks (blocks.hpp)
struct Dev{ // per-warp scalar counters (identical in all lanes)
  u64 nodes,leaves,pruned,dpruned,windows;
};
// Per-warp uniform state, kept once per warp in shared memory (every lane writes the same values).
struct Uni{
  DM row[6],col[6];
  DM fR[MAXLVL],fT[MAXLVL];
  int fh[MAXLVL],fv[MAXLVL];bool fRow[MAXLVL];
};
__device__ inline W128 pw(W128 t,int n){W128 z=1;for(int k=0;k<n;k++)z*=t;return z;}
__device__ inline bool feasible(int m,int s,W128 z){
   if(m<0||m>9||s<m*(m+1)/2||z==0)return false;
   if(!m)return s==0&&z==1;
   if(m==1)return W128(s)==z;
   if((z&1) && (m-s)%2!=0)return false;
   if(z*pw(m,m)>pw(s,m))return false;
   if(m==2){
      int d=s*s-4*int(z);int t=(int)sqrt((double)d);
      return t>0&&t*t==d;
   }
   return true;
}
__device__ inline bool checkBlock(DM center,DM off){
   int s=0;W128 b=1;
   while(dany(center)){int v=c_val[dtake(center)];s+=v;b*=v;}
   b=b*b;s*=2;int m=8-dpc(off);
   W128 v=1;
   while(dany(off)){int x=c_val[dtake(off)];s-=x;v*=x;}
   return b%v==0&&feasible(m,s,b/v);
}
__device__ bool side(const DM*H,int h,const DM*V,int v,DM D,DM Hset){
    for(int i=0;i<v;i++){
        DM corners=V[i]&D;
        if(dpc(corners&Hset)!=2)continue;
        DM block=dzero();
        for(int j=0;j<h;j++)if(dany(H[j]&corners))block|=H[j]&D;
        DM off=dzero();int mate=-1;
        for(int j=0;j<v;j++)if(j!=i){
            int n=dpc(block&V[j]);
            if(n==2)mate=j;
            if(n==1)return false;
            if(n==0){
                DM known=V[j]&~D;
                for(int k=0;k<h;k++)if(dany(H[k]&corners))known=known&~H[k];
                off|=known;
            }
        }
        if(mate>=0){
            for(int j=0;j<h;j++)if(!dany(H[j]&corners))
                off|=H[j]&~D&~V[i]&~V[mate];
        }
        if(!checkBlock(block,off))return false;
    }
    return true;
}
__device__ __noinline__ bool window(Dev&s,const Uni&u,int open,DM d,DM e){
    ++s.windows;
    DM H[6],V[6],A=u.row[0],C=u.col[0]; H[0]=A;V[0]=C;
    int h=1,v=1;
    for(int k=0;k<5;k++){
       if(!(open>>k&1)){H[h++]=u.row[k+1];A|=u.row[k+1];}
       if(!(open>>(k+5)&1)){V[v++]=u.col[k+1];C|=u.col[k+1];}
    }
    DM D=d|e;
    if(!side(H,h,V,v,D,A)||!side(V,v,H,h,D,C))return false;
    DM a=A&C,b=D&~(A|C);
    int m=dpc(a)-dpc(b),sm=0;
    W128 z=1,w=1;
    while(dany(a)){int x=c_val[dtake(a)];sm+=x;z*=x;}
    while(dany(b)){int x=c_val[dtake(b)];sm-=x;w*=x;}
    if(z%w||!feasible(m,sm,z/w))return false;
    return true;
}

__constant__ Params c_P;
// ---------------------------------------------------------------- local engine on one warp
// Eng<W,WD>: rows/columns (sets A, C) up to 1024*W lines, diagonals (set D) up to 1024*WD lines.
// Diagonal sets are much smaller than row/column sets (at S=1200: D <= 344 while A, C reach 2000),
// so the hot diagonal loops of the filter work on one word per lane even for wide A, C.
// Relations of rows/columns and of diagonals are cached per start (as local.hpp does), lazily.
// Filter cells kept in registers: up to MC cells on each side (columns needed / rows needed), W <= 2.
#ifndef FILTER_DEPTH
#define FILTER_DEPTH 1
#endif
#ifndef DIAGCELLS
#define DIAGCELLS 1
#endif
#ifndef MC
#define MC 10
#endif
#ifdef FILT_NOINLINE
#define FILT_ATTR __noinline__
#else
#define FILT_ATTR
#endif
template<int W,int WD> struct Eng{
  using LA=L<W>;using LD=L<WD>;
  static constexpr int CAP=1024*W, CAPW=32*W, CAPD=1024*WD;
  static constexpr bool REGCELLS=W<=2;
  int cw0,cw1,cw2;     // words per row of sets A (rows), C (columns), D (diagonals)
  __device__ __forceinline__ int cwOf(int X)const{return X==0?cw0:(X==1?cw1:cw2);}
  u32*base;            // this warp's scratch
  u32 gen;
  Dev s;Uni*u;
  // layout (words): gmap[3][CAP], stamp[3][CAP], inc[3][NV][cw], rel[9][CAP][cw]
  //   rel: 0,1 rD[X]; 2,3 rS[X]; 4,5 rO[X]; 6 sepD; 7,8 crD[X]
  __device__ __forceinline__ int*gmap(int X)const{return (int*)base+X*CAP;}
  __device__ __forceinline__ u32*stamp(int X)const{return base+3*CAP+X*CAP;}
  __device__ __forceinline__ u32*incRowW(int X,int v)const{return base+6*CAP+size_t(X)*NV*CAPW+size_t(v)*cwOf(X);}
  __device__ __forceinline__ u32*relRow(int k,int i,int st)const{return base+6*CAP+size_t(3*NV)*CAPW+size_t(k)*CAP*CAPW+size_t(i)*st;}
  __device__ void init(u32*b,Uni*uu){base=b;u=uu;}
  // incidence rows: lI for A (X=0) and C (X=1), lID for D
  __device__ __forceinline__ LA lI(int X,int v)const{return LA::load(base+6*CAP+size_t(X)*NV*CAPW+size_t(v)*(X?cw1:cw0),X?cw1:cw0);}
  __device__ __forceinline__ LD lID(int v)const{return LD::load(base+6*CAP+size_t(2)*NV*CAPW+size_t(v)*cw2,cw2);}
  __device__ __forceinline__ LA lcross(int X,int g)const{
    const int*v=c_P.cval+6*g;
    LA any=lI(X,v[0]),two=LA::zero();
    for(int k=1;k<6;k++){LA uu=lI(X,v[k]);two=two|(any&uu);any=any|uu;}
    return any&~two;
  }
  __device__ __forceinline__ LA lany6(int X,int g)const{
    const int*v=c_P.cval+6*g;
    return lI(X,v[0])|lI(X,v[1])|lI(X,v[2])|lI(X,v[3])|lI(X,v[4])|lI(X,v[5]);
  }
  __device__ __forceinline__ LD lcrossD(int g)const{
    const int*v=c_P.cval+6*g;
    LD any=lID(v[0]),two=LD::zero();
    for(int k=1;k<6;k++){LD uu=lID(v[k]);two=two|(any&uu);any=any|uu;}
    return any&~two;
  }
  __device__ __forceinline__ LD lany6D(int g)const{
    const int*v=c_P.cval+6*g;
    return lID(v[0])|lID(v[1])|lID(v[2])|lID(v[3])|lID(v[4])|lID(v[5]);
  }
  __device__ __forceinline__ bool fresh(int X,int idx){
    int st=0;
    u32*sp=stamp(X)+idx;
    if(lane()==0)st=*sp!=gen;
    st=__shfl_sync(FULL,st,0);
    if(st&&lane()==0)*sp=gen;
    return st;
  }
  // row/column relations of local index idx in set X (0 rows, 1 columns)
  __device__ __forceinline__ void rel(int X,int idx){
    if(!fresh(X,idx))return;
    int g=gmap(X)[idx];
    lcrossD(g).store(relRow(X,idx,cw2),cw2);
    (~lany6(X,g)).store(relRow(2+X,idx,cwOf(X)),cwOf(X));
    lcross(1-X,g).store(relRow(4+X,idx,cwOf(1-X)),cwOf(1-X));
  }
  __device__ __forceinline__ LD getRD(int X,int idx)const{return LD::load(relRow(X,idx,cw2),cw2);}
  __device__ __forceinline__ LA getRS(int X,int idx)const{return LA::load(relRow(2+X,idx,cwOf(X)),cwOf(X));}
  __device__ __forceinline__ LA getRO(int X,int idx)const{return LA::load(relRow(4+X,idx,cwOf(1-X)),cwOf(1-X));}
  __device__ __forceinline__ void drel(int i){
    if(!fresh(2,i))return;
    int g=gmap(2)[i];
    (~lany6D(g)).store(relRow(6,i,cw2),cw2);
    lcross(0,g).store(relRow(7,i,cw0),cw0);
    lcross(1,g).store(relRow(8,i,cw1),cw1);
  }
  __device__ __forceinline__ LD getSep(int i)const{return LD::load(relRow(6,i,cw2),cw2);}
  __device__ __forceinline__ LA getCr(int X,int i)const{return LA::load(relRow(7+X,i,cwOf(X)),cwOf(X));}

  __device__ bool lmatch(const LD&v){
    LD it=v;
    for(int i;(i=it.pop())>=0;){drel(i);if((v&getSep(i)).any())return true;}
    return false;
  }
  __device__ __noinline__ bool lpossible(const LD&d,int open){
    LD iu=d;
    for(int uu;(uu=iu.pop())>=0;){
       drel(uu);
       LD t=d&getSep(uu)&LD::above(uu);
       for(int w;(w=t.pop())>=0;){
           if(window(s,*u,open,c_P.cmask[gmap(2)[uu]],c_P.cmask[gmap(2)[w]]))return true;
       }
    }
    ++s.pruned;return false;
  }
  // The two loops of the diagonal filter, for a given "every open cell is covered" test.
  // Diagonal cells (22.12.2026): every value of a diagonal of the solution lies in a row and in a column of the
  // solution, placed or a candidate crossing both diagonals once (gA, gC). One OR-reduction per test.
  __device__ __forceinline__ bool dcells(int dl,const DM&rows,const DM&cols,const LA&gA,const LA&gC){
#if DIAGCELLS
    const int*v=c_P.cval+6*gmap(2)[dl];
    u32 bits=0,need=0;
#pragma unroll
    for(int k=0;k<6;k++){
      const int y=v[k];
      if(!((rows.m[y>>6]>>(y&63))&1)){
        need|=1u<<k;const LA r=lI(0,y);u32 x=0;
#pragma unroll
        for(int t=0;t<W;t++)x|=gA.w[t]&r.w[t];
        bits|=(x?1u:0u)<<k;
      }
      if(!((cols.m[y>>6]>>(y&63))&1)){
        need|=1u<<(8+k);const LA r=lI(1,y);u32 x=0;
#pragma unroll
        for(int t=0;t<W;t++)x|=gC.w[t]&r.w[t];
        bits|=(x?1u:0u)<<(8+k);
      }
    }
    return (__reduce_or_sync(FULL,bits)&need)==need;
#else
    return true;
#endif
  }
  template<class Cov> __device__ __forceinline__ bool filterLoops(Cov covered,const DM&rows,const DM&cols,LA&A,LA&C,LD&diags,LA&cand,bool isRow){
    LD sv=LD::zero();
    {LD it=diags;for(int uu;(uu=it.pop())>=0;){drel(uu);LA ga=A&getCr(0,uu),gc=C&getCr(1,uu);if(covered(ga,gc)&&dcells(uu,rows,cols,ga,gc))sv.set(uu);}}
    LD kD=LD::zero();LA gA=LA::zero(),gC=LA::zero();
    LD iu=sv;
    for(int uu;(uu=iu.pop())>=0;){
      LD t=sv&getSep(uu)&LD::above(uu);
      if(!t.any())continue;
      LA au=A&getCr(0,uu),cu=C&getCr(1,uu);
      for(int w;(w=t.pop())>=0;){
        LA pa=au&getCr(0,w),pc=cu&getCr(1,w);
        if(covered(pa,pc)&&dcells(uu,rows,cols,pa,pc)&&dcells(w,rows,cols,pa,pc)){kD.set(uu);kD.set(w);gA=gA|pa;gC=gC|pc;}
      }
    }
    if(!kD.any())return false;
    diags=kD;A=gA;C=gC;cand=cand&(isRow?gA:gC);
    return true;
  }
  __device__ FILT_ATTR bool filter(DM rows,DM cols,LA&A,LA&C,LD&diags,LA&cand,bool isRow){
    const DM needC0=rows&~cols,needA0=cols&~rows;
    const int ncc=dpc(needC0),nca=dpc(needA0);
    if(REGCELLS&&ncc<=MC&&nca<=MC){
      // Cell rows in registers: bit i (columns) / 16+i (rows) of a lane mask, one OR-reduction per test.
      LA rc[REGCELLS?MC:1],ra[REGCELLS?MC:1];
      {DM nC=needC0,nA=needA0;
#pragma unroll
       for(int i=0;i<(REGCELLS?MC:1);i++){
         rc[i]=i<ncc?lI(1,dtake(nC)):LA::zero();
         ra[i]=i<nca?lI(0,dtake(nA)):LA::zero();
       }}
      const u32 need=((1u<<ncc)-1)|(((1u<<nca)-1)<<16);
      return filterLoops([&](const LA&gA,const LA&gC){
        u32 bits=0;
#pragma unroll
        for(int i=0;i<(REGCELLS?MC:1);i++){
          u32 xc=0,xa=0;
#pragma unroll
          for(int t=0;t<W;t++){xc|=gC.w[t]&rc[i].w[t];xa|=gA.w[t]&ra[i].w[t];}
          bits|=(xc?1u:0u)<<i;bits|=(xa?1u:0u)<<(16+i);
        }
        return __reduce_or_sync(FULL,bits)==need;
      },rows,cols,A,C,diags,cand,isRow);
    }
    const int m=max(ncc,nca);
    return filterLoops([&](const LA&gA,const LA&gC){
      DM nC=needC0,nA=needA0;
      for(int i=0;i<m;i++){
        if(i<ncc&&!(gC&lI(1,dtake(nC))).any())return false;
        if(i<nca&&!(gA&lI(0,dtake(nA))).any())return false;
      }
      return true;
    },rows,cols,A,C,diags,cand,isRow);
  }
  __device__ __noinline__ void verify(const LD&d){
    ++s.leaves;
    bool tall=false;
    for(int i=0;i<6&&!tall;i++){DM m=u->row[i];while(dany(m)){int x=dtake(m);if(c_val[x]>=c_P.M){tall=true;break;}}}
    if(!tall)return;
    LD id1=d;
    for(int i1;(i1=id1.pop())>=0;){
      DM dm=c_P.cmask[gmap(2)[i1]];
      int q[6];
      for(int i=0;i<6;i++)for(int j=0;j<6;j++)if(dany(dm&u->row[i]&u->col[j]))q[i]=j;
      LD id2=d;
      for(int i2;(i2=id2.pop())>=0;){
        DM em=c_P.cmask[gmap(2)[i2]];
        if(!(dgt(em,dm)&&!dany(em&dm)))continue;
        int perm[6];for(int i=0;i<6;i++)for(int j=0;j<6;j++)if(dany(em&u->row[i]&u->col[q[j]]))perm[i]=j;
        bool ok=true;
        for(int i=0;i<6;i++)if(perm[perm[i]]!=i)ok=false;
        if(!ok)continue;
        int ord[6],nn=0;
        for(int i=0;i<6;i++)if(i<perm[i]){ord[nn]=i;ord[5-nn++]=perm[i];}
        if(lane()==0&&atomicCAS(c_P.solved,0,1)==0){
          int*o=c_P.solution;o[0]=c_P.S;o[1]=int(c_P.P&0xffffffffu);o[2]=int(c_P.P>>32);
          int k=3;
          for(int a=0;a<6;a++)for(int b=0;b<6;b++)o[k++]=c_val[dpos(u->row[ord[a]]&u->col[q[ord[b]]])];
        }
        return;
      }
    }
  }

  // DFS frames: bit sets per lane (local memory), the rest in shared memory (Uni)
  LA fA[MAXLVL],fC[MAXLVL],fCand[MAXLVL];LD fD[MAXLVL];

  __device__ __forceinline__ void enter(int lvl){
    ++s.nodes;
    if(lvl>=FILTER_DEPTH&&!filter(u->fR[lvl],u->fT[lvl],fA[lvl],fC[lvl],fD[lvl],fCand[lvl],u->fRow[lvl])){++s.dpruned;fCand[lvl]=LA::zero();}
  }
  __device__ __forceinline__ void push(int nl,const LA&a,const LA&c,const LD&d,const LA&choice,DM R,DM T,int y,int x,bool which){
    fA[nl]=a;fC[nl]=c;fD[nl]=d;fCand[nl]=choice;u->fR[nl]=R;u->fT[nl]=T;u->fh[nl]=y;u->fv[nl]=x;u->fRow[nl]=which;
    __syncwarp();
  }
  __device__ void dfs(){
    int lvl=0;enter(0);
    while(lvl>=0){
      LA cand=fCand[lvl];
      int idx=cand.pop();
      if(idx<0){--lvl;continue;}
      fCand[lvl]=cand;
      const int depth=lvl,h=u->fh[lvl],v=u->fv[lvl];const bool isRow=u->fRow[lvl];
      const int own=isRow?0:1;
      rel(own,idx);
      LD d=fD[lvl]&getRD(own,idx);
      if(!d.any())continue;
      const DM rows=u->fR[lvl],cols=u->fT[lvl];
      const LA A=fA[lvl],C=fC[lvl];
      int y=h+isRow,x=v+!isRow;
      int open=(31&~((1<<(y-1))-1))|((31&~((1<<(x-1))-1))<<5);
      int g=gmap(own)[idx];
      if(depth<2){
        LA so=getRS(own,idx)&(isRow?A:C);
        LA cr=(isRow?C:A)&getRO(own,idx);
        LA a=isRow?so:cr,c=isRow?cr:so;
        if(!lmatch(d))continue;
        DM m=c_P.cmask[g];
        DM R=isRow?rows|m:rows,T=isRow?cols:cols|m;
        int cell[8];int nc=0;
        if(depth){
          DM n1=R&~T,n2=T&~R;
          while(nc<4){cell[nc++]=dtake(n1);}
          while(nc<8){cell[nc++]=dtake(n2);}
        }else{
          DM n1=isRow?(R&~T):(T&~R);
          while(nc<8){cell[nc++]=dtake(n1);}
        }
        const int uf=depth||isRow?1:0,us=depth||!isRow?0:1;
        const LA&first=uf?c:a,&second=us?c:a;
        int best=INT_MAX,k=-1;
        for(int i=0;i<8;i++){
          int cnt=i<4?(lI(uf,cell[i])&first).size():(lI(us,cell[i])&second).size();
          if(cnt<best){best=cnt;k=i;}
        }
        if(best==0)continue;
        bool which=depth?k>=4:!isRow;
        LA choice=lI(which?0:1,cell[k])&(which?a:c);
        if(isRow)u->row[h]=m;else u->col[v]=m;
        push(lvl+1,a,c,d,choice,R,T,y,x,which);
        ++lvl;enter(lvl);
        continue;
      }
      int count=d.size();
      if(count<2)continue;
      DM m=c_P.cmask[g];
      DM R=isRow?rows|m:rows,T=isRow?cols:cols|m;
      auto ok=[&](DM need,const LA&can,int X){
        while(dany(need)){int l=dtake(need);if(!(can&lI(X,l)).any())return false;}
        return true;
      };
      LA a,c;
      int du=-1,dw=-1,dz=-1;
      if(count<=3){
         LD t=d;du=t.pop();dw=t.pop();
         if(count==3)dz=t.pop();
         drel(du);drel(dw);if(dz>=0)drel(dz);
      }
      auto good=[&](int X){
         LA cu=getCr(X,du),cwv=getCr(X,dw);
         LA gd=cu&cwv;
         if(dz>=0)gd=gd|((cu|cwv)&getCr(X,dz));
         return gd;
      };
      if(isRow){
         c=C&getRO(0,idx);
         if(count<=3)c=c&good(1);
         if(!ok(R&~T,c,1))continue;
         a=getRS(0,idx)&A;
         if(count<=3)a=a&good(0);
         if(!ok(T&~R,a,0))continue;
      }else{
         a=A&getRO(1,idx);
         if(count<=3)a=a&good(0);
         if(!ok(T&~R,a,0))continue;
         c=getRS(1,idx)&C;
         if(count<=3)c=c&good(1);
         if(!ok(R&~T,c,1))continue;
      }
      int best=INT_MAX;
      LA choice=LA::zero();bool which=false;
      auto cover=[&](DM need,const LA&can,bool direction,int X){
         while(dany(need)){
           int i=dtake(need);
           if(best>1){
             LA q=can&lI(X,i);
             int nq=q.size();
             if(nq<best)best=nq,choice=q,which=direction;
           }else return;
         }
      };
      if(isRow){cover(R&~T,c,false,1);cover(T&~R,a,true,0);}
      else{cover(T&~R,a,true,0);cover(R&~T,c,false,1);}
      if(!lmatch(d))continue;
      if(isRow)u->row[h]=m;else u->col[v]=m;
      __syncwarp();
      if(depth==3&&!lpossible(d,open))continue;
      if(open){
        push(lvl+1,a,c,d,choice,R,T,y,x,which);
        ++lvl;enter(lvl);
      }else verify(d);
    }
  }

  // compaction of one word per lane into a list; cnt is warp-uniform
  __device__ __forceinline__ void compact(u32 x,int wi,int*list,int&cnt){
    int c=__popc(x),inc_=c;
    for(int o=1;o<32;o<<=1){int y=__shfl_up_sync(FULL,inc_,o);if(lane()>=o)inc_+=y;}
    int off=cnt+inc_-c;
    while(x){int b=__ffs(x)-1;x&=x-1;if(off<CAP)list[off]=wi*32+b;off++;}
    cnt+=__shfl_sync(FULL,inc_,31);
  }
  // returns false if the sets do not fit (task goes to the next class)
  __device__ bool task(int r,int c,int lend,u64&calls,u64&ac,u64&branch){
    const int*vr=c_P.cval+6*r,*vc=c_P.cval+6*c;
    int na=0,nc=0,nd=0;
    for(int base=0;base<c_P.nw;base+=32){
      int wi=base+lane();u32 A=0,C=0,D=0;
      if(wi<c_P.nw){
        u32 anyr=0,twor=0,anyc=0,twoc=0;
        for(int k=0;k<6;k++){
          u32 x=c_P.gInc[size_t(vr[k])*c_P.nw+wi];twor|=anyr&x;anyr|=x;
          u32 y=c_P.gInc[size_t(vc[k])*c_P.nw+wi];twoc|=anyc&y;anyc|=y;
        }
        u32 crr=anyr&~twor,crc=anyc&~twoc;
        int b=lend-wi*32;u32 lim=b>=32?~0u:(b<=0?0u:((1u<<b)-1));
        D=lim&crr&crc;A=lim&crc&~anyr;C=lim&crr&~anyc;
      }
      compact(A,wi,gmap(0),na);compact(C,wi,gmap(1),nc);compact(D,wi,gmap(2),nd);
    }
    if(max(na,nc)>CAP||nd>CAPD||nd>CAP)return false;
    cw0=max(1,(na+31)>>5);cw1=max(1,(nc+31)>>5);cw2=max(1,(nd+31)>>5);
    __syncwarp();
    ++calls;
    // local incidence tables; each lane owns its words
    const int nX[3]={na,nc,nd};
    for(int X=0;X<3;X++){
      u32*T=incRowW(X,0);const int cX=cwOf(X);
      for(int t=0;t<W;t++){int wi=t*32+lane();if(wi<cX)for(int v=0;v<c_P.sz;v++)T[size_t(v)*cX+wi]=0;}
      for(int t=0;t<W;t++){
        int wi=t*32+lane();if(wi>=cX)continue;
        for(int b=0;b<32;b++){
          int k=wi*32+b;if(k>=nX[X])break;
          const int*cv=c_P.cval+6*gmap(X)[k];
          for(int q=0;q<6;q++)T[size_t(cv[q])*cX+wi]|=1u<<b;
        }
      }
    }
    __syncwarp();
    ++gen;
    if(!lmatch(LD::first(nd)))return true;
    ++ac;
    int best=INT_MAX,sel=-1;
    for(int i=0;i<5;i++){
      int pa=lI(0,vc[i]).size(),z=lI(1,vr[i]).size();
      if(!pa||!z)return true;
      if(pa<best)best=pa,sel=i;
      if(z<best)best=z,sel=i+5;
    }
    u->row[0]=c_P.cmask[r];u->col[0]=c_P.cmask[c];
    ++branch;
    LA q=sel<5?lI(0,vc[sel]):lI(1,vr[sel-5]);
    push(0,LA::first(na),LA::first(nc),LD::first(nd),q,u->row[0],u->col[0],1,1,sel<5);
    dfs();
    return true;
  }
};

// MINB=3: at most 168 registers, 12 warps per SM (fastest on RTX 4090, round 6)
#ifndef MINB
#define MINB 3
#endif
template<int W,int WD> __global__ void __launch_bounds__(128,MINB) kern(){
  const Params&P=c_P;
  __shared__ Uni uni[4];
  const int warp=(blockIdx.x*blockDim.x+threadIdx.x)>>5;
  Eng<W,WD> e;
  e.init(P.scratch+size_t(warp)*P.perWarp,&uni[threadIdx.x>>5]);
  e.gen=P.genBase;
  e.s.nodes=e.s.leaves=e.s.pruned=e.s.dpruned=e.s.windows=0;
  u64 calls=0,ac=0,branch=0,ovf=0;
  for(;;){
    int t=0;
    if(lane()==0)t=atomicAdd(P.next,1);
    t=__shfl_sync(FULL,t,0);
    if(t>=P.ntasks)break;
    int r=P.tasks[3*t],c=P.tasks[3*t+1],lend=P.tasks[3*t+2];
    if(!e.task(r,c,lend,calls,ac,branch)){
      ++ovf;
      if(lane()==0){int k=atomicAdd(P.novf,1);P.ovf[3*k]=r;P.ovf[3*k+1]=c;P.ovf[3*k+2]=lend;}
    }
  }
  if(lane()==0){
    atomicAdd(&P.cnt->calls,calls);atomicAdd(&P.cnt->ac,ac);atomicAdd(&P.cnt->branch,branch);
    atomicAdd(&P.cnt->nodes,e.s.nodes);atomicAdd(&P.cnt->leaves,e.s.leaves);atomicAdd(&P.cnt->pruned,e.s.pruned);
    atomicAdd(&P.cnt->dpruned,e.s.dpruned);atomicAdd(&P.cnt->windows,e.s.windows);atomicAdd(&P.cnt->overflow,ovf);
  }
}

// ---------------------------------------------------------------- host driver
static size_t poolBytes=0;static u32*dPool=nullptr;
static int nSM=0;
template<int W,int WD> static size_t perWarpWords(){constexpr int CAP=1024*W,CAPW=32*W;return size_t(6)*CAP+size_t(3)*NV*CAPW+size_t(9)*CAP*CAPW;}

template<int W,int WD> static double runClass(Params P,int maxWarpsEnv){
  int per=0;CK(cudaOccupancyMaxActiveBlocksPerMultiprocessor(&per,kern<W,WD>,128,0));
  size_t pw=perWarpWords<W,WD>();
  long long warps=(long long)nSM*per*4;
  {char nm[16];snprintf(nm,sizeof nm,"GWARPS%d",W);if(getenv(nm))maxWarpsEnv=atoi(getenv(nm));}
  if(maxWarpsEnv>0)warps=min<long long>(warps,maxWarpsEnv);
  warps=min<long long>(warps,(long long)(poolBytes/(pw*4)));
  warps=min<long long>(warps,((long long)P.ntasks+0)*1);
  warps=max<long long>(4,(warps/4)*4);
  CK(cudaMemset(dPool,0,warps*pw*4));
  P.scratch=dPool;P.perWarp=pw;
  CK(cudaMemset(P.next,0,sizeof(int)));
  auto t0=chrono::steady_clock::now();
  CK(cudaMemcpyToSymbol(c_P,&P,sizeof(P)));
  kern<W,WD><<<warps/4,128>>>();CK(cudaGetLastError());CK(cudaDeviceSynchronize());
  double dt=chrono::duration<double>(chrono::steady_clock::now()-t0).count();
  fprintf(stderr,"  W=%d WD=%d tasks=%d warps=%lld (occ %d blocks/SM) %.3f s\n",W,WD,P.ntasks,warps,per,dt);
  return dt;
}

// One pair prepared on the host: everything the GPU part needs, independent of the host globals,
// so that the next pair can be built in another thread while the GPU searches this one.
struct Job{
  int S;u64 P;size_t lines;int n,sz,nw;int err;bool eof=false;
  double tg,th;
  int val[NV];
  vector<u32> gInc;vector<DM> cm;vector<int> cval,tasks;
};
static Job build(int s,u64 P,const vector<u64>*given=nullptr){
  Job j;j.S=s;j.P=P;j.n=0;j.sz=0;j.nw=0;j.err=0;
  S=s;currP=P;
  auto t0=chrono::steady_clock::now();
  pdiv.clear();pout.clear();
  if(given){
    // lines given by the enumeration of the whole sum (wide's feeder): 5 values of 12 bits, the sixth is S minus their sum
    for(u64 w:*given){Line q;int t=S;for(int k=0;k<5;k++){q.a[k]=int(w&4095);w>>=12;t-=q.a[k];}q.a[5]=t;pout.push_back(q);}
  }else{
  for(int d=1;d<=S-15;d++)if(P%d==0&&6*lp[d]<=S-15)pdiv.push_back(d);
  int cur[6];pairs_rec(0,0,0,P,cur);
  }
  j.lines=pout.size();
  j.tg=chrono::duration<double>(chrono::steady_clock::now()-t0).count();
  {vector<char> seen(S+1,0);int nv=0;for(auto&q:pout)for(int x:q.a)if(!seen[x]){seen[x]=1;nv++;}
   if(nv>=NV){fprintf(stderr,"PAIR S=%d P=%llu lines=%zu values=%d: more than %d values, not supported\n",S,P,pout.size(),nv,NV-1);j.err=2;return j;}}
  int n=0,sz=0;
  if(pout.size()>=14){
    fill(id,id+S+1,-1);
    for(auto&t:pout)for(int x:t.a)id[x]++;
    for(int i=1;i<=S;i++)if(id[i]>=0)val[sz++]=i;
    if(sz>=36&&val[sz-1]>=M){
      sort(val,val+sz,[](int i,int k){return id[i]<id[k]||(id[i]==id[k]&&i>k);});
      for(int k=0;k<sz;k++)id[val[k]]=k;
      n=pout.size();if(n>MAXN){fprintf(stderr,"group too large\n");j.err=2;return j;}
      n=arrange(pout,n,sz);
      if(n>=14){
        int nw=(n+31)/32;j.nw=nw;
        j.gInc.assign(size_t(sz)*nw,0);
        vector<int> deg(sz,0);
        for(int i=0;i<n;i++)for(int x:codes[i].i){j.gInc[size_t(x)*nw+(i>>5)]|=1u<<(i&31);deg[x]++;}
        bool useful=false;
        for(int k=0;k<sz;k++)if(val[k]>=M&&deg[k]>=2)useful=true;
        if(useful){
          DM one=dzero(),two=dzero(),three=dzero();
          for(int l=0,r;l<n;l=r){
            int x=codes[l].i[5];
            for(r=l;r<n&&codes[r].i[5]==x;r++){DM u=codes[r].mask;three|=two&u;two|=one&u;one|=u;}
            if(!pivot[x]||dpc(two)<36||dpc(three)<12)continue;
            for(int i=l;i<r;i++)if(!dany(codes[i].mask&~two))
              for(int k=l;k<i;k++)if(!dany(codes[k].mask&~two)&&dpc(codes[i].mask&codes[k].mask)==1){
                j.tasks.push_back(i);j.tasks.push_back(k);j.tasks.push_back(r);
              }
          }
        }
      }
    }
  }
  j.n=n;j.sz=sz;
  copy(val,val+NV,j.val);
  if(!j.tasks.empty()){
    j.cval.resize(size_t(n)*6);j.cm.resize(n);
    for(int i=0;i<n;i++){j.cm[i]=codes[i].mask;for(int k=0;k<6;k++)j.cval[6*i+k]=codes[i].i[k];}
  }
  j.th=chrono::duration<double>(chrono::steady_clock::now()-t0).count();
  return j;
}

// Stream mode (argument "-"): groups from stdin, binary: int S, int n, uint64 P, n encoded lines (22.12.2026).
static Job readJob(){
  int hd[2];u64 P;static vector<u64> buf;
  Job j{};
  if(fread(hd,4,2,stdin)!=2){j.eof=true;return j;}
  if(fread(&P,8,1,stdin)!=1||hd[0]<21||hd[0]>MAXS||hd[1]<0){fprintf(stderr,"stream error\n");j.err=3;return j;}
  buf.resize(hd[1]);
  if(fread(buf.data(),8,hd[1],stdin)!=size_t(hd[1])){fprintf(stderr,"stream error\n");j.err=3;return j;}
  return build(hd[0],P,&buf);
}
int main(int argc,char**argv){
  if(argc<3){fprintf(stderr,"usage: gsum PAIRSFILE M\n");return 1;}
  M=atoi(argv[2]);
  int maxWarpsEnv=getenv("GWARPS")?atoi(getenv("GWARPS")):0;
  bool pipe=!getenv("GNOPIPE");
  for(int i=2;i<=MAXS;i++)if(lp[i]==0)for(int j=i;j<=MAXS;j+=i)lp[j]=i;
  cudaDeviceProp prop;CK(cudaGetDeviceProperties(&prop,0));nSM=prop.multiProcessorCount;
  size_t fr,tot;CK(cudaMemGetInfo(&fr,&tot));
  poolBytes=size_t(fr*(getenv("GPOOL")?atof(getenv("GPOOL")):0.6));
  CK(cudaMalloc(&dPool,poolBytes));
  fprintf(stderr,"GPU %s, %d SMs, pool %.1f GB, host pipeline %s\n",prop.name,nSM,poolBytes/1e9,pipe?"on":"off");
  int*dNext,*dNovf,*dSolved,*dSol;Counters*dCnt;
  CK(cudaMalloc(&dNext,4));CK(cudaMalloc(&dNovf,4));CK(cudaMalloc(&dSolved,4));CK(cudaMalloc(&dSol,4*64));CK(cudaMalloc(&dCnt,sizeof(Counters)));
  CK(cudaMemset(dSolved,0,4));
  const bool stream=string(argv[1])=="-";
  vector<pair<int,u64>> list;
  if(!stream){
  FILE*f=fopen(argv[1],"r");if(!f){perror(argv[1]);return 1;}
  {int s;unsigned long long P;
   while(fscanf(f,"%d %llu",&s,&P)==2){if(s<21||s>MAXS){fprintf(stderr,"bad S %d\n",s);return 1;}list.push_back({s,P});}}
  }
  Counters total{};u32 genBase=1;
  double gpuTotal=0;
  auto tstart=chrono::steady_clock::now();
  future<Job> nextJob;
  auto launch=[&](size_t li){
    if(stream)return async(pipe?std::launch::async:std::launch::deferred,readJob);
    return async(pipe?std::launch::async:std::launch::deferred,[li,&list]{return build(list[li].first,list[li].second);});
  };
  if(stream||!list.empty())nextJob=launch(0);
  for(size_t li=0;stream||li<list.size();li++){
    auto t0=chrono::steady_clock::now();
    Job jb=nextJob.get();
    double wait=chrono::duration<double>(chrono::steady_clock::now()-t0).count();
    if(jb.err)return jb.err;
    if(jb.eof)break;
    // start building the next pair now (host globals are used only by build())
    if(stream||li+1<list.size())nextJob=launch(li+1);
    int ntasks=jb.tasks.size()/3,n=jb.n;
    Counters c{};double tgpu=0;
    if(ntasks){
      u32*dInc;DM*dMask;int*dVal,*dTasks,*dOvf;
      CK(cudaMalloc(&dInc,jb.gInc.size()*4));CK(cudaMemcpy(dInc,jb.gInc.data(),jb.gInc.size()*4,cudaMemcpyHostToDevice));
      CK(cudaMalloc(&dMask,n*sizeof(DM)));CK(cudaMemcpy(dMask,jb.cm.data(),n*sizeof(DM),cudaMemcpyHostToDevice));
      CK(cudaMalloc(&dVal,jb.cval.size()*4));CK(cudaMemcpy(dVal,jb.cval.data(),jb.cval.size()*4,cudaMemcpyHostToDevice));
      CK(cudaMalloc(&dTasks,jb.tasks.size()*4));CK(cudaMemcpy(dTasks,jb.tasks.data(),jb.tasks.size()*4,cudaMemcpyHostToDevice));
      CK(cudaMalloc(&dOvf,jb.tasks.size()*4));
      CK(cudaMemcpyToSymbol(c_val,jb.val,sizeof(int)*NV));
      CK(cudaMemset(dCnt,0,sizeof(Counters)));
      Params pr{};pr.n=n;pr.sz=jb.sz;pr.nw=jb.nw;pr.M=M;pr.S=jb.S;pr.P=jb.P;pr.gInc=dInc;pr.cmask=dMask;pr.cval=dVal;
      pr.next=dNext;pr.novf=dNovf;pr.cnt=dCnt;pr.solved=dSolved;pr.solution=dSol;
      int*in=dTasks,*out=dOvf;int left=ntasks;
      // size classes (W, WD): rows/columns up to 1024*W, diagonals up to 1024*WD
      static const int CW[5]={1,2,4,8,8},CD[5]={1,1,1,1,8};
      for(int ci=0;ci<5&&left>0;ci++){const int Wc=CW[ci];
        pr.tasks=in;pr.ntasks=left;pr.ovf=out;pr.genBase=genBase;genBase+=left+1;
        CK(cudaMemset(dNovf,0,4));
        Counters c0{};if(getenv("GVERBOSE"))CK(cudaMemcpy(&c0,dCnt,sizeof(Counters),cudaMemcpyDeviceToHost));
        double dt=0;
        if(ci==0)dt=runClass<1,1>(pr,maxWarpsEnv);
#ifndef ONLYW1
        else if(ci==1)dt=runClass<2,1>(pr,maxWarpsEnv);
        else if(ci==2)dt=runClass<4,1>(pr,maxWarpsEnv);
        else if(ci==3)dt=runClass<8,1>(pr,maxWarpsEnv);
        else dt=runClass<8,8>(pr,maxWarpsEnv);
#endif
        tgpu+=dt;
        if(getenv("GVERBOSE")){Counters c1;CK(cudaMemcpy(&c1,dCnt,sizeof(Counters),cudaMemcpyDeviceToHost));
          fprintf(stderr,"    class W=%d: calls=%llu nodes=%llu (%.1f M nodes/s)\n",Wc,c1.calls-c0.calls,c1.nodes-c0.nodes,(c1.nodes-c0.nodes)/dt/1e6);}
        CK(cudaMemcpy(&left,dNovf,4,cudaMemcpyDeviceToHost));
        swap(in,out);
      }
      CK(cudaMemcpy(&c,dCnt,sizeof(Counters),cudaMemcpyDeviceToHost));
      if(left>0)fprintf(stderr,"WARNING S=%d P=%llu: %d starts have sets larger than 8192, not searched\n",jb.S,jb.P,left);
      cudaFree(dInc);cudaFree(dMask);cudaFree(dVal);cudaFree(dTasks);cudaFree(dOvf);
    }
    gpuTotal+=tgpu;
    double tall=chrono::duration<double>(chrono::steady_clock::now()-t0).count();
    fprintf(stderr,"PAIR S=%d P=%llu lines=%zu gen=%.3f host=%.3f wait=%.3f gpu=%.3f total=%.3f starts=%d calls=%llu pairs=%llu branch=%llu nodes=%llu leaves=%llu dpruned=%llu pruned=%llu\n",
      jb.S,jb.P,jb.lines,jb.tg,jb.th,wait,tgpu,tall,ntasks,c.calls,c.ac,c.branch,c.nodes,c.leaves,c.dpruned,c.pruned);
    total.calls+=c.calls;total.nodes+=c.nodes;total.leaves+=c.leaves;
    int solved=0;CK(cudaMemcpy(&solved,dSolved,4,cudaMemcpyDeviceToHost));
    if(solved){
      int o[39];CK(cudaMemcpy(o,dSol,sizeof(o),cudaMemcpyDeviceToHost));
      printf("SOLVED S=%d P=%llu\n",o[0],(unsigned long long)(unsigned)o[1]|((unsigned long long)(unsigned)o[2]<<32));
      for(int a=0;a<6;a++){for(int b=0;b<6;b++)printf("%d ",o[3+6*a+b]);printf("\n");}
      fflush(stdout);
      _exit(0);
    }
  }
  double wall=chrono::duration<double>(chrono::steady_clock::now()-tstart).count();
  fprintf(stderr,"PAIRS done calls=%llu nodes=%llu leaves=%llu gpu=%.3f wall=%.3f\n",total.calls,total.nodes,total.leaves,gpuTotal,wall);
  return 0;
}
