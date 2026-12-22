#include <bit>
#include <climits>
#include <cmath>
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
constexpr int N=120;
int values[N],cc[N];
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
     assert(n<N);values[n]=x;cc[n++]=x+J*c;
   }
 }
}
template<class F> void enumerate(F&& record){
 // Put the maximum outside to get lists sorted by their maximum.
 for(int y=5;y<n;y++){
  int h=H-values[y];
  for(int i=0;i<y-4;i++){
   int s=values[i];if(5*s>=h)break;
   int ci=cc[i]+cc[y];
   for(int j=i+1;j<y-3;j++){
    if(s+4*values[j]>=h)break;
    int t=s+values[j],cj=ci+cc[j];
    for(int k=j+1;k<y-2;k++){
     if(t+3*values[k]>=h)break;
     int u=t+values[k],ck=cj+cc[k];
     for(int l=k+1;l<y-1;l++){
      if(u+2*values[l]>=h)break;
      int v=h-u-values[l],cl=ck+cc[l];
      for(int m=l+1;m<y&&values[m]<=v;m++)record(cl+cc[m],i,j,k,l,m,y);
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
struct Line {int a[6];};
long long calls=0,nodes=0,leaves=0;
int S,M=0;
#include "solve.hpp"
int low,high,mode,emin[N][3],first=0,last=INT_MAX;
U pairs1,lines1,pairs2,lines2,pairs3,lines3;
U marker=0;
int sift(int code,int lo,int hi,const vector<U>&table){
 int e0=code%base[0], e1=code/base[0]%base[1], e2=code/stride[2];
 U P=power[e0][0]*power[e1][1]*power[e2][2];
 int hist[N]{};
 U a[1024];
 int size=hi-lo;
 assert(size<=1024);
 for(int j=0;j<size;j++){
  U w=table[lo+j];a[j]=w;
  for(int k=0;k<6;k++,w>>=7)hist[w&127]++;
 }
 for(;;){
   int rem=0;
   for(int j=0;j<size;j++){
    U w=a[j];
    int i=w&127,b=(w>>7)&127,c=(w>>14)&127,d=(w>>21)&127,e=(w>>28)&127,f=w>>35;
    if(min({hist[i],hist[b],hist[c],hist[d],hist[e],hist[f]})<2 ||
       (hist[i]>=3)+(hist[b]>=3)+(hist[c]>=3)+(hist[d]>=3)+(hist[e]>=3)+(hist[f]>=3)<2){
      --hist[i];--hist[b];--hist[c];--hist[d];--hist[e];--hist[f];
    }else a[rem++]=w;
   }
   if(rem<14)return 0;
   if(rem==size)break;
   size=rem;
 }
 int z=0,three=0;
 int active[N],sum=0,ex[3]{},times[3]{};
 M=0;
 for(int i=0;i<n;i++)if(hist[i]>=2){
  three+=hist[i]>=3;active[z++]=i;sum+=values[i];
  for(int j=0;j<3;j++)ex[j]+=emin[i][j],times[j]+=emin[i][j]>0;
  if(z==36&&sum>6*S)return 0;
  if(z>36)sum-=values[active[z-37]];
  if(!M&&z>=36&&three>=12&&sum>=6*S&&times[0]>=6&&times[1]>=6&&times[2]>=6&&ex[0]>=6*e0&&ex[1]>=6*e1&&ex[2]>=6*e2)M=values[i];
 }
 if(!M)return 0;
 ++pairs2;lines2+=size;
 int d=0,g=0,peak=0,ct=0;
 for(int j=0;j<size;j++){
  U w=a[j];
  if(int(w>>35)!=peak){peak=w>>35;ct++;g=0;}
  if(++g==2)d++;
 }
 if(ct<6||ct+d<12||values[peak]<M)return 0;
 ++pairs3;lines3+=size;
 if(mode==0)return 1;
 if(mode==1){cout<<P<<' '<<S<<' '<<size<<' '<<M<<'\n';return 1;}
 static vector<Line> v;
 v.resize(size);
 for(int j=0;j<size;j++){
   U w=a[j];
   for(int k=0;k<6;k++,w>>=7)v[j].a[k]=values[w&127];
 }
 solve(P,v);
 return 1;
}
void process(int p,int q,int r){
 build(p,q,r);
 if(n<36)return;
 int s=0;for(int j=0;j<36;j++)s+=values[j];
 if(s>6*H)return;
 for(int j=0;j<3;j++){
  power[0][j]=1;
  for(int i=1;i<base[j];i++)power[i][j]=power[i-1][j]*pr[j];
  for(int i=0;i<n;i++)emin[i][j]=cc[i]/J/stride[j]%base[j];
 }
 ++triple;
 if(triple<low||triple>high)return;
 vector<uint16_t>cnt(kmax*J);
 U sum=0;
 enumerate([&](int k,int,int,int,int,int,int){if(cnt[k]!=65535)cnt[k]++;sum++;});
 U co=0,li=0,mx=0,ps=0;
 vector<int> mp(kmax,-1);
 struct Group{int code,s,begin,end;};
 vector<Group> jobs;
 int ids=0;
 for(int x=0;x<kmax;x++)if(useful(x)){
   bool seen=false;
   int sz=0,vs[N],E[3],w=0,B0=0,inf[3][46]{};
   for(int j=0;j<3;j++)E[j]=x/stride[j]%base[j];
   for(int i=0;i<n;i++)if(emin[i][0]<=E[0]&&emin[i][1]<=E[1]&&emin[i][2]<=E[2]){
     vs[sz++]=values[i];
     for(int j=0;j<3;j++)inf[j][emin[i][j]]++;
   }
   bool okay=sz>=36;
   if(okay)for(int j=0;j<3;j++){
     int lcount=36,hcount=36,us=0,ls=0;
     for(int k=0;k<=E[j];k++){
       int z=min(lcount,inf[j][k]);lcount-=z;ls+=z*k;
       z=min(hcount,inf[j][E[j]-k]);hcount-=z;us+=z*(E[j]-k);
     }
     if(6*E[j]<ls||6*E[j]>us)okay=false;
   }
   if(okay)for(int j=0;j<36;j++)w+=vs[j],B0+=vs[sz-1-j];
   for(int i=0;i<=H;i++)if(int f=cnt[x*J+i];f>=14){
    co++;li+=f;mx=max(mx,U(f));seen=true;
    if(!okay||6*i<w||6*i>B0||i<6*r+15)continue;
    assert(f<=1024);
    if(mp[x]<0)mp[x]=ids++*J;
    jobs.push_back({x,i,0,f});pairs1++;lines1+=f;
   }
   ps+=seen;
 }
 vector<uint16_t>().swap(cnt);
 vector<int> off(ids*J,-1);
 cerr<<"support="<<triple<<" "<<p<<" "<<q<<" "<<r<<" n="<<n<<" tuples="<<sum<<" Ps="<<ps<<" pairs="<<co<<" lines="<<li<<" peak="<<mx<<" jobs="<<jobs.size()<<" cpu="<<clock()*1e-6<<endl;
 cases+=co;lines+=li;six+=sum;allp+=ps;pmx=max(pmx,mx);
 for(int l=0,h;l<int(jobs.size());l=h){
   h=l;
   int sz=0;
   while(h<int(jobs.size())&&sz+jobs[h].end<=16000000){
      auto&g=jobs[h++];
      g.begin=sz;off[mp[g.code]+g.s]=sz;g.end+=sz;sz=g.end;
   }
   assert(h>l);
   if(h<=first||l>=last){for(int t=l;t<h;t++)off[mp[jobs[t].code]+jobs[t].s]=-1;continue;}
   vector<U> table(sz);
   enumerate([&](int k,int i,int j,int a,int b,int c,int d){
       int u=mp[k/J];if(u<0)return;
       int&ptr=off[u+k%J];if(ptr<0)return;
       table[ptr++]=U(i)|(U(j)<<7)|(U(a)<<14)|(U(b)<<21)|(U(c)<<28)|(U(d)<<35);
   });
   for(int t=l;t<h;t++){
     auto &g=jobs[t];
     int&ptr=off[mp[g.code]+g.s];assert(ptr==g.end);ptr=-1;
     if(t<first||t>=last)continue;
     S=g.s;sift(g.code,g.begin,g.end,table);
     if(mode==2&&(t-l+1)%10000==0)cerr<<"progress "<<triple<<" "<<t+1<<" of "<<jobs.size()<<" cpu="<<clock()*1e-6<<endl;
   }
   cerr<<"batch "<<triple<<" "<<h<<" of "<<jobs.size()<<" sift="<<pairs3<<" nodes="<<nodes<<" cpu="<<clock()*1e-6<<endl;
 }
}
int main(int argc,char**argv){
 ios::sync_with_stdio(false);cin.tie(nullptr);
 low=atoi(argv[1]);high=atoi(argv[2]);mode=atoi(argv[3]);
 if(argc>4){assert(argc==6&&low==high);first=atoi(argv[4]);last=atoi(argv[5]);assert(0<=first&&first<last);cerr<<"range="<<first<<".."<<last<<" (end excluded)"<<endl;}
 for(int p=2;p<=(H-15)/6;p++){
  bool ok=true;
  for(int q:primes)if(p%q==0){ok=false;break;}
  if(ok)primes.push_back(p);
 }
 for(int p:primes)for(int q:primes)if(p<q)for(int r:primes)if(r>q)process(p,q,r);
 cerr<<"triples="<<triple<<" Ps="<<allp<<" tuples="<<six<<" pairs="<<cases<<" lines="<<lines<<" peak="<<pmx<<" p1="<<pairs1<<" l1="<<lines1<<" p2="<<pairs2<<" l2="<<lines2<<" p3="<<pairs3<<" l3="<<lines3<<" calls="<<calls<<" nodes="<<nodes<<" leaves="<<leaves<<" cpu="<<clock()*1e-6<<endl;
}
