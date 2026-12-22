#include "cases.h"
#include <algorithm>
#include <cassert>
#include <iostream>
#include <ctime>
#include <cstdint>
using namespace std;
int k, perm[12],M[14][12];
uint64_t total,checks,hits;
bool test(){
 int inv[12];for(int i=0;i<12;i++)inv[perm[i]]=i;
 for(int a=0;a<14;a++)for(int b=0;b<a;b++){
   int val[12]={};int neg=0,pos=0;
   for(int i=0;i<11&&!(neg&&pos);i++){
     int u=inv[M[a][perm[i]]],v=inv[M[b][perm[i]]];
     if(u<v){for(int j=u;j<v;j++)if(++val[j]>0)pos=1;}
     else {for(int j=v;j<u;j++)if(--val[j]<0)neg=1;}
   }
   if(!neg||!pos)return false;
 }
 return true;
}
bool reversed_smaller(){
 for(int g=0;g<sz[k];g++){
   auto&a=G[k][g];
   if(perm[0]<a[perm[11]])continue;
   if(perm[0]>a[perm[11]])return true;
   for(int t=1;t<12;t++)if(perm[t]!=a[perm[11-t]]){
      if(perm[t]>a[perm[11-t]])return true;
      break;
   }
 }
 return false;
}
void rec(int depth,int available,unsigned group){
 if(depth==12){
   ++total;
   if(reversed_smaller())return;
   ++checks;if(!test())return;
   ++hits;
   cout<<k;for(int x:perm)cout<<" "<<x;cout<<"\n";
   return;
 }
 for(unsigned t=available;t;t&=t-1){
   int v=__builtin_ctz(t);
   unsigned next=0;
   bool skip=false;
   for(unsigned g=group;g;g&=g-1){
     int i=__builtin_ctz(g);
     if(G[k][i][v]<v){skip=true;break;}
     if(G[k][i][v]==v)next|=1u<<i;
   }
   if(skip)continue;
   perm[depth]=v;
   rec(depth+1,available^(1u<<v),next);
 }
}
int main(){
 for(k=0;k<4;k++){
   for(int i=0;i<14;i++)for(int j=0;j<12;j++)M[i][j]=allM[k][i][j];
   hits=checks=total=0;
   rec(0,4095,(1u<<sz[k])-1);
   assert(total*sz[k]==479001600u);
   cout.flush();
   cerr<<"class "<<k<<" sym "<<sz[k]<<" total "<<total<<" checked "<<checks<<" hits "<<hits<<" cpu "<<clock()*1.0/CLOCKS_PER_SEC<<"\n";
 }
}
