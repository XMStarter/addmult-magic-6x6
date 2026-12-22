#include "base.h"
using D=__uint128_t;
D all[96][96];
U overlap[36];
long long visited[10],passed[10],costpass[10],kept[10];
long long slack[12],finish;int stride;
#include "allowed.h"
void print(){
 for(int i=1;i<=8;i++)cerr<<i<<" "<<visited[i]<<" "<<passed[i]<<" "<<costpass[i]<<" "<<kept[i]<<endl;
 for(int i=0;i<=6;i++)cerr<<i<<" "<<slack[i]<<endl;
 for(int i=0;i<=6;i++)for(int j=0;j<=1;j++){
   cerr<<"h="<<i<<" z="<<j;
   for(int k=0;k<=i;k++)cerr<<" "<<totals[i][j][k];cerr<<endl;
 }
 for(int i=2;i<=7;i++){cerr<<"peak="<<i;
   for(int k=0;k<=6;k++)cerr<<" "<<peakstat[i][k];cerr<<endl;
 }
 cerr<<"at ";for(int x:T)cerr<<x<<" ";cerr<<finish<<" total="<<total<<" cpu="<<clock()*1e-6<<endl;
}
bool canonical(int d){
   for(int i=0;i<=d;i++){
     for(auto&v:mirror[T[i]]){
       I8 W{};
       int y=100;
       for(int a=0;a<=d;a++)if(a!=i)y=min(y,v[T[a]]);
       if(y>T[1])continue;
       if(y<T[1])return false;
       for(int a=0;a<=d;a++)W[a]=v[T[a]];
       sort(W.begin(),W.begin()+d+1);
       if(lexicographical_compare(W.begin(),W.begin()+d+1,T.begin(),T.begin()+d+1))return false;
     }
   }
   return true;
}
void assign(U one,U two,U three,int count){
 int c=36-popcount(one);
 assert(c<=3);
 U groups[20];int ng=0,w=0;
 auto add=[&](U x){
   if(!(x&(x-1)))return true;
   int size=popcount(x);
   w+=size*(size-1)/2;
   if(size>3||w>12)return false;
   groups[ng++]=x;return true;
 };
 if(!add(FULL&~one))return;
 for(int u:T)if(!add(mono[u]&~two))return;
 for(int i=0;i<count;i++)if(!add(overlap[i]&~three))return;
 U n3=three;
 while(three){
   U same=three;
   U mask=three&-three;
   for(int u:T)same&=(mono[u]&mask)?mono[u]:~mono[u];
   if(!add(same))return;
   three^=same;
 }
 if(!canonical(8))return;
 slack[12-w]++;finish++;
 place(groups,ng,one,two,n3);
 if(finish%1000000==0)cerr<<"prefixes="<<finish<<" results="<<total<<" cpu="<<clock()*1e-6<<endl;
}
int ctz(D x){return U(x)?countr_zero(U(x)):64+countr_zero(U(x>>64));}
void dfs(int d,U one,U two,U three,int count,int cum,D can){
 while(can){
   int j=ctz(can);can&=can-1;
   visited[d]++;
   U m=mono[j];
   int extra=cum+popcount(m&two);if(extra>6)continue;
   U n3=three|(m&two);
   U n1=one|m;
   int c=36-popcount(n1);
   if(c>(d==7?6:3+6*(8-d)))continue;
   if(d==8&&extra>min(6,1+2*c))continue;
   passed[d]++;
   int n=count;
   for(int i=0;i<d;i++){
     U a=m&mono[T[i]];if(a&(a-1))overlap[n++]=a;
   }
   T[d]=j;
   if(d==8){assign(n1,two|(m&one),n3,n);continue;}
   if(d<8){
     int cost=extra;
     for(int i=0;i<n;i++)cost+=max(0,popcount(overlap[i]&~n3)-1);
     if(cost>6)continue;
     costpass[d]++;
     if(d<6&&!canonical(d))continue;
   }
   kept[d]++;
   if(d==5&&kept[d]%stride)continue;
   D next=can&all[T[1]][j];
   if(d==1)next&=all[T[1]][0];
   if(popcount(U(next))+popcount(U(next>>64))<8-d)continue;
   dfs(d+1,n1,two|(m&one),n3,n,extra,next);
 }
}
int main(int argc,char**argv){
 ios::sync_with_stdio(false);cin.tie(nullptr);build();prep();
 stride=argc>1?atoi(argv[1]):1;
 emit=argc>2?atoi(argv[2]):0;
 for(int i=0;i<96;i++)for(int j=0;j<96;j++){
   tmin[i][j]=min({mirror[i][0][j],mirror[i][1][j],mirror[j][0][i],mirror[j][1][i]});
   for(int k=0;k<=tmin[i][j];k++)all[k][i]|=D(1)<<j;
 }
 T[0]=0;
 dfs(1,mono[0],0,0,0,0,(D(1)<<96)-2);
 print();
}
