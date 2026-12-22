#include <algorithm>
#include <array>
#include <cassert>
#include <cstdint>
#include <ctime>
#include <iostream>
#include <string>
#include <vector>
using namespace std;
using U=uint64_t;
constexpr U B=64000000000000ULL;
constexpr int H=1200,J=H+1;
constexpr int M=120;
int val[M],cc[M];
int pr[3],base[3],stride[3],n,kmax;
vector<int> primes;
int highest(U p){int k=0;for(U f=1;f<=B/p;f*=p)++k;return k;}
void build(int p,int q,int r){
 n=0;kmax=1;
 pr[0]=p;pr[1]=q;pr[2]=r;
 for(int k=0;k<3;k++){
   stride[k]=kmax;
   base[k]=highest(pr[k])+1;
   kmax*=base[k];
 }
 for(int x=1;x<=H-15;x++){
   int u=x,c=0;
   for(int k=0;k<3;k++)while(u%pr[k]==0)u/=pr[k],c+=stride[k];
   if(u==1){
     assert(n<M);val[n]=x;cc[n++]=x+J*c;
   }
 }
}
template<class F> void enumerate(F&& record){
 for(int i=0;i<n;i++){
  int s=val[i];if(6*s>=H)break;
  int ci=cc[i];
  for(int j=i+1;j<n;j++){
   if(s+5*val[j]>=H)break;
   int t=s+val[j],cj=ci+cc[j];
   for(int k=j+1;k<n;k++){
    if(t+4*val[k]>=H)break;
    int u=t+val[k],ck=cj+cc[k];
    for(int l=k+1;l<n;l++){
     if(u+3*val[l]>=H)break;
     int v=u+val[l],cl=ck+cc[l];
     for(int m=l+1;m<n;m++){
      if(v+2*val[m]>=H)break;
      int h=H-v-val[m],cm=cl+cc[m];
      for(int y=m+1;y<n&&val[y]<=h;y++)record(cm+cc[y],i,j,k,l,m,y);
     }
    }
   }
  }
 }
}
U cases,lines,six,allp,pairs,pmx;
int triple;
U power[46][3];
bool useful(int id){
 int a=id%base[0],b=id/base[0]%base[1],c=id/stride[2];
 if(!a||!b||!c||(a+1)*(b+1)*(c+1)<36)return false;
 return power[c][2]<=B/power[b][1]/power[a][0];
}
void process(int p,int q,int r){
 build(p,q,r);
 if(n<36)return;
 int s=0;for(int j=0;j<36;j++)s+=val[j];
 if(s>6*H)return;
 for(int j=0;j<3;j++){
  power[0][j]=1;
  for(int i=1;i<base[j];i++)power[i][j]=power[i-1][j]*pr[j];
 }
 ++triple;
 vector<uint16_t>cnt(kmax*J);
 U sum=0;
 vector<U>decoded(kmax,0);
 for(int k=0;k<kmax;k++){
   U A=power[k%base[0]][0],B1=power[k/base[0]%base[1]][1],C=power[k/stride[2]][2];
   if(C<=B/A/B1)decoded[k]=A*B1*C;
 }
 enumerate([&](int key,int a,int b,int c,int d,int e,int f){
   assert(key>=0&&key<kmax*J);
   assert(key%J==val[a]+val[b]+val[c]+val[d]+val[e]+val[f]);
   assert(decoded[key/J]==U(val[a])*val[b]*val[c]*val[d]*val[e]*val[f]);
   assert(cnt[key]<65535);cnt[key]++;sum++;
 });
 U co=0,li=0,mx=0,ps=0;
 for(int x=0;x<kmax;x++)if(useful(x)){
   bool seen=false;
   for(int i=0;i<=H;i++)if(int f=cnt[x*J+i];f>=14){
    co++;li+=f;mx=max(mx,U(f));seen=true;
   }
   ps+=seen;
 }
 cerr<<p<<" "<<q<<" "<<r<<" n="<<n<<" tuples="<<sum<<" Ps="<<ps<<" pairs="<<co<<" lines="<<li<<" peak="<<mx<<" cpu="<<clock()*1e-6<<'\n';
 cases+=co;lines+=li;six+=sum;allp+=ps;pmx=max(pmx,mx);
}
int main(int argc,char**argv){
 for(int p=2;p<=(H-15)/6;p++){
  bool ok=true;
  for(int q:primes)if(p%q==0){ok=false;break;}
  if(ok)primes.push_back(p);
 }
 for(int p:primes)for(int q:primes)if(p<q)for(int r:primes)if(r>q)process(p,q,r);
 cerr<<"triples="<<triple<<" Ps="<<allp<<" tuples="<<six<<" pairs="<<cases<<" lines="<<lines<<" peak="<<pmx<<" cpu="<<clock()*1e-6<<endl;
}
