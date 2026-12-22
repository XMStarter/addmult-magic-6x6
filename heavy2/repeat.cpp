#include <cstdio>
#include <cstdint>
#include <ctime>
#include <bit>
using namespace std;
using u=uint64_t;
using z=__uint128_t;
u m[96],regmask[96],L,T,B;
z conf[96],cover[36],pT,pU;
u tmask,umask,emptycell;
int sizeT,r,s,ix[9],ty,n;
long cnt,nodes,amount;
int pop(z m){return popcount(u(m))+popcount(u(m>>64));}
int low(z m){return u(m)?countr_zero(u(m)):64+countr_zero(u(m>>64));}
void rec(int depth,z av,u once,u twice,u U,int through,int other){
 int left=r-depth;
 ++nodes;
 if(through>3||other>3||(s==2&&through+other>4))return;
 if(popcount(U)>left+s)return;
 if(depth>=4){
   int g=0,limit=popcount(U)-s;
   for(int a=0;a<depth;a++){
      int j=popcount(regmask[ix[a]]&~twice);
      if(j>s+left)return;
      if(j>s)g+=j-s;
   }
   int empty=popcount(B&~once);
   if(empty>s*(s+1)/2+left*6-g-(limit>0?limit:0))return;
 }
 if(!left){
   if(s==1&&(!through||!other))return;
   ++cnt;
   printf("%d %d",ty,s);
   for(int j=0;j<r;j++)printf(" %d",ix[j]);puts("");
   return;
 }
 if(through==3)av&=~pT;
 if(other==3)av&=~pU;
 if(s==2&&through+other==4)av&=~(pT|pU);
 for(;av;av&=av-1){
   if(pop(av)<left)break;
   int v=low(av);z nxt=av&~conf[v];if(pop(nxt)<left-1)continue;
   u k=regmask[v],c=k&once;
   for(u h=c;h;h&=h-1)nxt&=~cover[countr_zero(h)];
   ix[depth]=v;rec(depth+1,nxt,once|k,twice|c,U&~m[v],through+bool(m[v]&tmask),other+bool(m[v]&umask));
 }
}
int main(){
 FILE *f=fopen("masks","r");
 for(int i=0;i<96;i++){
  if(fscanf(f,"%lu",m+i)!=1)return 1;
  for(u h=m[i];h;h&=h-1)cover[countr_zero(h)]|=z(1)<<i;
 }
 int t,u0,e;
 while(scanf("%d%d%d%lu",&t,&u0,&e,&L)==4){
  tmask=1ull<<t;umask=1ull<<u0;emptycell=e<0?0:1ull<<e;T=tmask|umask;B=((1ull<<36)-1)^(T|L|emptycell);pT=cover[t];pU=cover[u0];ty++;
  z allowed=0;
  for(int i=0;i<96;i++){
    regmask[i]=m[i]&B;
    if(popcount(m[i]&L)<=1&&!(m[i]&emptycell))allowed|=z(1)<<i;
  }
  for(int i=0;i<96;i++){
    conf[i]=z(1)<<i;
    for(int j=0;j<96;j++)if(popcount(regmask[i]&regmask[j])>1||(m[i]&m[j]&L))conf[i]|=z(1)<<j;
  }
  for(s=2;s>=1;s--){
    r=11-2*s;nodes=cnt=0;
    rec(0,allowed,0,0,L,0,0);
    fprintf(stderr,"%d %d %ld %ld %.2f\n",ty,s,nodes,cnt,clock()*1.0/CLOCKS_PER_SEC);

  }
 }
}
