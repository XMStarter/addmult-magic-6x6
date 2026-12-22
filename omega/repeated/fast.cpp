#include <bits/stdc++.h>
using namespace std;
using ll=long long;
using u=__uint128_t;
int S,p[15],pcnt,piq[512];
ll count0,count1,count2,count3,count4,tests,part;
ll P0;
ll X[8192];
int C[8192],cs[8192];
vector<int> hits[8192];
bool built[8192];
long long epoch,stamp,st[4096],rep[4096],tag[4096];int num[4096];
using Row=array<int,6>;
vector<Row> pool;

ll filtered3,filtered4,large;
ll anchors,completed_stars,potential;
template<typename U>inline int lastbit(U m){
    if constexpr(sizeof(U)==8)return __builtin_ctzll(m);
    else return ll(m)?__builtin_ctzll(ll(m)):64+__builtin_ctzll(ll(m>>64));
}
template<typename U>inline int countbits(U m){
    if constexpr(sizeof(U)==8)return __builtin_popcountll(m);
    else return __builtin_popcountll(ll(m))+__builtin_popcountll(ll(m>>64));
}
template<typename U>
bool star(U *apart,U *one,U *cross,U chosen,U todo,U rows,U diag,int depth){
    if(countbits(rows)<5||countbits(diag)<2)return false;
    if(depth==6){
       ++completed_stars;
       return true;
    }
    U cols=todo&cross[depth];
    while(cols){
       int c=lastbit(cols);cols&=cols-1;
       if(star(apart,one,cross,chosen|(U(1)<<c),todo&apart[c],rows&one[c],diag&one[c],depth+1))return true;
    }
    return false;
}
template<typename U>bool viable(){
 static U index[8192];
 static U cross[256][6],apart[256];
 const int n=pool.size();
 if(n>int(8*sizeof(U))){large++;return true;}
 U all=~U(0);if(n<int(8*sizeof(U)))all=(U(1)<<n)-1;
 for(auto& row:pool)for(int e:row)index[e]=0;
 for(int k=0;k<n;k++)for(int e:pool[k])index[e]|=U(1)<<k;
 auto pop=[](U x){if constexpr(sizeof(U)==8)return __builtin_popcountll(x);else return __builtin_popcountll(ll(x))+__builtin_popcountll(ll(x>>64));};
 U active=all;
 for(int k=0;k<n;k++){
   auto&r=pool[k];U a=index[r[0]],b=index[r[1]],c=index[r[2]],d=index[r[3]],e=index[r[4]],f=index[r[5]];
   U g=a|b,h=c|d,i=e|f;
   apart[k]=all&~(g|h|i);
   if(pop(apart[k])<5){active&=~(U(1)<<k);continue;}
   cross[k][0]=a&~(b|h|i);cross[k][1]=b&~(a|h|i);
   cross[k][2]=c&~(d|g|i);cross[k][3]=d&~(c|g|i);
   cross[k][4]=e&~(f|g|h);cross[k][5]=f&~(e|g|h);
 }
 while(pop(active)>=12){
   U prev=active;
   for(int k=0;k<n;k++)if((active>>k)&1){
      bool pass=pop(apart[k]&active)>=5;
      for(int j=0;j<6&&pass;j++)pass=bool(cross[k][j]&active);
      if(!pass)active&=~(U(1)<<k);
   }
   if(prev==active)break;
 }
 if(pop(active)<12)return false;
 ++filtered3;
 U diag=0;
 static U one[256];
 for(int k=0;k<n;k++){
    U m[6];for(int j=0;j<6;j++)m[j]=index[pool[k][j]];
    one[k]=0;
    bool ok=true;
    for(int j=0;j<6;j++){
       U S=m[j]&all;
       for(int g=0;g<6;g++)if(g!=j)S&=~m[g];
       one[k]|=S;
       if(pop(S&active)<2)ok=false;
    }
    if(ok)diag|=U(1)<<k;
 }
 if(pop(diag)<2)return false;
 ++potential;
 U todo=active;
 while(todo){
    int k=lastbit(todo);todo&=todo-1;
    if(pop(todo)<11)break;
    ++anchors;
    if(star(apart,one,cross[k],U(0),todo,todo&apart[k],diag&one[k],0))return true;
 }
 return false;
}

using U=bitset<1024>;

bool starL(U *apart,U *one,U *cross,U chosen,U todo,U rows,U diag,int depth){
    if(rows.count()<5||diag.count()<2)return false;
    if(depth==6){
       ++completed_stars;
       return true;
    }
    U cols=todo&cross[depth];
    while(cols.any()){
       int c=cols._Find_first();cols.reset(c);
       if(starL(apart,one,cross,chosen|(U(1)<<c),todo&apart[c],rows&one[c],diag&one[c],depth+1))return true;
    }
    return false;
}
bool big(){
 static U index[8192];
 static U cross[1024][6],apart[1024];
 const int n=pool.size();
 if(n>int(1024)){large++;return true;}
 U all;for(int i=0;i<n;i++)all.set(i);
 for(auto& row:pool)for(int e:row)index[e]=0;
 for(int k=0;k<n;k++)for(int e:pool[k])index[e]|=U(1)<<k;
 auto pop=[](const U&x){return x.count();};
 U active=all;
 for(int k=0;k<n;k++){
   auto&r=pool[k];U a=index[r[0]],b=index[r[1]],c=index[r[2]],d=index[r[3]],e=index[r[4]],f=index[r[5]];
   U g=a|b,h=c|d,i=e|f;
   apart[k]=all&~(g|h|i);
   if(pop(apart[k])<5){active&=~(U(1)<<k);continue;}
   cross[k][0]=a&~(b|h|i);cross[k][1]=b&~(a|h|i);
   cross[k][2]=c&~(d|g|i);cross[k][3]=d&~(c|g|i);
   cross[k][4]=e&~(f|g|h);cross[k][5]=f&~(e|g|h);
 }
 while(pop(active)>=12){
   U prev=active;
   for(int k=0;k<n;k++)if(active[k]){
      bool pass=pop(apart[k]&active)>=5;
      for(int j=0;j<6&&pass;j++)pass=(cross[k][j]&active).any();
      if(!pass)active&=~(U(1)<<k);
   }
   if(prev==active)break;
 }
 if(pop(active)<12)return false;
 ++filtered3;
 U diag=0;
 static U one[1024];
 for(int k=0;k<n;k++){
    U m[6];for(int j=0;j<6;j++)m[j]=index[pool[k][j]];
    one[k]=0;
    bool ok=true;
    for(int j=0;j<6;j++){
       U S=m[j]&all;
       for(int g=0;g<6;g++)if(g!=j)S&=~m[g];
       one[k]|=S;
       if(pop(S&active)<2)ok=false;
    }
    if(ok)diag|=U(1)<<k;
 }
 if(pop(diag)<2)return false;
 ++potential;
 U todo=active;
 while(todo.any()){
    int k=todo._Find_first();todo.reset(k);
    if(pop(todo)<11)break;
    ++anchors;
    if(starL(apart,one,cross[k],U(0),todo,todo&apart[k],diag&one[k],0))return true;
 }
 return false;
}

struct Five{int t;Row row;};
vector<Five> tab[8192];
vector<Row> lines[4096];
Row work;
int activec,answers[4096],number;
int cnt[8192];
ll pairsok,dbl,mx;
void verify(int sum){
 auto&w=lines[sum];int n=w.size();
 if(n<14)return;
 pairsok++;
 for(auto&r:w)for(int e:r)cnt[e]=0;
 int a=0,b=0;
 for(auto&r:w)for(int e:r)if(++cnt[e]==2)a++;else if(cnt[e]==3)b++;
 if(a<36||b<12)return;
 dbl++;
 pool.clear();
 for(auto&r:w){
   bool ok=true;
   for(int e:r)if(cnt[e]<2)ok=false;
   if(ok)pool.push_back(r);
 }
 if(pool.size()<14)return;
 mx=max(mx,ll(pool.size()));
 if(pool.size()<=64?!viable<uint64_t>():pool.size()<=128?!viable<u>():!big())return;
 cout<<P0<<" "<<sum<<" "<<pool.size()<<"\n";
}
template<int k> inline bool admit(int x,ll P){
   if(x<k)return false;
   if constexpr(k==5)return u(x)*x*x*x*x>=3125*P;
   if constexpr(k==4)return ll(x)*x*x*x>=256*P;
   if constexpr(k==3)return ll(x)*x*x>=27*P;
   return ll(x)*x>=4*P;
}


int base,bits,kind,top,rad,m0,m1,G,low;
int wt[1024],u0[12],u1[12]; ll factor[12];
bool allowed[1024],isprime[4096];
vector<int> nxt[1024];
ll qsets,subset;
ll B,cap[512],maxU;
inline ll smallcap(int t){
 if(6*t>S)return B;
 ll x=S-t;
 return u(t)*x*x*x*x*x/3125;
}
void setup(){
 bits=kind==2?8:kind==3?7:6;
 base=kind==2?3:kind==3?4:9;
 top=(1<<bits)*base-1;
 rad=kind==3?4:3;
 G=kind==3&&m0==2?6:7;
 for(int i=0;i<base;i++){
   u0[i]=i%rad;u1[i]=i/rad;
   factor[i]=1;
   for(int j=0;j<u0[i];j++)factor[i]*=m0;
   for(int j=0;j<u1[i];j++)factor[i]*=m1;
 }
 for(int m=0;m<=top;m++){
   int a=m%base,s=m/base;
   wt[m]=__builtin_popcount(s)+u0[a]+u1[a];
   allowed[m]=!(m0==2&&kind!=3&&u0[a]==2);
   nxt[m].clear();
   int lower=s?base*(1<<(31-__builtin_clz(s))):1;
   for(int d=lower;d<=m;d++){
      if(!allowed[d]||((d/base)&~s))continue;
      int b=d%base;
      if(u0[b]>u0[a]||u1[b]>u1[a])continue;
      nxt[m].push_back(d);
   }
 }
}
int first[4096],ending[4096];
inline void record(int last,int t,vector<int>&h){
 part++;work[4]=last;tab[activec].push_back({t,work});
 if(tag[t]!=epoch)tag[t]=epoch,first[t]=work[0],ending[t]=last;
 else if(rep[t]!=epoch){
   if(first[t]!=work[0])first[t]=-1;
   if(ending[t]!=last)ending[t]=-1;
   if(first[t]<0&&ending[t]<0)rep[t]=epoch,h.push_back(t);
 }
}

template<int k>void gen(int mask,int lim,int s,int last,vector<int>&h){
 if(wt[mask]<k-1||!admit<k>(lim,X[mask]))return;
 for(auto d:nxt[mask]){
   if(d>=last)break;
   ll x=X[d];
   if(x>=lim)continue;
   work[5-k]=d;
   int b=mask-d;
   if constexpr(k==2){
     if(b<d&&allowed[b]&&X[b]+x<=lim)record(b,s+x+X[b],h);
   }else gen<k-1>(b,lim-x,s+x,d,h);
 }
}
void solve(int q,int pre){
 count0++;
 
 count1++;
 int k=0;
 for(int i=0;i<pre;i++){
    int c=C[i];
    if(X[c]*q>=S)continue;
    int x=X[c]*q;
    if(!admit<5>(S-x,X[top-c]))continue;
    cs[k++]=c;
 }
 if(k<6)return;count2++;stamp++;number=0;
 int best=0;
 for(int j=k-1;j>=0;j--){
   if(best+j+1<6)return;
   int c=cs[j],x=X[c]*q;
   auto &h=hits[c];
   if(!built[c]){
     built[c]=true;h.clear();activec=c;tab[c].clear();work[5]=c|1024;epoch++;tests++;
     gen<5>(top-c,S-x,0,top+1,h);
   }
   for(int t:h)if(t+x<=S){
      int a=t+x;
      if(st[a]!=stamp)st[a]=stamp,num[a]=0;
      best=max(best,++num[a]);
      if(num[a]==6 && (a<6*low||admit<5>(a-low,P0/low))){
        answers[number++]=a;lines[a].clear();count4++;num[a]=10000;
      }
   }
 }
 if(number){
  ll stamp2=stamp;
  for(int j=0;j<k;j++){
    int c=cs[j],x=X[c]*q;
    for(auto&w:tab[c]){
      int a=x+w.t;
      if(a<=S&&st[a]==stamp2&&num[a]>=10000)lines[a].push_back(w.row);
    }
  }
  for(int i=0;i<number;i++)verify(answers[i]);
 }
 count3++;
}


ll minQ(int level){
 int t=kind==2?4:kind==3?1:3;
 if(level<t)return B;
 int r[6]={};
 for(int i=0;i<t;i++)r[i]=p[i];
 r[t]=m0;
 if(kind==22)r[t+1]=m1;
 sort(r,r+t+1+(kind==22));
 low=r[t-1];
 if(kind==22&&m0==2)low=2;
 if(kind==3&&m0%4==3&&low==2)low=1;
 return smallcap(low);
}
void rec(int i,int start,ll ub,ll P){
 if(i==bits){
   if(start>=pcnt||piq[start]>ub||P>cap[start])return;
   qsets++;
   int pre=0;
   for(int c=0;c<=top;c++){
     int s=c/base;
     X[c]=s?X[c-base*(s&-s)]*p[__builtin_ctz(s)]:factor[c];
     if(X[c]*piq[start]<S&&allowed[c])built[c]=false,C[pre++]=c;
   }
   if(pre<6)return;
   for(int a=1;a<pre;a++){
     int b=a,d=C[a];
     while(b&&X[C[b-1]]>X[d])C[b]=C[b-1],--b;
     C[b]=d;
   }
   for(int j=start;j<pcnt&&piq[j]<=ub&&P<=cap[j];j++){
      int q=piq[j];P0=P*q;solve(q,pre);
   }
   return;
 }
 for(int j=start;j+bits-i<pcnt;j++){
   ll x=piq[j],w=cap[j+bits-i];
   for(int k=0;k<bits-i;k++){w/=piq[j+k];if(w<P)return;}
   p[i]=x;
   ll limit=ub/x;
   if(i+1==(kind==2?4:kind==3?1:3))limit=min(limit,minQ(i+1)/(P*x));
   if(limit>=piq[j+1])rec(i+1,j+1,limit,P*x);
 }
}
void run(){
 ll prod=1;
 for(int i=0;i<(kind==3?3:2);i++)prod*=m0;
 if(kind==22)prod*=m1*m1;
 pcnt=0;
 G=kind==3&&m0==2?6:7;
 for(int i=2;i<=S/G;i++)if(i!=m0&&i!=m1&&isprime[i]){
   int x=S-G*i;
   piq[pcnt]=i;cap[pcnt]=B/i;
   if(6*G*i>S)cap[pcnt]=min(cap[pcnt],ll(G*u(x)*x*x*x*x/3125));
   pcnt++;
 }
 int need=kind==2?8:kind==3?7:6;
 if(pcnt<=need)return;
 ll x=cap[need];
 for(int i=0;i<need;i++)x/=piq[i];
 if(x<prod)return;
 static int prev=0;
 int code=kind*10+(m0==2);
 if(code!=prev)setup(),prev=code;
 else for(int i=0;i<base;i++){
   factor[i]=1;
   for(int j=0;j<u0[i];j++)factor[i]*=m0;
   for(int j=0;j<u1[i];j++)factor[i]*=m1;
 }
 rec(0,0,B/prod,prod);
}
int main(int argc,char**argv){
 S=atoi(argv[1]);assert(S<=1900);B=(u)S*S*S*S*S*S/46656;
 for(int d=2;d<=S/3;d++){
   isprime[d]=true;
   for(int j=2;j*j<=d;j++)if(d%j==0)isprime[d]=false;
 }
 for(int l=2;l<argc;l++){
   kind=atoi(argv[l]);assert(kind==2||kind==3||kind==22);
   for(m0=(kind==3?3:2);m0<=S/3;m0++)if(isprime[m0]){
     if(kind!=22)m1=1,run();
     else for(m1=m0+1;m1<=S/3;m1++)if(isprime[m1])run();
   }
   cerr<<S<<" case="<<kind<<" pre="<<qsets<<" checked="<<count0<<" support="<<count2<<" full="<<count3<<" left="<<count4<<" built="<<tests<<" tuples="<<part<<" good="<<pairsok<<" doubles="<<dbl<<" active="<<filtered3<<" overflow="<<large<<" max="<<mx<<" CPU="<<clock()*1e-6<<endl;
 }
}
