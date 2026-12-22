#include <algorithm>
#include <array>
#include <bit>
#include <cassert>
#include <cstdint>
#include <ctime>
#include <fstream>
#include <string>
#include <iostream>
using namespace std;
using u=uint64_t;
struct Sig{
 u x,y;
 Sig operator|(Sig b)const{return{x|b.x,y|b.y};}
 void operator|=(Sig b){x|=b.x;y|=b.y;}
 bool ok()const{return (x&y)==~u(0);}
};
constexpr int Nmax=11,Lmax=2047,M=177147;
int N,L;
int table[36][4],deg[36];
Sig val[M],fut[M];
int ord[12],trit[12],mask[12],code[2048],eid[14][11],H[14][2048];
int comp[91][2],hvy[14];
int T=0,maskid[11];u flags[96],checked,first,remain;
void init(){
 for(int j=0;j<14;j++){
  hvy[j]=0;for(int s=0;s<=L;s++)H[j][s]=0;
  for(int s=0;s<6;s++){
    int q=j<6?6*j+s:j<12?6*s+j-6:j==12?7*s:5+5*s;
    if(deg[q]>2)hvy[j]=1;
    for(int a=0;a<deg[q];a++)for(int b=0;b<a;b++){
      int edge=(1<<table[q][a])|(1<<table[q][b]);
      for(int m=0;m<=L;m++)if((m&edge)==edge)H[j][m]++;
    }
  }
 }
 int np=0;
 for(int h:{0,1})for(int a=0;a<14;a++)for(int b=0;b<a;b++)if((hvy[a]^hvy[b])==h){
   if(hvy[b]>hvy[a])comp[np][0]=b,comp[np][1]=a;
   else comp[np][0]=a,comp[np][1]=b;
   ++np;
 }
 assert(np==91);
 for(int m=L;m>0;m--){
    Sig full={};
    for(int q=L^m;q;q&=q-1){int h=m|(q&-q);full|=fut[2*code[h]];}
    for(int s=m;s;s=(s-1)&m){
      int o=code[s]+code[m],h[14];
      for(int a=0;a<14;a++)h[a]=H[a][s]+H[a][m]-H[a][m^s];
      Sig z={};
      for(int i=0;i<64;i++){
       int a=h[comp[i][0]],b=h[comp[i][1]];
       z.x|=u(a<b)<<i;z.y|=u(a>b||hvy[comp[i][0]]>hvy[comp[i][1]])<<i;
      }
      val[o]=z;
      for(int f=L^m;f;f&=f-1)z|=fut[code[s]+code[m|(f&-f)]];
      if(s==m)z|=full;
      fut[o]=z;
    }
 }
}
bool exact(){
 for(int i=64;i<91;i++){
   int a=comp[i][0],b=comp[i][1];
   bool neg=false,pos=hvy[a]!=hvy[b];
   for(int j=1;j<=N&&!(neg&&pos);j++)for(int k=1;k<=j;k++){
      int s=mask[k],m=mask[j];
      int x=H[a][s]+H[a][m]-H[a][m^s],y=H[b][s]+H[b][m]-H[b][m^s];
      if(x<y)neg=true;if(x>y)pos=true;
   }
   if(!neg||!pos)return false;
 }
 return true;
}
void rec(int depth,int bits,Sig got){
 int d=depth+1;
 for(int f=bits;f;f&=f-1){
   int v=f&-f;
   int t=trit[d]=trit[depth]+code[v];
   ord[d]=countr_zero(unsigned(v));mask[d]=mask[depth]|v;
   Sig cur=got,can={};
   if(d<N){
    for(int j=1;j<=d;j++)cur|=val[t+trit[j]],can|=fut[t+trit[j]];
    if(!(can|cur).ok())continue;
    rec(d,bits^v,cur);
   }else{
    for(int j=1;j<=d;j++)cur|=val[t+trit[j]];
    if(!cur.ok())continue;
    ++first;if(!exact())continue;
    ++remain;
    cout<<T;for(int e=1;e<=N;e++)cout<<" "<<ord[e];cout<<"\n";
   }
 }
}
int main(){
 L=Lmax;
 for(int t=1,i=1;t<=L;t*=2,i*=3)code[t]=i;
 for(int s=1;s<=L;s++)code[s]=code[s&-s]+code[s&(s-1)];
 while(cin>>N){
  L=(1<<N)-1;
  for(int i=0;i<36;i++){
    string s;cin>>s;deg[i]=s.size();assert(deg[i]>=1&&deg[i]<=4);
    for(int j=0;j<deg[i];j++){table[i][j]=s[j]=='A'?10:s[j]-'0';assert(table[i][j]>=0&&table[i][j]<N);}
  }
  ++T;first=remain=0;
  init();rec(0,L,{});
  cerr<<T<<" "<<first<<" "<<remain<<" cpu "<<clock()*1.0/CLOCKS_PER_SEC<<"\n";
 }
}
