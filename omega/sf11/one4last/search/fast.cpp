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
#define PROFILE 433333
#endif
constexpr int D=11,H=6,K=66+H,
R=12+H*3+3+H*(H-1)/2,N=K+R-12,M=N+R,Q=(M+8)&~7;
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
void emit(const Vec&v){
   cout.put(13);
   for(auto x:v){
       unsigned long long m=x<0?-2*x-1:2*x;
       while(m>127){cout.put(char((m&127)|128));m>>=7;}
       cout.put(char(m));
   }
}
// Reuse of the latest weights without building a simplex tableau.
// Computation in X, then two-dimensional partial sums to pass to d.
struct Shortcut {
 int ident=-1;
 Vec vec{};
 Z raw[11][11],base[H];
 void init(const Grid&g,int key,const Vec&v){
    ident=key;vec=v;
    memset(raw,0,sizeof raw); Z lines[14]{},weight[36]{};
    for(int k=0;k<12;k++){lines[seq[k]]=v[k];lines[0]-=v[k];}
    for(int i=0;i<14;i++)for(int j=0;j<6;j++)weight[pos(i,j)]+=lines[i];
    for(int h=0;h<H;h++)base[h]=weight[g.high[h]];
    for(int i=0;i<36;i++)for(int x:g.cell[i])for(int y:g.cell[i])if(x<y)
       raw[x][y]+=weight[i];
 }
 bool accept(const Grid&g,int key,const Vec&v,const int*rank){
    if(ident!=key||vec!=v)init(g,key,v);
    Z high[H],m[11][11];int x[H][4],d[H];int k=12;
    for(int i=0;i<11;i++)for(int j=0;j<11;j++)m[rank[i]][rank[j]]=raw[i][j];
    for(int i=0;i<H;i++){
       high[i]=base[i];
       const auto&w=g.cell[g.high[i]];d[i]=w.size();
       for(int a=0;a<d[i];a++)x[i][a]=rank[w[a]];
       sort(x[i],x[i]+d[i]);
       for(int a=0;a<d[i];a++)for(int b=a+1;b<d[i];b++){
          Z z=v[k++];if(!z)continue;
          high[i]-=z;
          int y[2],p=0;
          for(int u=0;u<d[i];u++)if(u!=a&&u!=b)y[p++]=x[i][u];
          int l=x[i][a],r=x[i][b];
          m[l][r]+=z*(lower[y[0]]*(p==1?1:lower[y[1]])-1);
          if(p==2)m[y[0]][y[1]]+=z*(lower[l]+lower[r]-2);
       }
    }
    for(int i=0;i<H;i++)for(int j=0;j<H;j++)if(i!=j&&d[j]==3){
       const int *s=x[i],*t=x[j];
       if(s[0]>t[0]||s[1]>t[1]||s[2]>t[2])continue;
       Z z=v[k++];if(!z)continue;
       int c=d[i]==3?1:lower[s[3]];
       high[i]-=z;high[j]+=z*c;
       m[s[1]][s[2]]+=z*c*(gap[s[0]]-gap[t[0]]);
       m[t[0]][s[2]]+=z*c*(gap[s[1]]-gap[t[1]]);
       m[t[0]][t[1]]+=z*c*(gap[s[2]]-gap[t[2]]);
       for(int a=0;a<3;a++)for(int b=0;b<a;b++)m[s[a]][s[b]]+=z*(c-1);
    }
    bool pos=false;
    for(auto h:high){if(h<0)return false;pos|=h>0;}
    for(int a=0;a<11;a++){
       for(int b=1;b<11;b++)m[a][b]+=m[a][b-1];
       if(a)for(int b=0;b<11;b++)m[a][b]+=m[a-1][b];
       for(int b=0;b<=a;b++){
         Z z=m[a][b]+m[b][a];if(z<0)return false;pos|=z>0;
       }
    }
    return pos;
 }
};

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
   Shortcut quick;Vec prev[12]{};int h=0;
   while(cin>>i){
      int rank[D];for(int j=0;j<D;j++){int t;assert(cin>>t);rank[t]=j;}
      if(h&&quick.accept(G.at(i-1),i,prev[0],rank)){
          cache++;ok++;cout.put(1);n++;continue;
      }
      build(G.at(i-1),rank);Vec v{};
      int j=h?1:0;
      while(j<h&&!cert(prev[j]))j++;
      if(j<h){cache++;ok++;cout.put(1+j);swap(prev[j],prev[0]);}
      else if(solve(v)){ok++;emit(v);if(h<12)h++;for(int q=h-1;q>0;q--)prev[q]=prev[q-1];prev[0]=v;}
      else cout.put(0);
      if(++n%200000==0)cerr<<n<<" checked "<<ok<<" solved "<<cache<<" cached CPU "<<clock()*1e-6<<endl;
   }
   cerr<<n<<" checked "<<ok<<" solved "<<cache<<" cached CPU "<<clock()*1e-6<<endl;
return 0;
}
