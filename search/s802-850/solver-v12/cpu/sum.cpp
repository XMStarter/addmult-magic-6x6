#ifdef COMPACT_HEADERS
#include <algorithm>
#include <bit>
#include <cassert>
#include <climits>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <numeric>
#include <string>
#include <vector>
using std::size_t;
inline double sqrt(int x){return __builtin_sqrt(static_cast<double>(x));}
#else
#include <bits/stdc++.h>
#endif
#include <thread>
#include <mutex>
#include <condition_variable>
#include <atomic>
#include <csignal>
#include <cstring>
#include <sys/mman.h>
#include <sys/wait.h>
#include <unistd.h>
using namespace std;
using U=uint64_t;
// Largest supported sum. Values are packed in 12 bits, products of six values
// stay below 2^64 and the 128-bit block arithmetic needs S^9*9^9 < 2^128 (S <= 2125).
constexpr int MAXS=2000;
struct Line{int a[6];};
struct F{U q;Line a;bool operator<(const F&r)const{return q<r.q;}};
int lo,hi,M;
int lp[MAXS+1];U base;
vector<vector<U>> goals;
long long active=0,ngroups=0,tuples=0,filtered=0,calls=0,nodes=0,leaves=0;
long maxgroup=0;int S;double extracpu=0;
const auto wall0=std::chrono::steady_clock::now();
inline double wallnow(){return std::chrono::duration<double>(std::chrono::steady_clock::now()-wall0).count();}
int nthr=1; // NTHR: threads for setup, filter and enumeration (22.12.2026); 1 keeps the original sequential code
void setup_t(int t,vector<F>&v,vector<pair<int,U>>*out);
void setup(){
 for(int i=2;i<=hi;i++)if(lp[i]==0)for(int j=i;j<=hi;j+=i)lp[j]=i;
 goals.resize(hi+1);
 if(nthr>1){
   // Each t is independent; the output goes to goals[] in another order, which is sorted and made unique later.
   atomic<int> next(0);mutex mu;
   auto work=[&]{
     vector<F> v;vector<pair<int,U>> out;
     for(int k;(k=next++)<=hi-M-15;){
       int t=hi-M-k; // largest t first
       out.clear();setup_t(t,v,&out);
       lock_guard<mutex> g(mu);for(auto&o:out)goals[o.first].push_back(o.second);
     }
   };
   // SETUPTHR: fewer threads here if memory is short (each holds the 5-tuples of one t, up to ~2 GB at S=900)
   const int st=getenv("SETUPTHR")?max(1,min(nthr,atoi(getenv("SETUPTHR")))):nthr;
   vector<thread> th;for(int i=0;i<st;i++)th.emplace_back(work);for(auto&x:th)x.join();
   return;
 }
 vector<F> v;
 for(int t=15;t<=hi-M;t++)setup_t(t,v,nullptr);
}
void setup_t(int t,vector<F>&v,vector<pair<int,U>>*out){
 {
   v.clear();
   for(int a=1;5*a+10<=t;a++)for(int b=a+1;a+4*b+6<=t;b++)for(int c=b+1;a+b+3*c+3<=t;c++)for(int d=c+1;a+b+c+2*d<t;d++){
     int e=t-a-b-c-d;
     if(lp[e]>hi/6||lp[d]>hi/6||lp[c]>hi/6)continue;
     v.push_back({1ULL*a*b*c*d*e,{a,b,c,d,e,0}});
   }
   sort(v.begin(),v.end());
   for(int i=0,j;i<(int)v.size();i=j){
     for(j=i+1;j<(int)v.size()&&v[j].q==v[i].q;j++);
     if(j==i+1)continue;
     bool ok=false;
     for(int k=i;k<j&&!ok;k++)for(int l=i;l<k&&!ok;l++){
       bool f=true;for(int u=0;u<5;u++)for(int w=0;w<5;w++)if(v[k].a.a[u]==v[l].a.a[w])f=false;
       if(f)ok=true;
     }
     if(!ok)continue;
     int z=max(M,lo-t);for(int a:v[i].a.a)z=max(z,6*lp[a]);
     for(int x=z;x<=hi-t;x++)if(lp[x]<=x/6 && v[i].q*x>=base){if(out)out->push_back({x+t,v[i].q*x});else goals[x+t].push_back(v[i].q*x);}
   }
 }
}
struct Entry{U p;int idx;};
vector<Entry> ht;
int cap;
inline int addr(U p){return (p*0x9E3779B97F4A7C15ULL>>32)&cap;}
inline int&lookup(U p){
 int h=addr(p);
 while(ht[h].p&&ht[h].p!=p)h=(h+1)&cap;
 ht[h].p=p;return ht[h].idx;
}
vector<vector<U>> groups;
// The sixth value is S minus the other five, so five 12-bit fields suffice.
inline U encode(int a,int b,int c,int d,int e,int){
 return U(a)|(U(b)<<12)|(U(c)<<24)|(U(d)<<36)|(U(e)<<48);
}
inline Line unpack(U w){
 Line q;int t=S;
 for(int k=0;k<5;k++){q.a[k]=w&4095;w>>=12;t-=q.a[k];}
 q.a[5]=t;
 return q;
}
#include "solve.hpp"
// Proven necessary conditions: P>6e9 (S>=556, x>=240), Omega(P)>=12 (S<=1900), omega(P)>=4 (S<=1200).
// Each condition is applied only in its proven range of S.
// Splitting one sum between processes or machines (v12, 22.12.2026): PART="k1,k2,.../K" keeps only the goals P with
// part_of(P)%K in the list; a group (all sextuples of one P) is never split. Every part still runs the full setup and
// enumeration (tuples equal in all parts), with the largest allowed P of the whole sum as the bound, so the counters of the
// parts add up exactly to those of the whole sum. PARTSEQ=1: the listed parts one after another in this process (one setup,
// memory of one part at a time). Each pass ends with a PART line; hashes (sums of hh(P) mod 2^64) let merge.py check that
// the parts cover every goal exactly once.
inline U splitmix(U p){p^=p>>30;p*=0xBF58476D1CE4E5B9ULL;p^=p>>27;p*=0x94D049BB133111EBULL;p^=p>>31;return p;}
inline unsigned part_of(U p,unsigned K){return unsigned(splitmix(p)%K);}
inline U hh(U p){return splitmix(p^0x5851F42D4C957F2DULL);}
bool allowed(U p){
 if(p<=6000000000ULL)return false;
 int total=0,kinds=0;
 for(U d=2;d*d<=p;d++)if(p%d==0){kinds++;while(p%d==0){p/=d;total++;}}
 if(p>1){kinds++;total++;}
 return (S>1900||total>=12)&&(S>1200||kinds>=4);
}
// Groups from given pairs (S,P), without the generator of all goals (21.12.2026).
// All 6-sets of distinct divisors d of P with sum S, product P and 6*lp[d]<=S-15,
// in the same lexicographic order as the main enumeration, so the search is identical.
static vector<int> pdiv;static vector<Line> pout;
static void pairs_rec(int start,int k,int sum,U R,int*cur){
 int r=6-k,rem=S-sum;
 if(r==1){
   if(R==U(rem)&&rem>cur[k-1]&&rem<=S-15&&6*lp[rem]<=S-15){cur[5]=rem;Line q;copy_n(cur,6,q.a);pout.push_back(q);}
   return;
 }
 for(int i=start;i<(int)pdiv.size();i++){
   int d=pdiv[i];
   // the r values are increasing from d: sum at least r*d+r*(r-1)/2
   if(r*d+r*(r-1)/2>rem)break;
   if(R%d)continue;
   cur[k]=d;pairs_rec(i+1,k+1,sum+d,R/d,cur);
 }
}
static int pairs_main(const char*file){
 for(int i=2;i<=MAXS;i++)if(lp[i]==0)for(int j=i;j<=MAXS;j+=i)lp[j]=i;
 FILE*f=fopen(file,"r");assert(f);
 int s;unsigned long long P;
 while(fscanf(f,"%d %llu",&s,&P)==2){
   assert(s>=21&&s<=MAXS);S=s;
   pdiv.clear();pout.clear();
   for(int d=1;d<=S-15;d++)if(P%d==0&&6*lp[d]<=S-15)pdiv.push_back(d);
   int cur[6];
   clock_t t0=clock();
   pairs_rec(0,0,0,P,cur);
   double tg=double(clock()-t0)/CLOCKS_PER_SEC;
   long long n0=nodes,c0=calls;t0=clock();
   {vector<char> seen(S+1,0);int nv=0;for(auto&q:pout)for(int x:q.a)if(!seen[x]){seen[x]=1;nv++;}
    if(nv>=NV){cerr<<"PAIR S="<<S<<" P="<<P<<" lines="<<pout.size()<<" values="<<nv<<": more than "<<NV-1<<" values, rebuild with -DMASKW=8"<<endl;return 2;}}
   if(getenv("PAIRDUMP")){printf("G %d %llu %zu\n",S,P,pout.size());for(auto&q:pout)printf("%d %d %d %d %d %d\n",q.a[0],q.a[1],q.a[2],q.a[3],q.a[4],q.a[5]);continue;}
   if(pout.size()>=14){++active;maxgroup=max(maxgroup,long(pout.size()));solve(P,pout);}
   cerr<<"PAIR S="<<S<<" P="<<P<<" lines="<<pout.size()<<" gen="<<tg<<" solve="<<double(clock()-t0)/CLOCKS_PER_SEC<<" calls="<<calls-c0<<" nodes="<<nodes-n0<<endl;
 }
 cerr<<"PAIRS done groups14="<<active<<" max="<<maxgroup<<" calls="<<calls<<" nodes="<<nodes<<" leaves="<<leaves<<" cpu="<<clock()/1e6<<endl;
 return 0;
}
// "wide - M": groups from stdin in the binary format of the GPU feeder (int S, int n, uint64 P, n encoded lines),
// solved on the CPU; output lines as gsum's. A CPU stand-in for gsum, used to test the hybrid run without a GPU.
static int groups_main(){
 for(int i=2;i<=MAXS;i++)if(lp[i]==0)for(int j=i;j<=MAXS;j+=i)lp[j]=i;
 int hd[2];U P;vector<U> buf;vector<Line> a;
 while(fread(hd,4,2,stdin)==2){
   if(fread(&P,8,1,stdin)!=1)return 3;
   S=hd[0];assert(S>=21&&S<=MAXS&&hd[1]>=0);
   buf.resize(hd[1]);if(fread(buf.data(),8,hd[1],stdin)!=size_t(hd[1]))return 3;
   a.resize(hd[1]);transform(buf.begin(),buf.end(),a.begin(),unpack);
   long long n0=nodes,c0=calls,a0=ac,b0=branch,l0=leaves;clock_t t0=clock();
   if(a.size()>=14){++active;maxgroup=max(maxgroup,long(a.size()));solve(P,a);}
   double ts=double(clock()-t0)/CLOCKS_PER_SEC;
   fprintf(stderr,"PAIR S=%d P=%llu lines=%zu gen=0 host=0 wait=0 gpu=%.3f total=%.3f starts=0 calls=%lld pairs=%lld branch=%lld nodes=%lld leaves=%lld dpruned=0 pruned=0\n",
     S,(unsigned long long)P,a.size(),ts,ts,calls-c0,ac-a0,branch-b0,nodes-n0,leaves-l0);
 }
 fprintf(stderr,"PAIRS done calls=%lld nodes=%lld leaves=%lld gpu=%.3f wall=%.3f\n",calls,nodes,leaves,clock()/1e6,clock()/1e6);
 return 0;
}
int main(int argc,char**argv){
 if(getenv("NTHR"))nthr=max(1,atoi(getenv("NTHR")));
 if(argc==3&&string(argv[1])=="-"){M=atoi(argv[2]);assert(M>=1);return groups_main();}
 if(argc==4&&string(argv[1])=="--pairs"){M=atoi(argv[3]);assert(M>=1);return pairs_main(argv[2]);}
 if(argc!=5)return 1;
 bool training=string(argv[1])=="--training";
 lo=atoi(argv[1]);hi=atoi(argv[2]);M=atoi(argv[3]);base=strtoull(argv[4],0,10);
 if(training)lo=hi;
 assert(hi<=MAXS&&lo<=hi&&lo>0&&M>=1);
 setup();
 cerr<<"Setup CPU "<<clock()/1e6<<" wall "<<wallnow()<<endl;
 for(S=lo;S<=hi;S++){
  auto&gs=goals[S];if(gs.empty())continue;
  sort(gs.begin(),gs.end());gs.erase(unique(gs.begin(),gs.end()),gs.end());
  if(training){
       const int bits=getenv("SAMPLEBITS")?atoi(getenv("SAMPLEBITS")):7;
       assert(1<=bits&&bits<=24);
       erase_if(gs,[bits](U p){return (p*0x9E3779B97F4A7C15ULL>>(64-bits))!=0;});
       cerr<<"BENCHMARK ONLY, partial sample with "<<bits<<" bits"<<endl;
       if(gs.empty())continue;
  }
  // v12: parts. all = every goal of S (after the training sample); passes = lists of parts handled in one go.
  const vector<U> all=gs;
  unsigned partK=1;vector<vector<unsigned>> passes{{0}};const char*pe=getenv("PART");
  if(pe){
    const char*sl=strchr(pe,'/');assert(sl);partK=atoi(sl+1);assert(partK>=1&&partK<=65536);
    vector<unsigned> ks;for(const char*q=pe;q<sl;){char*e;unsigned k=strtoul(q,&e,10);assert(e!=q&&k<partK);ks.push_back(k);q=*e==','?e+1:e;assert(q<=sl);}
    sort(ks.begin(),ks.end());assert(unique(ks.begin(),ks.end())==ks.end()&&!ks.empty());
    passes.clear();
    if(getenv("PARTSEQ")&&atoi(getenv("PARTSEQ")))for(unsigned k:ks)passes.push_back({k});else passes.push_back(ks);
  }
  U gh_all=0;for(U p:all)gh_all+=hh(p);
  // bound of the enumeration: the largest allowed P of the whole sum (as gs.back() after the filter in a whole run)
  U pmax_all=0;
  if(training)pmax_all=all.back();
  else for(size_t i=all.size();i-->0;)if(allowed(all[i])){pmax_all=all[i];break;}
  if(pmax_all==0)continue;
  for(size_t pass=0;pass<passes.size();pass++){
  const auto&sel=passes[pass];
  const double pw0=wallnow();
  const long long c_tu=tuples,c_hit=filtered,c_g14=active,c_calls=calls,c_nodes=nodes,c_ac=ac,c_br=branch,c_lv=leaves;
  if(pe){vector<char> in(partK,0);for(unsigned k:sel)in[k]=1;gs.clear();for(U p:all)if(in[part_of(p,partK)])gs.push_back(p);}
  else gs=all;
  const size_t raw=gs.size();
  U gh=0;for(U p:gs)gh+=hh(p);
  if(!training){
   assert(lo>=556&&hi<=MAXS&&M>=240);
   if(nthr>1){
     vector<char> keep(gs.size());atomic<size_t> next(0);
     auto work=[&]{for(size_t k;(k=next.fetch_add(256))<gs.size();)for(size_t i=k;i<min(gs.size(),k+256);i++)keep[i]=allowed(gs[i]);};
     vector<thread> th;for(int i=0;i<nthr;i++)th.emplace_back(work);for(auto&x:th)x.join();
     size_t w=0;for(size_t i=0;i<gs.size();i++)if(keep[i])gs[w++]=gs[i];
     gs.resize(w);
   }
   else erase_if(gs,[](U p){return !allowed(p);});
   cerr<<"filter raw="<<raw<<" kept="<<gs.size()<<endl;
   if(gs.empty()&&!pe)continue;
  }
  U kh=0;for(U p:gs)kh+=hh(p);
  long pass_max=0;U g14h=0;
  cap=bit_ceil(unsigned(gs.size()*4+1))-1;
  ht.assign(cap+1,{});int ct=0;
  for(U p:gs)lookup(p)=++ct;
  vector<vector<U>>(ct).swap(groups); // frees the groups of the previous pass
  vector<int> v;
  for(int x=1;x<S;x++)if(6*lp[x]<=S-15)v.push_back(x);
  static vector<int> ends[MAXS+1];
  for(auto&e:ends)e.clear();
  for(int d:v)for(int e:v)if(e>d)ends[d+e<=S?d+e:0].push_back(d);
  int n=v.size();U pmax=pmax_all;
  if(nthr>1){
   // Chunks (i,j) are enumerated by the threads and appended to the groups strictly in chunk order,
   // so every group gets its lines in the same order as the sequential code.
   vector<pair<int,int>> ch;
   for(int i=0;i<n;i++){int a=v[i];if(6*a>=S)break;for(int j=i+1;j<n;j++){if(a+5*v[j]>=S)break;ch.push_back({i,j});}}
   const int nc=ch.size();
   vector<vector<pair<int,U>>> res(nc);vector<char> done(nc,0);
   mutex mu;condition_variable cv;atomic<int> next(0);atomic<long long> ttup(0),tfil(0);
   const int window=2*nthr;atomic<int> merged(0);
   auto work=[&]{
     long long tu=0,fi=0;
     for(int q;(q=next++)<nc;){
       while(q-merged.load()>window){unique_lock<mutex> l(mu);cv.wait_for(l,chrono::milliseconds(1));}
       auto&out=res[q];
       const int i=ch[q].first,j=ch[q].second,a=v[i],b=v[j];
       for(int k=j+1;k<n;k++){
        int c=v[k];if(a+b+4*c>=S)break;
        U p=U(a)*b*c;
        for(int l=k+1;l<n;l++){
         int d=v[l],t=S-a-b-c-d;
         if(2*d>=t)break;
         U q2=p*d;
         auto &choices=ends[t];
         for(auto it=upper_bound(choices.begin(),choices.end(),d);it!=choices.end();it++){
            int e=*it,f=t-e;
            U prod=q2*e*f;if(prod>pmax)break;
            if(prod<base)continue;
            ++tu;int h=addr(prod);
            while(ht[h].p&&ht[h].p!=prod)h=(h+1)&cap;
            if(ht[h].p){out.push_back({ht[h].idx-1,encode(a,b,c,d,e,f)});++fi;}
         }
        }
       }
       {lock_guard<mutex> g(mu);done[q]=1;}cv.notify_all();
     }
     ttup+=tu;tfil+=fi;
   };
   vector<thread> th;for(int i=0;i<nthr;i++)th.emplace_back(work);
   for(int q=0;q<nc;q++){
     {unique_lock<mutex> l(mu);cv.wait(l,[&]{return done[q]!=0;});}
     for(auto&o:res[q])groups[o.first].push_back(o.second);
     vector<pair<int,U>>().swap(res[q]);
     merged=q+1;cv.notify_all();
   }
   for(auto&x:th)x.join();
   tuples+=ttup;filtered+=tfil;
  }
  else
  for(int i=0;i<n;i++){
   int a=v[i];if(6*a>=S)break;
   for(int j=i+1;j<n;j++){
    int b=v[j];if(a+5*b>=S)break;
    for(int k=j+1;k<n;k++){
     int c=v[k];if(a+b+4*c>=S)break;
     U p=U(a)*b*c;
     for(int l=k+1;l<n;l++){
      int d=v[l],t=S-a-b-c-d;
      if(2*d>=t)break;
      U q=p*d;
      auto &choices=ends[t];
      for(auto it=upper_bound(choices.begin(),choices.end(),d);it!=choices.end();it++){
         int e=*it,f=t-e;
         U prod=q*e*f;if(prod>pmax)break;
         if(prod<base)continue;
         ++tuples;int h=addr(prod);
         while(ht[h].p&&ht[h].p!=prod)h=(h+1)&cap;
         if(ht[h].p){groups[ht[h].idx-1].push_back(encode(a,b,c,d,e,f));++filtered;}
      }
     }
    }
   }
  }
  ngroups+=raw;
  cerr<<"enumeration CPU "<<clock()/1e6<<" wall "<<wallnow()<<endl;
  // Solving (22.12.2026). Without NPROC and GPU: the original sequential loop.
  // NPROC=k: k forked CPU workers. GPU=path: one more process feeds the groups of more than GSPLIT (default 1536)
  // sextuples to that program (gsum, or "wide --groups" as a CPU stand-in) through a pipe, largest first;
  // the CPU workers take the small groups and then the large ones from the smallest end, so the two meet on the fly.
  {
  const char*ne=getenv("NPROC");const int nproc=ne?max(1,atoi(ne)):1;
  const char*gpu=getenv("GPU");
  const char*ge=getenv("GSPLIT");const long gsplit=ge?atol(ge):1536;
  vector<int> small,large;
  for(int i=0;i<ct;i++)if(groups[i].size()>=14){
    ++active;maxgroup=max(maxgroup,long(groups[i].size()));pass_max=max(pass_max,long(groups[i].size()));g14h+=hh(gs[i]);
    (gpu&&long(groups[i].size())>gsplit?large:small).push_back(i);
  }
  auto bysize=[&](int x,int y){return groups[x].size()>groups[y].size();};
  auto one=[&](int i){
    static vector<Line> a;
    a.resize(groups[i].size());
    transform(groups[i].begin(),groups[i].end(),a.begin(),unpack);
    solve(gs[i],a);
  };
  if(nproc==1&&!gpu){
    for(int i:small)one(i); // same order as the original code
  }else{
    stable_sort(small.begin(),small.end(),bysize);stable_sort(large.begin(),large.end(),bysize);
    struct Slot{long long calls,nodes,leaves,ac,branch,windows,forced,impossible,twisted,overlap,overfail,pruned,visits[10],groups;double cpu,gpu;int ok;};
    constexpr int WMAX=1024; // CPU workers at most
    constexpr int GMAX=16; // GPUN: number of GPUs, one feeder each (CUDA_VISIBLE_DEVICES=f for feeder f)
    struct Shared{atomic<long> nextSmall;atomic<unsigned long long> ends;Slot slot[WMAX+GMAX];};
    assert(nproc<=WMAX);
    auto*sh=(Shared*)mmap(nullptr,sizeof(Shared),PROT_READ|PROT_WRITE,MAP_SHARED|MAP_ANONYMOUS,-1,0);
    assert(sh!=MAP_FAILED);
    new(&sh->nextSmall)atomic<long>(0);
    // large groups [front, back): the GPU feeder takes from the front, the CPU workers from the back
    new(&sh->ends)atomic<unsigned long long>((unsigned long long)large.size());
    auto takeFront=[&]()->long{unsigned long long e=sh->ends.load();
      for(;;){unsigned f=e>>32,bk=e&0xffffffffu;if(f>=bk)return -1;
        if(sh->ends.compare_exchange_weak(e,(U(f+1)<<32)|bk))return f;}};
    auto takeBack=[&]()->long{unsigned long long e=sh->ends.load();
      for(;;){unsigned f=e>>32,bk=e&0xffffffffu;if(f>=bk)return -1;
        if(sh->ends.compare_exchange_weak(e,(U(f)<<32)|(bk-1)))return bk-1;}};
    auto t0=chrono::steady_clock::now();
    fflush(stdout);cerr.flush();
    vector<pid_t> kids;
    for(int k=0;k<nproc;k++){
      pid_t pid=fork();assert(pid>=0);
      if(pid==0){
        calls=nodes=leaves=ac=branch=windows=forced=impossible=twisted=overlap=overfail=pruned=0;
        for(auto&x:visits)x=0;
        long long ng=0;
        for(long j;(j=sh->nextSmall.fetch_add(1))<long(small.size());){one(small[j]);++ng;}
        for(long j;(j=takeBack())>=0;){one(large[j]);++ng;}
        fflush(stdout);
        Slot&o=sh->slot[k];
        o={calls,nodes,leaves,ac,branch,windows,forced,impossible,twisted,overlap,overfail,pruned,{},ng,clock()/1e6,0,1};
        copy(visits,visits+10,o.visits);
        _exit(0);
      }
      kids.push_back(pid);
    }
    const int gpun=gpu?(getenv("GPUN")?atoi(getenv("GPUN")):1):0;
    assert(gpun>=0&&gpun<=GMAX);
    for(int gf=0;gf<gpun;gf++){
      pid_t pid=fork();assert(pid>=0);
      if(pid==0){
        // GPU feeder number gf
        const char*logb=getenv("GPULOG");if(!logb)logb="gpu.err";
        const string logs=gpun>1?string(logb)+"."+to_string(gf):string(logb);
        const char*logf=logs.c_str();
        int fd[2];assert(pipe(fd)==0);
        pid_t g=fork();assert(g>=0);
        if(g==0){
          dup2(fd[0],0);close(fd[0]);close(fd[1]);
          if(gpun>1)setenv("CUDA_VISIBLE_DEVICES",to_string(gf).c_str(),1);
          FILE*e=freopen(logf,"w",stderr);(void)e;
          execl(gpu,gpu,"-",to_string(M).c_str(),(char*)nullptr);
          _exit(127);
        }
        close(fd[0]);
        signal(SIGPIPE,SIG_IGN);
        FILE*w=fdopen(fd[1],"w");
        vector<U> sent;bool wok=true;
        for(long j;wok&&(j=takeFront())>=0;){
          int i=large[j];int hd[2]={S,int(groups[i].size())};U P=gs[i];
          wok=fwrite(hd,4,2,w)==2&&fwrite(&P,8,1,w)==1&&fwrite(groups[i].data(),8,groups[i].size(),w)==groups[i].size();
          sent.push_back(P);
        }
        wok=(fclose(w)==0)&&wok;
        int st;waitpid(g,&st,0);
        bool ok=wok&&WIFEXITED(st)&&WEXITSTATUS(st)==0;
        Slot&o=sh->slot[WMAX+gf];o={};
        // results: one PAIR line per group, then PAIRS done
        FILE*r=fopen(logf,"r");vector<U> got;bool fin=false,warn=false;
        if(r){char line[4096];
          while(fgets(line,sizeof line,r)){
            if(!strncmp(line,"PAIR S=",7)){
              unsigned long long P=0,c=0,pr=0,br=0,nd=0,lv=0;double tg=0;
              const char*q;
              if((q=strstr(line," P=")))P=strtoull(q+3,0,10);
              if(strstr(line,"values=")||strstr(line,"not supported")){warn=true;continue;}
              if((q=strstr(line," calls=")))c=strtoull(q+7,0,10);
              if((q=strstr(line," pairs=")))pr=strtoull(q+7,0,10);
              if((q=strstr(line," branch=")))br=strtoull(q+8,0,10);
              if((q=strstr(line," nodes=")))nd=strtoull(q+7,0,10);
              if((q=strstr(line," leaves=")))lv=strtoull(q+8,0,10);
              if((q=strstr(line," gpu=")))tg=atof(q+5);
              got.push_back(P);o.calls+=c;o.ac+=pr;o.branch+=br;o.nodes+=nd;o.leaves+=lv;o.gpu+=tg;
            }
            else if(!strncmp(line,"PAIRS done",10))fin=true;
            else if(strstr(line,"WARNING")||strstr(line,"rror"))warn=true;
          }
          fclose(r);}
        sort(sent.begin(),sent.end());sort(got.begin(),got.end());
        ok=ok&&fin&&!warn&&sent==got;
        if(!ok)fprintf(stderr,"GPU FAIL rc=%d sent=%zu got=%zu done=%d warn=%d write=%d\n",WIFEXITED(st)?WEXITSTATUS(st):-1,sent.size(),got.size(),fin,warn,wok);
        o.groups=sent.size();o.cpu=clock()/1e6;o.ok=ok;
        fflush(stdout);
        _exit(ok?0:1);
      }
      kids.push_back(pid);
    }
    int bad=0;for(pid_t p:kids){int st;waitpid(p,&st,0);if(!WIFEXITED(st)||WEXITSTATUS(st))bad++;}
    double wall=chrono::duration<double>(chrono::steady_clock::now()-t0).count();
    long long ng=0,ggpu=0;double ccpu=0,gbusy=0;
    for(int k=0;k<WMAX+gpun;k++){
      if(k>=nproc&&k<WMAX)continue;
      Slot&o=sh->slot[k];
      if(!o.ok)bad++;
      calls+=o.calls;nodes+=o.nodes;leaves+=o.leaves;ac+=o.ac;branch+=o.branch;
      windows+=o.windows;forced+=o.forced;impossible+=o.impossible;twisted+=o.twisted;overlap+=o.overlap;overfail+=o.overfail;pruned+=o.pruned;
      for(int x=0;x<10;x++)visits[x]+=o.visits[x];
      ng+=o.groups;if(k<WMAX)ccpu+=o.cpu;else{ggpu+=o.groups;gbusy+=o.gpu;}
    }
    if(ng!=long(small.size()+large.size()))bad++;
    extracpu+=ccpu;
    cerr<<"HYBRID nproc="<<nproc<<" small="<<small.size()<<" large="<<large.size()<<" gpus="<<gpun<<" gpu_groups="<<ggpu<<" gpu_busy="<<gbusy
        <<" solved="<<ng<<" wall="<<wall<<" workers_cpu="<<ccpu<<" bad="<<bad<<endl;
    if(bad){cerr<<"HYBRID FAILED"<<endl;fflush(stdout);exit(4);}
  }
  }
  cerr<<"windows="<<windows<<" blocks="<<forced<<" blocked="<<impossible<<" twisted="<<twisted<<" overlap="<<overlap<<" overfail="<<overfail<<" pruned="<<pruned<<" depth";
  for(auto t:visits)cerr<<" "<<t;
  cerr<<endl;
  cerr<<(training?"TRAINING=":"S=")<<S<<" goals="<<ngroups<<" tuples="<<tuples<<" hit="<<filtered<<" groups14="<<active<<" max="<<maxgroup<<" calls="<<calls<<" nodes="<<nodes<<" pairs="<<ac<<" branch="<<branch<<" leaves="<<leaves<<" cpu="<<clock()/1e6+extracpu<<" wall="<<wallnow()<<endl;
  {string ps;for(unsigned k:sel)ps+=(ps.empty()?"":",")+to_string(k);
   fprintf(stderr,"PART S=%d K=%u parts=%s goals_all=%zu gh_all=%016llx goals=%zu gh=%016llx kept=%zu kh=%016llx tuples=%lld hit=%lld groups14=%lld g14h=%016llx max=%ld calls=%lld nodes=%lld pairs=%lld branch=%lld leaves=%lld wall=%.1f\n",
     S,partK,ps.c_str(),all.size(),(unsigned long long)gh_all,raw,(unsigned long long)gh,gs.size(),(unsigned long long)kh,tuples-c_tu,filtered-c_hit,active-c_g14,(unsigned long long)g14h,pass_max,
     calls-c_calls,nodes-c_nodes,ac-c_ac,branch-c_br,leaves-c_lv,wallnow()-pw0);}
  } // pass
 }
 return 0;
}
