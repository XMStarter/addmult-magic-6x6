#include <immintrin.h>
// Set of value labels. MASKW 64-bit words: 4 (default, up to 256 distinct values
// in a group) or 8 (up to 512, for large sums).
#ifndef MASKW
#define MASKW 4
#endif
static_assert(MASKW==4||MASKW==8);
constexpr int NV=64*MASKW;
#if MASKW==4
using MV=__m256i;
inline MV mv_low(U x){return _mm256_set_epi64x(0,0,0,x);}
inline unsigned mv_nz(MV x){return _mm256_test_epi64_mask(x,x);}
inline MV mv_popcnt(MV x){return _mm256_popcnt_epi64(x);}
#else
using MV=__m512i;
inline MV mv_low(U x){return _mm512_set_epi64(0,0,0,0,0,0,0,x);}
inline unsigned mv_nz(MV x){return _mm512_test_epi64_mask(x,x);}
inline MV mv_popcnt(MV x){return _mm512_popcnt_epi64(x);}
#endif
struct Mask{
  MV m;
  Mask(U x=0):m(mv_low(x)){}
  Mask(MV z):m(z){}
  explicit operator bool() const{return mv_nz(m);}
  Mask operator<<(int i)const{MV t{};t[i>>6]=1ull<<(i&63);return t;}
  Mask operator&(Mask a)const{return m&a.m;}
  Mask operator|(Mask a)const{return m|a.m;}
  Mask operator~()const{return ~m;}
  Mask&operator|=(Mask a){m|=a.m;return *this;}
  bool operator>(Mask a)const{for(int j=MASKW-1;j>=0;j--)if(m[j]!=a.m[j])return U(m[j])>U(a.m[j]);return false;}
};
inline int pc(Mask x){auto z=mv_popcnt(x.m);int s=0;for(int j=0;j<MASKW;j++)s+=z[j];return s;}
inline bool single(Mask u){return pc(u)==1;}
inline int pos(Mask x){int l=countr_zero(mv_nz(x.m));return l*64+countr_zero(U(x.m[l]));}
// Largest group (number of sextuples) supported.
constexpr int MAXN=32768;
// Groups of more than 512*(LOCAL_MIN_K-1) sextuples use the local engine (local.hpp).
// Tests set it to 1 to send every group through the local engine.
#ifndef LOCAL_MIN_K
#define LOCAL_MIN_K 4
#endif
int val[NV],id[MAXS+1];
bool pivot[NV];
Mask row[6],col[6];
U currP;
long long ac=0;
void verify(vector<Mask>&D) {
 ++leaves;
 bool tall=false;
 for(int i=0;i<6;i++)for(Mask m=row[i];m;){
    int x=pos(m);m.m[x>>6]&=m.m[x>>6]-1ULL;
    if(val[x]>=M){tall=true;break;}
 }
 if(!tall)return;

 for(auto d:D){
   int q[6];
   for(int i=0;i<6;i++)for(int j=0;j<6;j++)if(d&row[i]&col[j])q[i]=j;
   for(auto e:D)if(e>d&&!(e&d)){
     int perm[6];for(int i=0;i<6;i++)for(int j=0;j<6;j++)if(e&row[i]&col[q[j]])perm[i]=j;
     bool ok=true;
     for(int i=0;i<6;i++)if(perm[perm[i]]!=i)ok=false;
     if(!ok)continue;
     int ord[6],n=0;
     for(int i=0;i<6;i++)if(i<perm[i]){ord[n]=i;ord[5-n++]=perm[i];}
     cout<<"SOLVED S="<<S<<" P="<<currP<<endl;
     for(int i:ord){for(int j:ord)cout<<val[pos(row[i]&col[q[j]])]<<" ";cout<<"\n";}
     exit(0);
   }
 }
}
#include <immintrin.h>
long long branch=0;
#include "blocks.hpp"
template<int K> struct Bits {
 __m512i b[K];
 void set(int j){auto p=(U*)b;p[j>>6]|=1ULL<<(j&63);}
 int pop() {
  for(int j=0;j<K;j++){
   auto m=_mm512_test_epi64_mask(b[j],b[j]);if(!m)continue;
   int t=countr_zero(unsigned(m));U &u=((U*)b)[j*8+t];int i=countr_zero(u);u&=u-1;return j*512+64*t+i;
  }
  return -1;
 }
 bool any()const{
  auto x=b[0];for(int j=1;j<K;j++)x=_mm512_or_si512(x,b[j]);return _mm512_test_epi64_mask(x,x);
 }
 int size()const{
  auto x=_mm512_popcnt_epi64(b[0]);
  for(int j=1;j<K;j++)x=_mm512_add_epi64(x,_mm512_popcnt_epi64(b[j]));
  return _mm512_reduce_add_epi64(x);
 }
 // Indices of set bits in increasing order.
 int list(int*out)const{
  alignas(64) U w[8*K];for(int j=0;j<K;j++)_mm512_store_si512((__m512i*)(w+8*j),b[j]);
  int n=0;
  for(int j=0;j<8*K;j++)for(U u=w[j];u;u&=u-1)out[n++]=64*j+countr_zero(u);
  return n;
 }
 Bits operator &(const Bits &z)const{Bits v;for(int j=0;j<K;j++)v.b[j]=b[j]&z.b[j];return v;}
 Bits operator |(const Bits &z)const{Bits v;for(int j=0;j<K;j++)v.b[j]=b[j]|z.b[j];return v;}
 Bits operator ~()const{Bits v;for(int j=0;j<K;j++)v.b[j]=~b[j];return v;}
};
// Set bits of a Bits<K> in increasing order, without writing back into vector registers.
template<int K> struct BIt{
 static constexpr int NK=(8*K+63)/64;
 alignas(64) U w[8*K];U k[NK];int h;
 BIt(const Bits<K>&x){
  for(int j=0;j<NK;j++)k[j]=0;
  for(int i=0;i<K;i++){_mm512_store_si512((__m512i*)(w+8*i),x.b[i]);k[i>>3]|=U(_mm512_test_epi64_mask(x.b[i],x.b[i]))<<(8*(i&7));}
  h=0;
 }
 inline int next(){
  while(!k[h]){if(++h==NK)return h=NK-1,-1;}
  int j=64*h+countr_zero(k[h]);U u=w[j];int i=countr_zero(u);u&=u-1;w[j]=u;if(!u)k[h]&=k[h]-1;
  return 64*j+i;
 }
};
struct Code{Mask mask; int i[6];};
Code codes[MAXN];
#include "local.hpp"
template<int K> struct Engine{
 using B=Bits<K>;
 B inc[NV],cross[512*K],sep[512*K];
 B pool[12][11];
 inline bool match(B v){
   // Disjointness is symmetric, so testing against all of v finds the same pairs.
   BIt<K> it(v);
   for(int i;(i=it.next())>=0;)if((v&sep[i]).any())return true;
   return false;
 }
 bool possible(const B&d,int open){
    BIt<K> iu(d);
    for(int u;(u=iu.next())>=0;){
       BIt<K> iw(d&sep[u]);
       for(int w;(w=iw.next())>=0;){
           if(w<u)continue;
           if(window(open,codes[u].mask,codes[w].mask))return true;
       }
    }
    ++pruned; return false;
 }
 template<int stage> void dfs(int h,int v,Mask rows,Mask cols,const B&A,const B&C,const B&diags,B cand,bool isRow){
   int depth=stage<3?stage:h+v-2;
   ++nodes;visits[depth]++;
   int y=h+isRow,x=v+!isRow;
   int open=(31&~((1<<(y-1))-1))|((31&~((1<<(x-1))-1))<<5);
   BIt<K> ic(cand);
   for(int idx;(idx=ic.next())>=0;){
      B d=diags&cross[idx];
      if(!d.any())continue;
      if(depth<2){
        B a=A&(isRow?sep[idx]:cross[idx]),c=C&(isRow?cross[idx]:sep[idx]);
        Mask m=codes[idx].mask;
        Mask R=isRow?rows|m:rows,T=isRow?cols:cols|m;
        int cell[8];
        auto pull=[&](Mask need,int start,int top){
           for(int part=0;part<MASKW;part++){
             U cells=need.m[part];
             while(cells){
               cell[start++]=countr_zero(cells)+64*part;
               if(start==top)return;
               cells&=cells-1;
             }
           }
           assert(false);
        };
        bool which;
        B choice;
        if(depth){
            pull(R&~T,0,4);pull(T&~R,4,8);
        }else pull(isRow?(R&~T):(T&~R),0,8);
        const B& first=depth||isRow?c:a;
        const B& second=depth||!isRow?a:c;
        auto count=[&](int i,const B& can){
           const B &u=inc[cell[i]];
           __m512i v=_mm512_popcnt_epi64(u.b[0]&can.b[0]);
           for(int j=1;j<K;j++)v=_mm512_add_epi64(v,_mm512_popcnt_epi64(u.b[j]&can.b[j]));
           return v;
        };
        auto block=[&](int i,const B& can){
           auto z=count(i,can)|_mm512_slli_epi64(count(i+1,can),16)|_mm512_slli_epi64(count(i+2,can),32)|_mm512_slli_epi64(count(i+3,can),48);
           return _mm512_reduce_add_epi64(z);
        };
        __m128i test=_mm_minpos_epu16(_mm_set_epi64x(block(4,second),block(0,first)));
        int score=_mm_cvtsi128_si32(test);
        if(!(score&65535))continue;
        if(!match(d))continue;
        int k=score>>16;
        which=depth?k>=4:!isRow;
        choice=inc[cell[k]]&(which?a:c);
        (isRow?row[h]:col[v])=m;
        dfs<(stage<3?stage+1:3)>(y,x,R,T,a,c,d,choice,which);
        continue;
      }
      int count=d.size();
      if(count<2)continue;
      Mask m=codes[idx].mask;
      Mask R=isRow?rows|m:rows,T=isRow?cols:cols|m;
      auto ok=[&](Mask need,const B& can){
        for(int j=0;j<MASKW;j++){
          U bits=need.m[j];while(bits){
             int l=countr_zero(bits)+64*j;
             if(!(can&inc[l]).any())return false;
             bits&=bits-1;
          }
        }
        return true;
      };
      B good;
      if(count<=3){
         BIt<K> t(d);
         int u=t.next(),w=t.next();
         good=cross[u]&cross[w];
         if(count==3){
             int z=t.next();
             good=good|((cross[u]|cross[w])&cross[z]);
         }
      }
      B a,c;
      if(isRow){
         c=C&cross[idx];
         if(count<=3)c=c&good;
         if(!ok(R&~T,c))continue;
         a=A&sep[idx];
         if(count<=3)a=a&good;
         if(!ok(T&~R,a))continue;
      }else{
         a=A&cross[idx];
         if(count<=3)a=a&good;
         if(!ok(T&~R,a))continue;
         c=C&sep[idx];
         if(count<=3)c=c&good;
         if(!ok(R&~T,c))continue;
      }
      int best=INT_MAX;
      B choice;bool which;
      auto cover=[&](Mask need,const B& can,bool direction){
         for(int l=0;l<MASKW;l++){
           U part=need.m[l];
           while(part){
              int i=countr_zero(part)+l*64;part&=part-1;
              const B &z=inc[i];
              if(best>1){
                B q=can&z;
                if(depth<2&&!q.any())return false;
                int n=q.size();
                if(n<best)best=n,choice=q,which=direction;
              }else if(depth>=2)return true;else if(!(can&z).any())return false;
           }
         }
         return true;
      };
      if(isRow){
         if(!cover(R&~T,c,false)||!cover(T&~R,a,true))continue;
      }else if(!cover(T&~R,a,true)||!cover(R&~T,c,false))continue;
      if(!match(d))continue;
      (isRow?row[h]:col[v])=m;
      if(depth==3&&!possible(d,open))continue;
      if(open){
        assert(best!=INT_MAX);
        dfs<(stage<3?stage+1:3)>(y,x,R,T,a,c,d,choice,which);
      }else{
        vector<Mask>D;
        for(int j;(j=d.pop())>=0;)D.push_back(codes[j].mask);
        verify(D);
      }
   }
 }
 void start(int r,int c,int peak,B limit){
  ++calls;
  B d=limit&cross[r]&cross[c];
  if(!match(d))return;
  ++ac;
  B A=limit&cross[c]&sep[r],C=limit&cross[r]&sep[c];
  int best=INT_MAX,sel=-1;B q;
  for(int i=0;i<5;i++){
    B a=A&inc[codes[c].i[i]],b=C&inc[codes[r].i[i]];
    if(!a.any()||!b.any())return;
    int p=a.size(),z=b.size();
    if(p<best)best=p,sel=i,q=a;
    if(z<best)best=z,sel=i+5,q=b;
  }
  row[0]=codes[r].mask;col[0]=codes[c].mask;
  ++branch;
  // Large groups: compact re-indexing of rows, columns and diagonals (local.hpp).
  // For small groups the setup costs more than it saves, and dfs() is used.
  if(K<LOCAL_MIN_K){dfs<0>(1,1,row[0],col[0],A,C,d,q,sel<5);return;}
  static int la[512*K],lc[512*K],ld[512*K];
  int na=A.list(la),nc=C.list(lc),nd=d.list(ld),mx=max(na,max(nc,nd));
  int vr=sel<5?0:codes[r].i[sel-5],vc=sel<5?codes[c].i[sel]:0;
  if(mx<=512)runLocal<1>(la,na,lc,nc,ld,nd,nvals,sel,vr,vc);
  else if(mx<=1024)runLocal<2>(la,na,lc,nc,ld,nd,nvals,sel,vr,vc);
  else if(mx<=2048)runLocal<4>(la,na,lc,nc,ld,nd,nvals,sel,vr,vc);
  else if(mx<=4096)runLocal<8>(la,na,lc,nc,ld,nd,nvals,sel,vr,vc);
  else if(mx<=8192)runLocal<16>(la,na,lc,nc,ld,nd,nvals,sel,vr,vc);
  else dfs<0>(1,1,row[0],col[0],A,C,d,q,sel<5);
 }
 int nvals;
 void solve(int sz,int n){
   nvals=sz;
   for(int i=0;i<sz;i++)inc[i]=B{};
   bool useful=false;
   for(int i=0;i<n;i++)for(int x:codes[i].i)inc[x].set(i);
   for(int j=0;j<sz;j++)if(val[j]>=M&&inc[j].size()>=2)useful=true;
   if(!useful)return;
   for(int i=0;i<n;i++){
     B any=inc[codes[i].i[0]],two={};
     for(int k=1;k<6;k++){
       B &u=inc[codes[i].i[k]];
       two=two|(any&u);any=any|u;
     }
     cross[i]=any&~two;sep[i]=~any;
   }
   B limit={};
   Mask one=0,two=0,three=0;
   for(int l=0,r;l<n;l=r){
     int x=codes[l].i[5];
     for(r=l;r<n&&codes[r].i[5]==x;r++){
       Mask u=codes[r].mask;three|=two&u;two|=one&u;one|=u;limit.set(r);
     }
     if(!pivot[x]||pc(two)<36||pc(three)<12)continue;
     for(int i=l;i<r;i++)if(!(codes[i].mask&~two))
     for(int j=l;j<i;j++)if(!(codes[j].mask&~two)&&single(codes[i].mask&codes[j].mask))
         start(i,j,x,limit);
   }
 }
};
template<int K>void go(int sz,int n){static Engine<K> eng;eng.solve(sz,n);}
#include "order.hpp"
void solve(U P,vector<Line>&a){
 currP=P;
 fill(id,id+S+1,-1);int sz=0;
 for(auto&t:a)for(int x:t.a)id[x]++;
 for(int i=1;i<=S;i++)if(id[i]>=0){assert(sz<NV);val[sz++]=i;}
 if(sz<36||val[sz-1]<M)return;
 // Cell selection still scans rare labels first. Initial intersections use arrange().
 sort(val,val+sz,[](int i,int j){return id[i]<id[j]||(id[i]==id[j]&&i>j);});
 for(int j=0;j<sz;j++)id[val[j]]=j;
 int n=a.size();assert(n<=MAXN);
 n=arrange(a,n,sz);
 if(n<14)return;
 if(n<=512)go<1>(sz,n);else if(n<=1024)go<2>(sz,n);else if(n<=1536)go<3>(sz,n);else if(n<=2048)go<4>(sz,n);else if(n<=3072)go<6>(sz,n);else if(n<=4096)go<8>(sz,n);else if(n<=8192)go<16>(sz,n);else if(n<=16384)go<32>(sz,n);else go<64>(sz,n);
}
