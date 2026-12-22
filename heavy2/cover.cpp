#include <algorithm>
#include <bit>
#include <cstdint>
#include <ctime>
#include <fstream>
#include <iostream>
using namespace std;
using u=uint64_t;
using z=__uint128_t;
constexpr u ALL=(1ull<<36)-1;
constexpr z ID=(z(1)<<96)-1;
u mask0[96],normal[96],heavy;
z conflicts[96],cell[36],H[6];
int need[6],hh[6],n,idx[11],want,typ;
u nodes[12],num[2],sumw[2];
int pop(z m){return popcount(u(m))+popcount(u(m>>64));}
int low(z m){return u(m)?countr_zero(u(m)):64+countr_zero(u(m>>64));}
void rec(int depth,z avail,u once,u twice,z used){
 ++nodes[depth];int left=11-depth;
 if(left==0){
   u emp=ALL&~(heavy|once);
   int z0=popcount(emp);
   if(z0>1)return;
   for(int a=0;a<depth;a++)if(popcount(normal[idx[a]]&~twice)>1)return;
   for(int i=0;i<n;i++){
      if(need[i])return;
      for(int j=0;j<i;j++)if(!((H[i]^H[j])&used))return;
   }
   ++num[z0];cout<<typ<<" "<<z0;for(int a:idx)cout<<" "<<a;cout<<"\n";
   return;
 }
 if(pop(avail)<left)return;
 if(depth>=6){
    int zero=0;
    for(int a=0;a<depth;a++){
       u m=normal[idx[a]]&~twice;
       int s=popcount(m);
       if(s>left+1)return;
       if(!s)zero++;
       if(s==left+1){
         z vv=0;
         for(;m;m&=m-1)vv|=cell[countr_zero(m)];
         avail&=vv;
       }
    }
    if(zero>11-(4+want))return;
    if(pop(avail)<left)return;
 }
 int best=9999;z choices=avail;
 for(int i=0;i<n;i++)if(need[i]){
    z f=avail&H[i];
    int b=pop(f)-need[i];
    if(b<0||left<need[i])return;
    if(b<best){best=b;choices=f;}
 }
 if(best==9999&&depth>0){
    // If a chosen mark still has several single incidences, some must be paired.
    for(int a=0;a<depth;a++){
      u m=normal[idx[a]]&~twice;
      int s=popcount(m);if(s<2)continue;
      z f=0;int absent=0;
      for(;m;m&=m-1){
         z r=avail&cell[countr_zero(m)];
         if(!r&&++absent>1)return;
         f|=r;
      }
      int b=pop(f)-(s-1);
      if(b<0)return;
      if(b<best){best=b;choices=f;}
    }
 }
 for(;choices;choices&=choices-1){
   int v=low(choices);
   z bit=z(1)<<v;avail^=bit;
   z next=avail&~conflicts[v];
   if(pop(next)<left-1)continue;
   u w=normal[v],c=w&once;
   for(u f=c;f;f&=f-1)next&=~cell[countr_zero(f)];
   for(int j=0;j<n;j++)if(bit&H[j]&&!--need[j])next&=~H[j];
   idx[depth]=v;rec(depth+1,next,once|w,twice|c,used|bit);
   for(int j=0;j<n;j++)if(bit&H[j])need[j]++;
 }
}
int main(){
 ifstream in("masks");for(int i=0;i<96;i++){
   in>>mask0[i];
   for(u m=mask0[i];m;m&=m-1)cell[countr_zero(m)]|=z(1)<<i;
 }
 int mult;
 while(cin>>mult>>n){
   ++typ;heavy=0;want=0;
   for(int i=0;i<n;i++){
     cin>>hh[i]>>need[i];H[i]=cell[hh[i]];heavy|=1ull<<hh[i];want+=need[i]-2;
   }
   for(int i=0;i<96;i++)normal[i]=mask0[i]&~heavy;
   for(int i=0;i<96;i++){
     conflicts[i]=z(1)<<i;
     for(int j=0;j<96;j++)if(popcount(normal[i]&normal[j])>1)conflicts[i]|=z(1)<<j;
   }
   fill(begin(nodes),end(nodes),0);num[0]=num[1]=0;
   rec(0,ID,0,0,0);
   for(int i=0;i<2;i++)sumw[i]+=num[i]*mult;
   cerr<<typ<<" "<<n<<" "<<want<<" "<<num[0]<<" "<<num[1]<<" nodes";
   for(u j:nodes)cerr<<" "<<j;
   cerr<<" CPU "<<clock()*1.0/CLOCKS_PER_SEC<<"\n";

 }
 cerr<<"TOTAL "<<sumw[0]<<" "<<sumw[1]<<"\n";
}
