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
int table[36][5],deg[36];
Sig val[M],fut[M];
int ord[12],trit[12],mask[12],code[2048],eid[14][11],H[14][2048];
int comp[91][2],hvy[14],W[14][2048];
unsigned activeH[14],special[36];bool skip[14][14];int T=0,maskid[11];u flags[96],checked,first,remain;
void init(){
 int hc=0;
 for(int q=0;q<36;q++)if(deg[q]>2)special[q]=1u<<hc++;
 for(int j=0;j<14;j++){
  activeH[j]=0;
  hvy[j]=0;for(int s=0;s<=L;s++)H[j][s]=W[j][s]=0;
  for(int s=0;s<6;s++){
    int q=j<6?6*j+s:j<12?6*s+j-6:j==12?7*s:5+5*s;
    if(deg[q]>2){
      ++hvy[j];activeH[j]|=special[q];
      for(int a=0;a<deg[q];a++)for(int m=0;m<=L;m++)if((m>>table[q][a])&1)W[j][m]++;
    }
    for(int a=0;a<deg[q];a++)for(int b=0;b<a;b++){
      int edge=(1<<table[q][a])|(1<<table[q][b]);
      for(int m=0;m<=L;m++)if((m&edge)==edge)H[j][m]++;
    }
  }
 }
 int np=0;
 for(int i=0;i<14;i++)for(int j=0;j<14;j++){
   int a=popcount(activeH[i]&~activeH[j]),b=popcount(activeH[j]&~activeH[i]);
   skip[i][j]=(a>1&&b>0)||(b>1&&a>0);
 }
 for(int h=0;h<=6;h++)for(int a=0;a<14;a++)for(int b=0;b<a;b++)if(abs(hvy[a]-hvy[b])==h){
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
       if(skip[comp[i][0]][comp[i][1]]){z.x|=u(1)<<i;z.y|=u(1)<<i;continue;}
       int a=h[comp[i][0]],b=h[comp[i][1]];
       int z0=s==m?W[comp[i][0]][m]-W[comp[i][1]][m]:0;
       z.x|=u(a<b||z0<0)<<i;z.y|=u(a>b||z0>0)<<i;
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
   int a=comp[i][0],b=comp[i][1];if(skip[a][b])continue;
   bool neg=false,pos=false;
   for(int j=1;j<=N&&!(neg&&pos);j++)for(int k=1;k<=j;k++){
      int s=mask[k],m=mask[j];
      int x=H[a][s]+H[a][m]-H[a][m^s],y=H[b][s]+H[b][m]-H[b][m^s];
      if(x<y||W[a][m]<W[b][m])neg=true;if(x>y||W[a][m]>W[b][m])pos=true;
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
    string s;cin>>s;deg[i]=s=="_"?0:s.size();assert(deg[i]>=0&&deg[i]<=5);
    for(int j=0;j<deg[i];j++){table[i][j]=s[j]=='A'?10:s[j]-'0';assert(table[i][j]>=0&&table[i][j]<N);}
  }
  ++T;first=remain=0;
  init();rec(0,L,{});
  cerr<<T<<" "<<first<<" "<<remain<<" cpu "<<clock()*1.0/CLOCKS_PER_SEC<<"\n";
 }
}
