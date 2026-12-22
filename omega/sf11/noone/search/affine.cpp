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
#ifndef PROFILE
#define PROFILE 3333
#endif
constexpr int D=11,R=24,H=PROFILE==4333?4:3,K=H==4?1365:364,Q=(2*K+R+8)&~7;
constexpr int seq[12]={1,2,3,4,5,6,7,8,9,10,12,13};
using Z=long long;
using Vec=array<Z,R>;
struct Grid{vector<int> cell[36];};
int mono[12*12*12*12],mul[12][K],sz[5];
int coeff[4][2048][K];
int B[R][2*K],sg[R],basis[R],used;
alignas(64)double T[R+1][Q];
int pos(int i,int j){return i<6?6*i+j:i<12?6*j+i-6:i==12?7*j:5+5*j;}
void init(){
    int n=0;
    for(int a=0;a<=(H==4?11:0);a++)for(int b=a;b<=11;b++)for(int c=b;c<=11;c++)for(int d=c;d<=11;d++){
        int idx=((a*12+b)*12+c)*12+d;
        mono[idx]=n;
        if(!a)for(int j=1;j<=11;j++){
            int v[]={j,b,c,d};sort(v,v+4);
            mul[j][n]=((v[0]*12+v[1])*12+v[2])*12+v[3];
        }
        n++;sz[!!a+!!b+!!c+!!d]=n;
    }
    assert(n==K);
    for(int j=1;j<=11;j++)for(int t=0;t<sz[H-1];t++)mul[j][t]=mono[mul[j][t]];
    for(int m=0;m<4;m++){
        int L=m==0||m==3?11:10;
        coeff[m][0][0]=1;
        for(int s=1;s<2048;s++){
            int u=__builtin_popcount(s);
            if(u>H)continue;
            int k=__builtin_ctz(s);
            int b=m==2?23-2*k:m==3?25-2*k:k==10?2:21-2*k;
            auto*p=coeff[m][s&(s-1)],*q=coeff[m][s];
            for(int t=0;t<sz[u-1];t++)if(p[t]){
                q[t]+=b*p[t];
                for(int j=k+1;j<=L;j++)q[mul[j][t]]+=p[t];
            }
        }
    }
}
void build(const Grid&g,const int*r,int m){
    int mask[36];
    for(int i=0;i<36;i++){mask[i]=0;for(int u:g.cell[i])mask[i]|=1<<r[u];}
    int Z[K]={};
    memset(B,0,sizeof B);
    for(int h=-1;h<12;h++){
        auto*y=h<0?Z:B[h];int l=h<0?0:seq[h];
        for(int j=0;j<6;j++){
            int k=mask[pos(l,j)];auto*p=coeff[m][k];
            for(int t=0;t<sz[__builtin_popcount(k)];t++)y[t]+=p[t];
        }
        if(h>=0)for(int t=0;t<K;t++)y[t]-=Z[t];
    }
}
int active;
void affine(int k){
    active=k;
    for(int i=0;i<12;i++){
        auto*y=B[12+i];
        memset(y,0,sizeof B[i]);
        for(int t=0;t<sz[H-1];t++)y[mul[k][t]]=B[i][t];
        for(int t=sz[H-1];t<K;t++)y[K+t]=B[i][t];
    }
}
bool cert(const Vec&x){
    for(int j=0;j<2*K;j++){
        __int128 t=0;for(int i=0;i<R;i++)t+=(__int128)B[i][j]*x[i];
        if(t<(j==0))return false;
    }
    return true;
}
bool solve(Vec&v){
    int n=0;
    for(int t=1;t<2*K;t++){
        int z=0;
        for(int i=0;i<R;i++)z|=B[i][t],T[i][n]=B[i][t];
        n+=z!=0;
    }
    int M=n+R,W=(M+8)&~7;
    memset(T[R],0,sizeof T[R]);
    for(int i=0;i<R;i++){
        sg[i]=B[i][0]>0?-1:1;
        if(sg[i]<0)for(int j=0;j<n;j++)T[i][j]=-T[i][j];
        memset(T[i]+n,0,(W-n)*sizeof(double));
        T[i][M]=abs(B[i][0]);T[i][basis[i]=n+i]=1;
        for(int j=0;j<n;j++)T[R][j]-=T[i][j];
        T[R][M]-=T[i][M];
    }
    constexpr double eps=1.e-7;
    bool ok=false;
    for(int h=0;h<100;h++){
        int e=-1;double best=-eps;
        for(int j=0;j<M;j++)if(T[R][j]<best)e=j,best=T[R][j];
        if(e<0){ok=T[R][M]<-eps;break;}
        int k=-1;double t=1e80;
        for(int i=0;i<R;i++)if(T[i][e]>eps){
            double z=T[i][M]/T[i][e];
            if(z<t-eps||(abs(z-t)<eps&&k>=0&&basis[i]<basis[k]))t=z,k=i;
        }
        if(k<0)return false;
        basis[k]=e;
        double f=1/T[k][e];
        for(int j=0;j<W;j++)T[k][j]*=f;
        T[k][e]=1;
        for(int i=0;i<=R;i++)if(i!=k&&abs(T[i][e])>1e-12){
            double d=T[i][e];
            for(int j=0;j<W;j++)T[i][j]-=d*T[k][j];
            T[i][e]=0;
        }
    }
    if(!ok)return false;
    Z m=1;
    for(int i=0;i<R;i++){
        double x=sg[i]*(T[R][n+i]-1);if(!(abs(x)<1e4))return false;
        int k=1;while(k<=3000&&abs(x*k-nearbyint(x*k))>1.e-5)k++;
        if(k>3000)return false;m=lcm(m,Z(k));if(m>10000000)return false;
    }
    for(int i=0;i<R;i++)v[i]=llround(m*sg[i]*(T[R][n+i]-1));
    return cert(v);
}
void emit(const Z*v){
   Z x[14]{};
   for(int i=0;i<12;i++)x[seq[i]]=v[i],x[0]-=v[i];
   cout<<"["<<x[0];for(int i=1;i<14;i++)cout<<","<<x[i];cout<<"]";
}
int main(int argc,char**argv){
   ios::sync_with_stdio(false);cin.tie(nullptr);init();
   vector<Grid> G;int k,i;
   ifstream grids(argv[1]);
   while(grids>>k){
      assert(k==D);Grid g;
      for(auto&v:g.cell){string s;assert(grids>>s);if(s!="_")for(char t:s)v.push_back(t=='A'?10:t-'0');assert(v.size()<=H);}
      G.push_back(g);
   }
   int count[5]={},n=0; int modes[4]={};
   Vec prev[4]{};
   while(cin>>i){
      int rank[D];for(int j=0;j<D;j++){int t;assert(cin>>t);rank[t]=j;}
      int m=0;
      for(;m<4;m++){
         build(G.at(i-1),rank,m);
         bool ok=false;
         int limit=m==0||m==3?11:10;
         for(int k:{limit,1,2,3,limit-1,4,5,6,7,8,9}){
            affine(k);
            if(cert(prev[m])||solve(prev[m])){modes[m]=k;ok=true;break;}
         }
         if(m==0&&ok)break;
         if(m&&!ok)break;
      }
      if(!m||m==4){
         cout<<"["<<(m==0?4:5);
         for(int z=m==0?0:1;z<=(m==0?0:3);z++){
            cout<<",["<<modes[z]<<",";emit(prev[z].data());cout<<",";
            emit(prev[z].data()+12);cout<<"]";
         }
         cout<<"]\n";
      }else cout<<"null\n";
      count[m]++;if(++n%500==0){cerr<<n<<" checked ";for(int a:count)cerr<<a<<" ";cerr<<" CPU "<<clock()*1e-6<<endl;}
   }
   cerr<<n<<" checked ";for(int a:count)cerr<<a<<" ";cerr<<" CPU "<<clock()*1e-6<<endl;
}
