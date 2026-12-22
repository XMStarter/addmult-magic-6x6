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
using namespace std;
using U=uint64_t;
struct Line{int a[6];};
struct F{U q;Line a;bool operator<(const F&r)const{return q<r.q;}};
int lo,hi,M;
int lp[701];U base;
vector<vector<U>> goals;
long long active=0,ngroups=0,tuples=0,filtered=0,calls=0,nodes=0,leaves=0;
long maxgroup=0;int S;
void setup(){
 for(int i=2;i<=hi;i++)if(lp[i]==0)for(int j=i;j<=hi;j+=i)lp[j]=i;
 vector<F> v;
 goals.resize(hi+1);
 for(int t=15;t<=hi-M;t++){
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
     for(int x=z;x<=hi-t;x++)if(lp[x]<=x/6 && v[i].q*x>=base)goals[x+t].push_back(v[i].q*x);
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
inline U encode(int a,int b,int c,int d,int e,int f){
 return U(a)|(U(b)<<10)|(U(c)<<20)|(U(d)<<30)|(U(e)<<40)|(U(f)<<50);
}
inline Line unpack(U w){
 Line q;
 for(int k=0;k<6;k++){q.a[k]=w&1023;w>>=10;}
 return q;
}
#include "solve.hpp"
// Proven necessary conditions: P>6e9 (S>=556, x>=240), Omega(P)>=12 (S<=1900), omega(P)>=4 (S<=1200).
bool allowed(U p){
 if(p<=6000000000ULL)return false;
 int total=0,kinds=0;
 for(U d=2;d*d<=p;d++)if(p%d==0){kinds++;while(p%d==0){p/=d;total++;}}
 if(p>1){kinds++;total++;}
 return total>=12&&kinds>=4;
}
int main(int argc,char**argv){
 if(argc!=5)return 1;
 bool training=string(argv[1])=="--training";
 lo=atoi(argv[1]);hi=atoi(argv[2]);M=atoi(argv[3]);base=strtoull(argv[4],0,10);
 if(training)lo=hi;
 assert(hi<=700&&lo<=hi&&lo>0&&M>=1);
 setup();
 cerr<<"Setup CPU "<<clock()/1e6<<endl;
 for(S=lo;S<=hi;S++){
  auto&gs=goals[S];if(gs.empty())continue;
  sort(gs.begin(),gs.end());gs.erase(unique(gs.begin(),gs.end()),gs.end());
  if(training){
       const int bits=7;
       assert(1<=bits&&bits<=24);
       erase_if(gs,[bits](U p){return (p*0x9E3779B97F4A7C15ULL>>(64-bits))!=0;});
       cerr<<"BENCHMARK ONLY, partial sample with "<<bits<<" bits"<<endl;
       if(gs.empty())continue;
  }
  const size_t raw=gs.size();
  const char*part_env=getenv("PART");
  unsigned part_k=0,part_n=1;
  if(part_env){
   // Tail splitting: keep only P with mix(P)%K==k. Groups of one P are never split.
   const int got=sscanf(part_env,"%u/%u",&part_k,&part_n);
   assert(got==2&&part_n>=1&&part_n<=4096&&part_k<part_n);
  }
  auto part_of=[part_n](U p){p^=p>>30;p*=0xBF58476D1CE4E5B9ULL;p^=p>>27;p*=0x94D049BB133111EBULL;p^=p>>31;return unsigned(p%part_n);};
  if(!training){
   assert(lo>=556&&hi<=1200&&M>=240);
   erase_if(gs,[](U p){return !allowed(p);});
   cerr<<"filter raw="<<raw<<" kept="<<gs.size()<<endl;
  }
  if(part_env){
   const size_t all=gs.size();
   erase_if(gs,[&](U p){return part_of(p)!=part_k;});
   cerr<<"part "<<part_k<<"/"<<part_n<<" kept_all="<<all<<" kept="<<gs.size()<<endl;
  }
  if(gs.empty())continue;
  cap=bit_ceil(unsigned(gs.size()*4+1))-1;
  ht.assign(cap+1,{});int ct=0;
  for(U p:gs)lookup(p)=++ct;
  groups.resize(ct);
  for(auto&g:groups)g.clear();
  vector<int> v;
  for(int x=1;x<S;x++)if(6*lp[x]<=S-15)v.push_back(x);
  vector<int> ends[701];
  for(int d:v)for(int e:v)if(e>d)ends[d+e<=S?d+e:0].push_back(d);
  int n=v.size();U pmax=gs.back();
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
  cerr<<"enumeration CPU "<<clock()/1e6<<endl;
  for(int i=0;i<ct;i++)if(groups[i].size()>=14){
    ++active;maxgroup=max(maxgroup,long(groups[i].size()));
    static vector<Line> a;
    a.resize(groups[i].size());
    transform(groups[i].begin(),groups[i].end(),a.begin(),unpack);
    solve(gs[i],a);
  }
  cerr<<"windows="<<windows<<" blocks="<<forced<<" blocked="<<impossible<<" twisted="<<twisted<<" overlap="<<overlap<<" overfail="<<overfail<<" pruned="<<pruned<<" depth";
  for(auto t:visits)cerr<<" "<<t;
  cerr<<endl;
  cerr<<(training?"TRAINING=":"S=")<<S<<" goals="<<ngroups<<" tuples="<<tuples<<" hit="<<filtered<<" groups14="<<active<<" max="<<maxgroup<<" calls="<<calls<<" nodes="<<nodes<<" pairs="<<ac<<" branch="<<branch<<" leaves="<<leaves<<" cpu="<<clock()/1e6<<endl;
 }
 return 0;
}
