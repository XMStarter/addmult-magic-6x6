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
       int z=0;
       for(int k=u;k;k&=k-1)z|=above[countr_zero(unsigned(k))];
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
void section(LP &s,const LP &src,int i,int j){
   s.n=src.n;
   auto f=[](int u,int v){return 12+idx(max(u,v),min(u,v));};
   for(int a=0;a<R;a++){
     int *w=s.A[a];auto u=src.A[a];copy(u,u+s.n,w);
     w[1+j]+=u[1+i];
     for(int t=0;t<D;t++)w[f(j,t)]+=u[f(i,t)];
     w[f(i,j)]+=u[f(i,i)];w[f(j,j)]+=u[f(i,i)];
   }
}
struct Engine{
    int budget=0;
    bool log=false;
    Vec prev{},cache[D][D]{};
    string encode(const Vec&v)const{
        if(!log)return "+";
        string s="[";
        for(int i=0;i<R;i++){
            if(i)s+=',';
            s+=to_string(v[i]);
        }
        s+=']';return s;
    }
    string cuts(LP &orig,int depth){
        for(int i=0;i<D;i++)for(int j=D-1;j>i;j--){
            if(--budget<0)return {};
            int z[2]={i,j};LP branch[2];string w[2];int solved=0;
            for(int k=0;k<2;k++){
                int a=z[k],b=z[1-k];
                LP &p=branch[k];section(p,orig,a,b);
                Vec&v=cache[a][b];
                if(p.cert(v)||p.solve(v)){
                    w[k]=encode(v);solved++;
                }else if(depth==1)break;
            }
            if(solved==1&&depth>1){
                int k=w[0].empty()?0:1;
                w[k]=cuts(branch[k],depth-1);
                solved+=!w[k].empty();
            }
            if(solved==2){
                if(!log)return "+";
                return "["+to_string(i)+","+to_string(j)+","+w[0]+","+w[1]+"]";
            }
        }
        return {};
    }
};
#include "reuse.hpp"
void readboard(istream &f,Board &g){
    int d;assert(f>>d);assert(d==11);
    g.h=0;
    for(int p=0;p<36;p++){
        string t;assert(f>>t);
        if(t=="_")t.clear();
        Cell&c=g.cells[p];c.len=t.size();assert(c.len<=4);
        for(int i=0;i<c.len;i++){c.a[i]=(t[i]=='A'?10:t[i]-'0');assert(c.a[i]>=0&&c.a[i]<11);}
        g.high[p]=c.len>2?g.h++:-1;
    }
    assert(g.h<=5);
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
int main(int argc,char**argv){
   assert(argc>=2);
   ios::sync_with_stdio(false);cin.tie(nullptr);init();
   ifstream grids(argv[1]);ofstream proof;
   Engine e;Reuse reuse;
   e.log=argc>2&&string(argv[2])!="-";
   if(e.log){proof.open(argv[2]);assert(proof);}
   int depth=argc>3?atoi(argv[3]):1;assert(depth>=0&&depth<=3);
   int limit=argc>4?atoi(argv[4]):200;
   Board g{};int ix,d,num=0;
   long long n=0,cached=0,constant=0,split=0,left=0;
   while(cin>>ix){
      assert(ix>0&&ix>=num);
      while(num<ix){readboard(grids,g);num++;}
      Query q{};q.id=ix-1;int mask=0;
      for(int j=0;j<D;j++){
         int k;assert(cin>>k);assert(0<=k&&k<D);mask|=1<<k;q.order[j]=k;q.rank[k]=j;
      }
      assert(mask==2047);n++;
      if(reuse.check(g,q,e.prev,e)){
          cached++;constant++;
          if(e.log)proof<<reuse.code<<"\n";
          continue;
      }
      Search s;s.setup(g,q);
      Row rows[14]{};
      s.make(rows);
      LP p;p.init(s,rows);
      string answer;
      if(p.cert(e.prev)){answer=e.encode(e.prev);cached++;constant++;}
      else if(p.solve(e.prev)){answer=e.encode(e.prev);constant++;}
      else if(depth){
         e.budget=limit;
         answer=e.cuts(p,1);
         if(answer.empty()&&depth>1)answer=e.cuts(p,depth);
         split+=!answer.empty();
      }
      if(answer.empty()){
         left++;cout<<ix;for(int u:q.order)cout<<" "<<u;cout<<"\n";answer="null";
      }
      if(e.log)proof<<answer<<"\n";
   }
   cerr<<"orders="<<n<<" direct="<<constant<<" cached="<<cached<<" split="<<split<<" left="<<left<<" cpu="<<clock()*1e-6<<endl;
}
