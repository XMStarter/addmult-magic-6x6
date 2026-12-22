#include <algorithm>
#include <array>
#include <cassert>
#include <cmath>
#include <cstring>
#include <ctime>
#include <fstream>
#include <iostream>
#include <numeric>
#include <vector>
using namespace std;
// Search only. verify.py checks all resulting certificates independently.
constexpr int D=11,H=3,K=D*(D+1)/2+H,R=12+12+3,N=K+R-12,M=N+R,Q=112;
static_assert(M<Q);
using Z=long long;
using Vec=array<Z,R>;
struct Grid{vector<int> cell[36];};
constexpr int seq[12]={1,2,3,4,5,6,7,8,9,10,12,13};
constexpr int lower[D]={31,29,23,19,17,13,11,7,5,3,2};
int A[N][R],sg[R],basis[R],used;
alignas(64) double T[R+1][Q];
int pos(int i,int j){return i<6?6*i+j:i<12?6*j+i-6:i==12?7*j:5+5*j;}
void build(const Grid&g,const int*rank){
   memset(A,0,sizeof A);int z[14][K]={};
   auto pairpart=[](int x,int y,auto add){
      for(int a=x;a<D;a++)for(int b=y;b<D;b++){
         int i=max(a,b),j=min(a,b);add(i*(i+1)/2+j);
      }
   };
   vector<vector<int>> high;
   int ref[36]={};
   for(int i=0;i<36;i++)if(g.cell[i].size()>2){
      vector<int> v;
      for(int p:g.cell[i])v.push_back(rank[p]);
      sort(v.begin(),v.end());ref[i]=high.size();high.push_back(v);
   }
   assert(high.size()==H);
   for(int i=0;i<14;i++)for(int j=0;j<6;j++){
      int p=pos(i,j);const auto&u=g.cell[p];
      for(int x=0;x<u.size();x++)for(int y=x+1;y<u.size();y++)
         pairpart(rank[u[x]],rank[u[y]],[&](int k){++z[i][k];});
      if(u.size()>2)++z[i][K-H+ref[p]];
   }
   for(int i=0;i<12;i++)for(int k=0;k<K;k++)A[k][i]=z[seq[i]][k]-z[0][k];
   used=12;
   for(int i=0;i<H;i++)for(int a=0;a<high[i].size();a++)for(int b=a+1;b<high[i].size();b++){
      const auto&x=high[i];assert(x.size()>=3&&x.size()<=4);
      int c=1;for(int u=0;u<x.size();u++)if(u!=a&&u!=b)c*=lower[x[u]];
      pairpart(x[a],x[b],[&](int k){A[k][used]+=c-1;});
      A[K-H+i][used++]=-1;
   }
   for(int i=0;i<H;i++)for(int j=0;j<H;j++)if(i!=j){
      if(high[i].size()<high[j].size())continue;
      bool ok=true;for(int a=0;a<high[j].size();a++)if(high[i][a]>high[j][a])ok=false;
      int c=1;for(int a=high[j].size();a<high[i].size();a++)c*=lower[high[i][a]];
      if(ok){assert(used<R);A[K-H+i][used]=-1;A[K-H+j][used++]=c;}
   }
   for(int i=12;i<R;i++)A[K+i-12][i]=1;
}
bool cert(const Vec&x){
    for(int j=12;j<R;j++)if(x[j]<0)return false;
    bool strict=false;
    for(int i=0;i<K;i++){
       __int128 t=0;for(int j=0;j<R;j++)t+=(__int128)x[j]*A[i][j];
       if(t<0)return false;
       strict|=t!=0;
    }
    return strict;
}
void tableau(){
    for(int j=0;j<Q;j++)T[R][j]=(N<=j&&j<M);
    for(int i=0;i<R;i++){
        int b=0;
        for(int j=0;j<K;j++)b-=A[j][i];
        sg[i]=b<0?-1:1;
        for(int j=0;j<N;j++)T[i][j]=sg[i]*A[j][i];
        for(int j=N;j<Q;j++)T[i][j]=0;
        T[i][M]=abs(b);
        T[i][basis[i]=N+i]=1;
        for(int j=0;j<Q;j++)T[R][j]-=T[i][j];
    }
}
int pivot(){
   constexpr double eps=1e-8;
   tableau();
   for(int h=0;h<200;h++){
      int e=-1;double best=-eps;
      for(int j=0;j<M;j++)if(T[R][j]<best){
          e=j;best=T[R][j];if(h>=65)break;
      }
      if(e<0)return T[R][M]<-eps?1:0;
      int k=-1;double t=1e80;
      for(int i=0;i<R;i++)if(T[i][e]>eps){
          double z=T[i][M]/T[i][e];
          if(z<t-eps||(abs(z-t)<eps&&k>=0&&basis[i]<basis[k]))t=z,k=i;
      }
      if(k<0)return -1;
      basis[k]=e;
      double f=1/T[k][e];
      for(int j=0;j<Q;j++)T[k][j]*=f;
      T[k][e]=1;
      for(int i=0;i<=R;i++)if(i!=k&&abs(T[i][e])>1e-12){
          double d=T[i][e];
          for(int j=0;j<Q;j++)T[i][j]-=d*T[k][j];
          T[i][e]=0;
      }
   }
   return -1;
}
bool solve(Vec&v){
   if(pivot()!=1)return false;
   Z m=1;
   for(int i=0;i<R;i++){
       double x=sg[i]*(T[R][N+i]-1);if(!(abs(x)<1e7))return false;
       int k=1;while(k<=5000 && abs(x*k-nearbyint(x*k))>1.e-6)k++;
       if(k>5000)return false;m=lcm(m,Z(k));if(m>10000000)return false;
   }
   for(int i=0;i<R;i++)v[i]=llround(m*sg[i]*(T[R][N+i]-1));
   return cert(v);
}
void emit(Vec&v){
   Z x[14]{};
   for(int i=0;i<12;i++)x[seq[i]]=v[i],x[0]-=v[i];
   cout<<"[["<<x[0];for(int i=1;i<14;i++)cout<<","<<x[i];
   for(int i=12;i<used;i++)cout<<","<<v[i];
   cout<<"]]\n";
}
int main(){
   vector<Grid> G;int k,i;
   ifstream grids("input");
   while(grids>>k){
      assert(k==D);Grid g;
      for(auto&v:g.cell){string s;assert(grids>>s);if(s!="_")for(char t:s)v.push_back(t=='A'?10:t-'0');}
      G.push_back(g);
   }
   int n=0,ok=0,cache=0;
   Vec prev{};
   while(cin>>i>>k){
      int rank[D];for(int j=0;j<D;j++){int t;assert(cin>>t);rank[t]=j;}
      build(G.at(i-1),rank);Vec v{};
      if(cert(prev)){cache++;ok++;emit(prev);}
      else if(solve(v)){ok++;emit(v);prev=v;}
      else cout<<"null\n";
      n++;
   }
   cerr<<n<<" checked "<<ok<<" solved "<<cache<<" cached CPU "<<clock()*1e-6<<endl;
   return 0;
}
