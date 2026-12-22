#include <algorithm>
#include <array>
#include <cassert>
#include <ctime>
#include <cstring>
#include <cmath>
#include <fstream>
#include <iostream>
#include <numeric>
#include <string>
#include <vector>
using namespace std;
// Search for weights. The rigorous check is done separately in intcheck.cpp.
#ifndef PROFILE
#define PROFILE 4433
#endif
constexpr int D=11,H=PROFILE==44333?5:4,K=66+H,
R=12+H*3+6+H*(H-1)/2,N=K+R-12,M=N+R,Q=(M+8)&~7;
static_assert(M<Q);
using Z=long long;
using Vec=array<Z,R>;
struct Grid{vector<int> cell[36]; int high[H];};
constexpr int seq[12]={1,2,3,4,5,6,7,8,9,10,12,13};
constexpr int gap[D]={21,19,17,15,13,11,9,7,5,3,2};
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
   int high[H][4],d[H],ref[36]={};
   for(int j=0;j<H;j++){
      int i=g.high[j];ref[i]=j;
      d[j]=g.cell[i].size();assert(d[j]==3||d[j]==4);
      for(int k=0;k<d[j];k++)high[j][k]=rank[g.cell[i][k]];
      sort(high[j],high[j]+d[j]);
   }
   for(int i=0;i<14;i++)for(int j=0;j<6;j++){
      int p=pos(i,j);const auto&u=g.cell[p];
      for(int x=0;x<u.size();x++)for(int y=x+1;y<u.size();y++)
         pairpart(rank[u[x]],rank[u[y]],[&](int k){++z[i][k];});
      if(u.size()>2)++z[i][K-H+ref[p]];
   }
   for(int i=0;i<12;i++)for(int k=0;k<K;k++)A[k][i]=z[seq[i]][k]-z[0][k];
   used=12;
   for(int i=0;i<H;i++)for(int a=0;a<d[i];a++)for(int b=a+1;b<d[i];b++){
      auto&x=high[i];int c=1;
      for(int u=0;u<d[i];u++)if(u!=a&&u!=b)c*=lower[x[u]];
      pairpart(x[a],x[b],[&](int k){A[k][used]+=c-1;});
      if(d[i]==4){
          int rest[2],z=0;
          for(int u=0;u<4;u++)if(u!=a&&u!=b)rest[z++]=x[u];
          int l=lower[x[a]]+lower[x[b]]-2;
          pairpart(rest[0],rest[1],[&](int k){A[k][used]+=l;});
      }
      A[66+i][used++]=-1;
   }
   for(int i=0;i<H;i++)for(int j=0;j<H;j++)if(i!=j&&d[i]>=d[j]){
      auto&x=high[i];auto&y=high[j];
      if(x[0]>y[0]||x[1]>y[1]||x[2]>y[2])continue;
      if(d[j]==4 && x[3]>y[3])continue;
      assert(used<R);
      int a=d[i]==3?1:lower[x[3]];
      auto quad=[&](int u,int v,int c){
          if(c)pairpart(u,v,[&](int k){A[k][used]+=c;});
      };
      // Two cells of degree four
      if(d[j]==4){
          for(int t=0;t<4;t++){
              int z[3],u=0;
              for(int e=0;e<4;e++)if(e!=t)z[u++]=(e<t?y[e]:x[e]);
              int diff=gap[x[t]]-gap[y[t]];
              quad(z[0],z[1],diff*lower[z[2]]);
              quad(z[0],z[2],diff);quad(z[1],z[2],diff);
          }
          A[66+i][used]=-1;A[66+j][used++]=1;
          continue;
      }
      quad(x[1],x[2],a*(gap[x[0]]-gap[y[0]]));
      quad(y[0],x[2],a*(gap[x[1]]-gap[y[1]]));
      quad(y[0],y[1],a*(gap[x[2]]-gap[y[2]]));
      if(a>1)for(int u=0;u<3;u++)for(int v=0;v<u;v++)quad(x[u],x[v],a-1);
      A[66+i][used]=-1;A[66+j][used++]=a;
   }
   for(int i=12;i<R;i++)A[K+i-12][i]=1;
}
bool cert(const Vec&x){
    for(Z q:x)if(q>1000000000000LL||q< -1000000000000LL)return false;
    for(int j=12;j<R;j++)if(x[j]<0)return false;
    bool strict=false;
    for(int i=0;i<K;i++){
       Z t=0;for(int j=0;j<R;j++)t+=x[j]*A[i][j];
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
   cout<<"[0,[["<<x[0];for(int i=1;i<14;i++)cout<<","<<x[i];
   for(int i=12;i<used;i++)cout<<","<<v[i];
   cout<<"]]]\n";
}
int main(int argc,char**argv){
   ios::sync_with_stdio(false);cin.tie(nullptr);
   vector<Grid> G;int k,i;
   ifstream grids(argv[1]);
   while(grids>>k){
      assert(k==D);Grid g;
      for(auto&v:g.cell){string s;assert(grids>>s);if(s!="_")for(char t:s)v.push_back(t=='A'?10:t-'0');}
      vector<int> h;
      for(int k=0;k<36;k++)if(g.cell[k].size()>2)h.push_back(k);
      assert(h.size()==H);sort(h.begin(),h.end(),[&](int i,int j){return g.cell[i]<g.cell[j];});
      copy(h.begin(),h.end(),g.high);G.push_back(g);
   }
   int n=0,ok=0,cache=0;
   Vec prev[12]{};int h=0;
   while(cin>>i){
      int rank[D];for(int j=0;j<D;j++){int t;assert(cin>>t);rank[t]=j;}
      build(G.at(i-1),rank);Vec v{};
      int j=0;
      while(j<h&&!cert(prev[j]))j++;
      if(j<h){cache++;ok++;emit(prev[j]);swap(prev[j],prev[0]);}
      else if(solve(v)){ok++;emit(v);if(h<12)h++;for(int q=h-1;q>0;q--)prev[q]=prev[q-1];prev[0]=v;}
      else cout<<"null\n";
      if(++n%200000==0)cerr<<n<<" checked "<<ok<<" solved "<<cache<<" cached CPU "<<clock()*1e-6<<endl;
   }
   cerr<<n<<" checked "<<ok<<" solved "<<cache<<" cached CPU "<<clock()*1e-6<<endl;
return 0;
}
