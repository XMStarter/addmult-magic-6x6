#include <bits/stdc++.h>
using namespace std;
using ll=long long;
using u=__uint128_t;
int S,ps[512],p[15],pcnt,n;
ll count0,count1,count2,count3,count4,tests,part;
ll P0;
ll X[8192];
int C[8192],cs[8192];
vector<int> hits[8192];
bool built[8192];
int tag[4096],rep[4096],epoch,st[4096],num[4096],stamp;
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
template<int k>void gen(int mask,int lim,int s,vector<int>&h){
 if(__builtin_popcount(mask)<k-1||!admit<k>(lim,X[mask]))return;
 int top=1<<(31-__builtin_clz(mask)),r=mask^top;
 if(X[top]>=lim)return;
 for(int a=0;;a=(a-r)&r){
    ll x=X[top|a];
    if(x<lim){work[5-k]=a|top;
       int b=r^a;
       if constexpr(k==2){
          ll y=X[b];
          if(x+y<=lim){
            int t=s+x+y;part++;work[4]=b;tab[activec].push_back({t,work});
            if(tag[t]!=epoch)tag[t]=epoch;
            else if(rep[t]!=epoch)rep[t]=epoch,h.push_back(t);
          }
       }else gen<k-1>(b,lim-x,s+x,h);
    }
    if(a==r)break;
 }
}
int prevq;
void solve(int q,int pre){
 count0++;
 if(q*42>S&&!admit<5>(S-q*7,P0/(q*7)))return;
 count1++;
 int top=(1<<(n-1))-1,k=0;
 for(int i=0;i<pre;i++){
    int c=C[i];
    if(X[c]*q>=S)continue;
    int x=X[c]*q;
    if(!admit<5>(S-x,X[top^c]))continue;
    cs[k++]=c;
 }
 if(k<6)return;count2++;stamp++;number=0;
 int best=0;
 for(int j=k-1;j>=0;j--){
   if(best+j+1<6)return;
   int c=cs[j],x=X[c]*q;
   auto &h=hits[c];
   if(!built[c]){
     built[c]=true;h.clear();activec=c;tab[c].clear();work[5]=c|(1<<(n-1));epoch++;tests++;
     gen<5>(top^c,S-x,0,h);
   }
   for(int t:h)if(t+x<=S){
      int a=t+x;
      if(st[a]!=stamp)st[a]=stamp,num[a]=0;
      best=max(best,++num[a]);
      if(num[a]==6){
        answers[number++]=a;lines[a].clear();count4++;
      }
   }
 }
 if(number){
  int stamp2=stamp;
  for(int j=0;j<k;j++){
    int c=cs[j],x=X[c]*q;
    for(auto&w:tab[c]){
      int a=x+w.t;
      if(a<=S&&st[a]==stamp2&&num[a]>=6)lines[a].push_back(w.row);
    }
  }
  for(int i=0;i<number;i++)verify(answers[i]);
 }
 count3++;
}
void rec(int i,int start,ll ub,ll P){
 if(i==n-1){
   if(start>=pcnt||ps[start]>ub)return;
   if(ps[start]*42>S&&!admit<5>(S-ps[start]*7,P/7))return;
   int end=1<<(n-1),pre=0;
   X[0]=1;
   for(int c=0;c<end;c++){
     if(c)X[c]=X[c&(c-1)]*p[__builtin_ctz(c)];
     if(X[c]*ps[start]<S){built[c]=false;C[pre++]=c;}
   }
   if(pre<6)return;
   for(int j=start;j<pcnt&&ps[j]<=ub;j++){
      int q=ps[j];P0=P*q;solve(q,pre);
   }
   return;
 }
 for(int j=start;j+n-i<=pcnt;j++){
   ll x=ps[j],w=ub;
   for(int k=0;k<n-i;k++){w/=ps[j+k];if(!w)return;}
   p[i]=x;
   rec(i+1,j+1,ub/x,P*x);
 }
}
int main(int argc,char**argv){
 S=atoi(argv[1]);assert(S<=2900);ll B=(u)S*S*S*S*S*S/46656;
 for(int i=2;i<=S/7;i++){bool ok=1;for(int j=2;j*j<=i;j++)if(i%j==0)ok=0;if(ok)ps[pcnt++]=i;}
 for(n=11;n<=13;n++){
 count0=count1=count2=count3=count4=0;
 rec(0,0,B,1);
 cerr<<S<<" n="<<n<<" checked="<<count0<<" max="<<count1<<" support="<<count2<<" full="<<count3<<" left="<<count4<<" built="<<tests<<" tuples="<<part<<" good="<<pairsok<<" doubles="<<dbl<<" active="<<filtered3<<" overflow="<<large<<" max="<<mx<<" CPU="<<clock()*1e-6<<endl;
 }
}
