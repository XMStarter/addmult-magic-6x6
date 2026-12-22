// Adapted from many3/accelerate.cpp and reuse.hpp. Search only.
#include <cstring>
#include <algorithm>
#include <array>
#include <bit>
#include <cassert>
#include <cstdint>
#include <ctime>
#include <fstream>
#include <iostream>
#include <numeric>
#include <string>
#include <vector>
#include <functional>
#include <sstream>
#include <cmath>
using namespace std;
constexpr int D=11;
constexpr int base[D]={21,19,17,15,13,11,9,7,5,3,2};
struct Cell{int len,a[4];};
struct Board{ Cell cells[36]; int high[36],h; };
struct Query{int id,rank[D],order[D];};
struct Row{int q[66];int linear[12];int r[128];};
int loc[14][6];
void init(){
 for(int i=0;i<6;i++){
   for(int j=0;j<6;j++)loc[i][j]=loc[j+6][i]=6*i+j;
   loc[12][i]=7*i;loc[13][i]=5*i+5;
 }
}
constexpr int idx(int i,int j){return i*(i+1)/2+j;}

using Table=array<array<int,D>,D>;
struct Search{
 const Board *g; const Query *o;
 Cell cells[36];int hx[7],nup,up[128];
 void setup(const Board&grid,const Query&query){
    g=&grid;o=&query;
    for(int p=0;p<36;p++){
       auto&c=cells[p];c.len=g->cells[p].len;
       for(int a=0;a<c.len;a++)c.a[a]=o->rank[g->cells[p].a[a]];
       sort(c.a,c.a+c.len);
       if(g->high[p]>=0)hx[g->high[p]]=p;
    }
 }
 void poset(){
   int above[7]{};
   for(int i=0;i<g->h;i++)for(int j=0;j<g->h;j++){
      auto&x=cells[hx[i]];auto&y=cells[hx[j]];
      if(y.len<x.len)continue;
      bool ok=true;for(int a=0;a<x.len;a++)if(y.a[a]>x.a[a])ok=false;
      if(ok)above[i]|=1<<j;
   }
   nup=0;
   for(int u=1;u<(1<<g->h);u++){
       int z=above[countr_zero(unsigned(u))];
       if((z|u)!=u)continue;
       for(int k=u&(u-1);k;k&=k-1)z|=above[countr_zero(unsigned(k))];
       if(z==u)up[nup++]=u;
   }
 }
 void make(Row *line){
   const int *ps=base;
   poset();

   for(int i=0;i<14;i++){
      auto &r=line[i];int mask=0;Table Q{};int v[D]{};
      for(int p:loc[i]){
         auto&c=cells[p];if(c.len>2)mask|=1<<g->high[p];
         int mult=1;for(int a=0;a<c.len;a++)mult*=ps[c.a[a]];
         r.linear[0]+=mult;
         for(int a=0;a<c.len;a++){
            int u=c.a[a];int t=mult/ps[u];
            v[u]+=t;
            for(int b=a+1;b<c.len;b++){
               int w=c.a[b];
               Q[u][w]+=t/ps[w];
            }
         }
      }
      int sum=0;
      for(int a=0;a<D;a++){sum+=v[a];r.linear[1+a]=sum;}
      for(int a=0;a<D;a++)for(int b=1;b<D;b++)Q[a][b]+=Q[a][b-1];
      for(int a=1;a<D;a++)for(int b=0;b<D;b++)Q[a][b]+=Q[a-1][b];
      for(int a=0;a<D;a++)for(int b=0;b<=a;b++){
         int h=Q[a][b]+(a==b?0:Q[b][a]);
         assert(h>=0&&h<30000);
         r.q[idx(a,b)]=h;
      }
      for(int a=0;a<nup;a++)r.r[a]=popcount(unsigned(mask&up[a]));
   }
 }
};
constexpr int R=12,K=142,N=160;
constexpr int seq[12]={1,2,3,4,5,6,7,8,9,10,12,13};
using Vec=array<long long,R>;
struct LP{
 int n,sg[R],basis[R],A[R][K];
 alignas(64) double T[R+1][N];
 void init(const Search &g, const Row* rows){

   for(int a=0;a<R;a++){
     const Row &x=rows[seq[a]],&y=rows[0];
     for(int k=0;k<12;k++)A[a][k]=x.linear[k]-y.linear[k];
     for(int k=0;k<66;k++)A[a][12+k]=x.q[k]-y.q[k];
     for(int k=0;k<g.nup;k++)A[a][78+k]=x.r[k]-y.r[k];
   }
   n=78+g.nup;
 }
 // The constant term is strictly positive, the other coefficients are nonnegative.
 bool cert(const Vec&x){
    for(int k=0;k<n;k++){
       __int128 t=0;for(int a=0;a<R;a++)t+=(__int128)x[a]*A[a][k];
       if(t<(k==0))return false;
    }
    return true;
 }
 bool pivot(){
   memset(T,0,sizeof T);
   int m=n+R;
   for(int a=0;a<R;a++){
      sg[a]=A[a][0]>0?-1:1;
      for(int k=0;k<n;k++)T[a][k]=sg[a]*A[a][k];
      T[a][m]=abs(A[a][0]);T[a][basis[a]=n+a]=1;
      for(int k=0;k<n;k++)T[R][k]-=T[a][k];
      T[R][m]-=T[a][m];
   }
   constexpr double eps=1.e-8;
   for(int h=0;h<160;h++){
      int e=-1;double best=-eps;
      for(int k=0;k<m;k++)if(T[R][k]<best){
          e=k;best=T[R][k];if(h>=60)break;
      }
      if(e<0)return T[R][m]<-eps;
      int k=-1;double t=1.e80;
      for(int i=0;i<R;i++)if(T[i][e]>eps){
          double z=T[i][m]/T[i][e];
          if(z<t-eps||(abs(z-t)<eps&&k>=0&&basis[i]<basis[k]))t=z,k=i;
      }
      if(k<0)return false;
      basis[k]=e;
      double f=1/T[k][e];
      for(int j=0;j<N;j++)T[k][j]*=f;
      T[k][e]=1;
      for(int i=0;i<=R;i++)if(i!=k&&abs(T[i][e])>1e-12){
          double d=T[i][e];
          for(int j=0;j<N;j++)T[i][j]-=d*T[k][j];
          T[i][e]=0;
      }
   }
   return false;
 }
 bool solve(Vec&v){
   if(!pivot())return false;
   long long m=1;
   double y[R];double mx=0;
   for(int i=0;i<R;i++){
       double x=y[i]=sg[i]*(T[R][n+i]-1);mx=max(mx,abs(x));
       if(!(abs(x)<1.e7))return false;
   }
   for(int i=0;i<R;i++){
       double x=y[i];int k=1;
       while(k<=1000&&abs(x*k-nearbyint(x*k))>1.e-6)k++;
       if(k>1000)return false;
       m=lcm(m,(long long)k); if(m>10000000)return false;
   }
   if(m*mx>1.e11)return false;
   for(int i=0;i<R;i++)v[i]=llround(m*y[i]);
   return cert(v);
 }
};
struct Reuse {
    int id=-1;
    Vec last{};
    long long value[36]{};
    bool usable=false;
    
    void update(const Board& g,const Query& q,const Vec& v,int dummy){
        id=q.id;last=v;usable=false;
        long long w[14]={};
        for(int i=0;i<12;i++){
            if(v[i]>1000000||v[i]<-1000000)return;
            w[seq[i]]=v[i];
            w[0]-=v[i];
        }
        for(int p=0;p<36;p++){
            int i=p/6,j=p%6;
            value[p]=w[i]+w[6+j]+(i==j?w[12]:0)+(i+j==5?w[13]:0);
            if(g.cells[p].len>3)return;
        }
        usable=true;
    }
    bool check(const Board& g,const Query& q,const Vec& v,int dummy){
        if(id!=q.id||last!=v)update(g,q,v,0);
        if(!usable)return false;
        using I=long long;
        I linear[11]{},Q[11][11]{},c=0;
        struct Triple{int a,b,c;I w;};
        Triple pos[7],neg[7];
        int np=0,nn=0;
        for(int p=0;p<36;p++){
            I w=value[p];if(!w)continue;
            auto& t=g.cells[p];
            if(t.len==0){c+=w;continue;}
            int i=q.rank[t.a[0]];
            if(t.len==1){c+=w*base[i];linear[i]+=w;continue;}
            int j=q.rank[t.a[1]];
            if(t.len==2){
                c+=w*base[i]*base[j];
                linear[i]+=w*base[j];linear[j]+=w*base[i];
                Q[i][j]+=w;Q[j][i]+=w;
                continue;
            }
            int k=q.rank[t.a[2]];
            c+=w*base[i]*base[j]*base[k];
            linear[i]+=w*base[j]*base[k];linear[j]+=w*base[i]*base[k];linear[k]+=w*base[i]*base[j];
            Q[i][j]+=w*base[k];Q[j][i]+=w*base[k];
            Q[i][k]+=w*base[j];Q[k][i]+=w*base[j];
            Q[j][k]+=w*base[i];Q[k][j]+=w*base[i];
            if(i>j)swap(i,j);if(j>k)swap(j,k);if(i>j)swap(i,j);
            if(w>0)pos[np++]={i,j,k,w};
            else neg[nn++]={i,j,k,-w};
        }
        if(c<=0)return false;
        I sum=0;
        for(auto z:linear)if((sum+=z)<0)return false;
        // Match every negative residual weight to dominating positive weights.
        for(int i=0;i<nn;i++){
            auto &a=neg[i];
            for(int j=0;j<np&&a.w;j++){
                auto &b=pos[j];
                if(b.a<=a.a&&b.b<=a.b&&b.c<=a.c){
                    I x=min(a.w,b.w);a.w-=x;b.w-=x;
                }
            }
            if(a.w)return false;
        }
        I prefix[11]={};
        for(int i=0;i<11;i++){
            I row=0;
            for(int j=0;j<11;j++){
                row+=Q[i][j];prefix[j]+=row;
                if(prefix[j]<0)return false;
            }
        }
        return true;
    }
};
void readboard(istream &f,Board &g){
    int d;assert(f>>d);assert(d==11);
    g.h=0;
    for(int p=0;p<36;p++){
        string t;assert(f>>t);
        if(t=="_")t.clear();
        Cell&c=g.cells[p];c.len=t.size();assert(c.len<=3);
        for(int i=0;i<c.len;i++){c.a[i]=(t[i]=='A'?10:t[i]-'0');assert(c.a[i]>=0&&c.a[i]<11);}
        g.high[p]=c.len>2?g.h++:-1;
    }
    assert(g.h==6);
    vector<string> names;
    for(auto&c:g.cells){
        string t;for(int i=0;i<c.len;i++)t+=(c.a[i]==10?'A':char('0'+c.a[i]));sort(t.begin(),t.end());names.push_back(t);
    }
    sort(names.begin(),names.end());assert(adjacent_find(names.begin(),names.end())==names.end());
    for(auto&l:loc){
        string t;
        for(int p:l){
            auto&c=g.cells[p];for(int i=0;i<c.len;i++)t+=(c.a[i]==10?'A':char('0'+c.a[i]));
        }
        sort(t.begin(),t.end());assert(t=="0123456789A");
    }
}
void emit(const Vec&v){
   cout.put(13);
   for(auto x:v){
       unsigned long long m=x<0?-2*x-1:2*x;
       while(m>127){cout.put(char((m&127)|128));m>>=7;}
       cout.put(char(m));
   }
}
int main(int argc,char**argv){
   assert(argc==2);ios::sync_with_stdio(false);cin.tie(nullptr);init();
   ifstream grids(argv[1]);assert(grids);
   Board g{};int ix,d,num=0;
   long long n=0,cached=0,ok=0;
   Vec prev[12]{};Reuse reuse;int h=0;
   while(cin>>ix){
      assert(ix>0&&ix>=num);
      while(num<ix){readboard(grids,g);num++;}
      Query q{};q.id=ix-1;int mask=0;
      for(int j=0;j<D;j++){
         int k;assert(cin>>k);assert(0<=k&&k<D);mask|=1<<k;q.order[j]=k;q.rank[k]=j;
      }
      assert(mask==2047);n++;
      if(h&&reuse.check(g,q,prev[0],0)){
          cached++;ok++;cout.put(1);continue;
      }
      Search s;s.setup(g,q);
      Row rows[14]{};
      s.make(rows);
      LP p;p.init(s,rows);
      int j=0;
      while(j<h&&!p.cert(prev[j]))j++;
      if(j<h){swap(prev[0],prev[j]);cout.put(j+1);cached++;ok++;continue;}
      Vec v{};
      if(!p.solve(v)){cout.put(0);continue;}
      ok++;emit(v);if(h<12)h++;
      for(int i=h-1;i>0;i--)prev[i]=prev[i-1];prev[0]=v;
   }
   cerr<<"front orders "<<n<<" direct "<<ok<<" cached "<<cached<<" left "<<n-ok<<" cpu "<<clock()*1e-6<<endl;
}
