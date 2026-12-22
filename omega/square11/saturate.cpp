#include <algorithm>
#include <array>
#include <bit>
#include <iostream>
#include <string>
#include <vector>
#include <cassert>
#include <ctime>
#include <cstdint>
using namespace std;
using U=unsigned;
using V=__uint128_t;
#ifndef DIM
#define DIM 11
#endif
constexpr int N=DIM;
static inline int ctz(V x){return uint64_t(x)?countr_zero(uint64_t(x)):64+countr_zero(uint64_t(x>>64));}
constexpr U ALL=(1u<<14)-1;
constexpr U MASK=(1u<<N)-1;
#define FOREACH(i,b) for(U _m##i=(b),i;_m##i&&(i=countr_zero(_m##i),true);_m##i&=_m##i-1)
constexpr U diff(U v){return v&1?ALL^v:v;}
struct Lin{
 U a[14]{},x[14]{},free[16]{};int n=0;
 void add(U u,U v){
   while(u){
     int j=countr_zero(u);
     if(!a[j]){a[j]=u;x[j]=v;return;}
     u^=a[j];v^=x[j];
   }
   free[n++]=v;
 }
 int solve(U u){
    U r=0;
    while(u){
      int j=countr_zero(u);if(!a[j])return -1;
      u^=a[j];r^=x[j];
    }
    return r;
 }
};
struct Input{int n;U m;int y[5];};
struct Term{int coeff,n;U m;int factors[128];};
struct Poly{
 int n=0;Term t[2400];
 void add(U mask,V code,int coefficient){
   assert(n<2400);auto&r=t[n++];r.coeff=coefficient;r.m=mask;r.n=0;
   while(code){int i=ctz(code)/7;assert(i<=N && r.n<128);r.factors[r.n++]=i;code-=V(1)<<(7*i);}
 }
};
long long cases=0,charts=0,visits=0,total=0;
int MAXD,limit;
#include "tangent2.hpp"
#include "saturate.hpp"
struct Lift{
 bool done=false;
 Poly *P;
 int budget;
 Lin L;
 void init(U bits,U fixed){
   U der[N+1]{};
   for(int a=0;a<P->n;a++){
     const Term&r=P->t[a];
     if(!(r.coeff&1))continue;
     int zero=0,j=0;
     for(int k=0;k<r.n;k++)if(!(bits>>r.factors[k]&1))zero++,j=r.factors[k];
     if(zero==1)der[j]^=r.m;
     else if(!zero)for(int k=0;k<r.n;k++)der[r.factors[k]]^=r.m;
   }
   for(int i=0;i<=N;i++)if(!(fixed>>i&1))L.add(diff(der[i]),1u<<i);
 }
 bool go(array<U,N+1>&v,int h){
    if(h>=MAXD)return true;
    if(--budget<0)return true;
    visits++;
    U s[14]{};
    for(int a=0;a<P->n;a++){
      const Term&r=P->t[a];
      U p=r.coeff;
      for(int k=0;k<r.n;k++)p*=v[r.factors[k]];
      if(p)FOREACH(i,r.m)s[i]+=p;
    }
    U rhs=0;
    for(int j=0;j<14;j++){
      assert(!((s[j]^s[0])&((1u<<h)-1)));
      rhs|=((s[j]>>h)&1)<<j;
    }
    int z=L.solve(diff(rhs));if(z<0)return false;
    if(h+1==MAXD){if(tangent(*P,L,v,h)){done=true;return false;}return true;}
    for(int k=0;k<(1<<L.n);k++){
      if(k)z^=L.free[countr_zero(unsigned(k))];
      FOREACH(i,z)v[i]|=1u<<h;
      bool ok=go(v,h+1);
      FOREACH(i,z)v[i]^=1u<<h;
      if(done)return false;
      if(ok)return true;
    }
    return false;
 }
 bool trybits(Poly&poly,U start,U fixed){
    charts++;
    P=&poly;budget=limit;
    U pre=0;
    for(int j=0;j<P->n;j++){
      const auto&r=P->t[j];
      if(!(r.coeff&1))continue;
      bool ok=true;
      for(int k=0;k<r.n;k++)if(!(start>>r.factors[k]&1)){ok=false;break;}
      if(ok)pre^=r.m;
    }
    if(diff(pre))return false;

    init(start,fixed);
    array<U,N+1> vals;for(int j=0;j<=N;j++)vals[j]=(start>>j)&1;
    return go(vals,1);
 }
};
int maxcharts=50000;
struct Search{
 U adj[N]{},edge[N][N]{},low,freeSet,high;
 Input terms[180];int nr=0;
 int level[N],first[N],groups;
 U blocks[N],pivots;
 Poly poly;
 void read(string*X){
   string alpha="0123456789A";
   for(int j=0;j<36;j++){
     string c=X[j];if(c=="_")continue;
     assert(c.size()<=5);
     U im=(1u<<(j/6))|(1u<<(j%6+6));
     if(j/6==j%6)im|=1u<<12;
     if(j/6+j%6==5)im|=1u<<13;
     for(U m=1;m<(1u<<c.size());m++)if(popcount(m)>=2){
       assert(nr<180);Input&t=terms[nr++];t.n=0;t.m=im;
       FOREACH(b,m)t.y[t.n++]=alpha.find(c[b]);
       if(t.n==2){
         int a=t.y[0],b=t.y[1];adj[a]|=1u<<b;adj[b]|=1u<<a;
         edge[a][b]^=im;if(a!=b)edge[b][a]^=im;
       }
     }
   }
 }
 // Every variable has a six-bit field for its exponent.
 bool lift(U odd,U oddFree,int mode){
   // mode=0 no free ones, mode=1 m is even, mode=2 m is odd.
   if(!low&&mode!=1)return false;
   int p=low?countr_zero(blocks[0]):-1;
   constexpr V T=V(1)<<(7*N);
   V base=0,prefix[N+1]{},value[N]{},relative[N]{};
   auto one=[](int j){return V(1)<<(7*j);};
   for(int g=0;g<groups;g++){base+=one(countr_zero(blocks[g]));prefix[g]=base;}
   V div=2*base+(mode==0?T:2*T);
   int scale=mode==2;
   FOREACH(i,low)value[i]=prefix[level[i]]+((pivots>>i&1)?0:one(i));
   FOREACH(i,high)value[i]=div-prefix[first[i]]+one(i);
   FOREACH(i,freeSet)value[i]=base+T+one(i);
   poly.n=0;
   for(int a=0;a<nr;a++){
     Input&r=terms[a];V x=0;int shift=-scale;
     for(int j=0;j<r.n;j++){
       int i=r.y[j];
       x+=value[i];shift+=scale*int(!(low>>i&1));
     }
     assert(x>=div&&shift>=0);
     poly.add(r.m,x-div,1<<shift);
   }
   U bits=(low&~pivots)|odd|oddFree;
   U fixed=0;
   if(!low){assert(oddFree);fixed=oddFree&-oddFree;}
   else if(!mode){assert(odd);fixed=odd&-odd;}
   else if(mode==1&&oddFree)fixed=oddFree&-oddFree;
   bool can2=low&&popcount(blocks[0])==1;
   for(int even=0;even<=can2;even++)for(int s=0;s<=(mode==2);s++){
     U z=even?(1u<<p):0;
     Lift h;
     if(h.trybits(poly,bits|z|(s<<N),fixed|z)){
       static Poly Q;
       Saturation sat;
       sat.make(poly,fixed|z,Q);
       if(Q.n<0)return true;
       Lift k;
       if(k.trybits(Q,bits|z|(s<<N),fixed|z))return true;
     }
   }
   return false;
 }
 bool assignment(){
   cases++;
   Lin L;
   FOREACH(i,high){
      int j=0;while(!(blocks[j]&adj[i]))j++;
      first[i]=j;
      U mask=0;FOREACH(k,blocks[j]&adj[i])mask^=edge[i][k];
      L.add(diff(mask),1u<<i);
   }
   auto trial=[&](U clique,U targets,bool nonempty,int mode){
      int z=L.solve(diff(targets));if(z<0)return false;
      for(int k=0;k<(1<<L.n);k++){
        if(k)z^=L.free[countr_zero(unsigned(k))];
        if((nonempty||z)&&lift(z,clique,mode))return true;
      }
      return false;
   };
   if(!freeSet)return trial(0,0,false,0);
   for(U q=freeSet;;q=(q-1)&freeSet){
     U tar=0;bool nz=false;
     FOREACH(i,q){
       U e=adj[i]&q&((2u<<i)-1);nz|=bool(e);
       FOREACH(j,e)tar^=edge[i][j];
     }
     if(trial(q,tar,nz,1))return true;
     if(low&&trial(q,0,false,2))return true;
     if(!q)break;
   }
   return false;
 }
 bool partition(U rest,int g,U piv){
    if(!rest){
       groups=g;pivots=piv;
       return assignment();
    }
    for(U q=rest;q;q=(q-1)&rest){
       blocks[g]=q;FOREACH(i,q)level[i]=g;
       if(partition(rest^q,g+1,piv|(q&-q)))return true;
    }
    return false;
 }
 bool run(){
   for(low=0;low<=MASK;low++){
     U v=0;FOREACH(i,low)v|=adj[i];
     if(low&v)continue;
     high=v;freeSet=MASK&~(low|high);
     if(partition(low,0,0))return true;
   }
   return false;
 }
};
int main(int argc,char**argv){
 ios::sync_with_stdio(false);cin.tie(nullptr);
 MAXD=atoi(argv[1]);limit=atoi(argv[2]);assert(MAXD<=25);
 int n=0,left=0;
 string X[36];
 while(cin>>X[0]){
   for(int j=1;j<36;j++)cin>>X[j];assert(cin);
   Search s;s.read(X);
   n++;
   if(s.run()){left++;cout<<n<<"\n";}
   if(n%10000==0)cerr<<"tangent="<<verified<<"/"<<tangents<<" n="<<n<<" left="<<left<<" charts="<<charts<<" visits="<<visits<<" cpu="<<clock()*1e-6<<endl;
   if(argc>3&&n==atoi(argv[3]))break;
 }
 cerr<<"tangent="<<verified<<"/"<<tangents<<" n="<<n<<" left="<<left<<" charts="<<charts<<" visits="<<visits<<" cases="<<cases<<" cpu="<<clock()*1e-6<<endl;
}
