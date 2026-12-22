#include <gmpxx.h>
#include <map>
#define main simplemain
#include "fast.cpp"
#undef main
namespace Cut{
constexpr int nw=11*12,nq=286+(H+4)*11,extra=86,
 maxr=nw+extra,maxm=nq+maxr+extra,W=(maxm+8)&~7;
using Mon=vector<int>;
using Lower=array<int,286>;
struct Edge{
 Mon top,dn;
 int i,j,c,sum;
 Lower delta;
};
vector<Edge> edges;
int bare[nq][nw],ix[11][66],countH;
int base=0,trial,rounds,status,oktries[8];
int tri[11][11][11][286];
int ident[11][11][11];
void init(){
 int index11[D][D][D]={};
 int t=0;
 for(int h=0;h<D;h++)for(int i=0;i<=h;i++)for(int j=0;j<=i;j++)index11[j][i][h]=t++;
 assert(t==286);
 for(int i=0;i<D;i++)for(int j=0;j<D;j++)for(int l=0;l<D;l++){
   int u[3]={i,j,l};sort(u,u+3);ident[i][j][l]=index11[u[0]][u[1]][u[2]];
   if(j<=i)ix[l][i*(i+1)/2+j]=ident[i][j][l];
 }
 for(int i=0;i<D;i++)for(int j=i;j<D;j++)for(int l=j;l<D;l++){
   for(int a=i;a<D;a++)for(int b=j;b<D;b++)for(int c=l;c<D;c++)tri[i][j][l][ident[a][b][c]]++;
 }
}
void prepare(const Grid&g,const int*rank){
 build(g,rank);
 memset(bare,0,sizeof bare);
 for(int i=0;i<66;i++)for(int l=0;l<D;l++)
     for(int p=l;p<D;p++)for(int j=0;j<12;j++)bare[ix[p][i]][12*l+j]+=A[i][j];
 map<Mon,int> id;
 vector<Mon> names;
 for(int i=0;i<H;i++){
    auto u=g.cell[g.high[i]];
    int d=u.size();
    for(int mask=0;mask<(1<<d);mask++)if(__builtin_popcount(mask)>=3){
       for(int l=0;l<11;l++){
          Mon x{l};for(int p=0;p<d;p++)if(mask>>p&1)x.push_back(rank[u[p]]);
          sort(x.begin(),x.end());
          auto [it,ok]=id.emplace(x,id.size());
          if(ok)names.push_back(x);
          for(int j=0;j<12;j++)bare[286+it->second][12*l+j]+=A[66+i][j];
       }
    }
 }
 countH=id.size();
 vector<Edge> primary,others;
 for(int i=0;i<countH;i++){
   const auto&x=names[i];int d=x.size();
   vector<Edge> options;
   Mon old;
   for(int a=0;a<d;a++)for(int b=a+1;b<d;b++)for(int c=b+1;c<d;c++){
      Mon q{x[a],x[b],x[c]};if(q==old)continue;old=q;
      int v=1;
      for(int p=0;p<d;p++)if(p!=a&&p!=b&&p!=c)v*=lower[x[p]]-1;
      Edge e{x,q,i,-1,v,-1,{}};
      for(int t=0;t<286;t++){
        int z=v*tri[q[0]][q[1]][q[2]][t];
        e.delta[t]=z;e.sum+=z;
      }
      options.push_back(move(e));
   }
   int j=base==0?0:base==1?int(options.size())-1:0;
   if(base==2)for(int k=1;k<int(options.size());k++)if(options[k].sum>options[j].sum)j=k;
   swap(options[0],options[j]);
   primary.push_back(move(options[0]));
   for(int k=1;k<int(options.size());k++)others.push_back(move(options[k]));
 }
 for(int i=0;i<countH;i++)for(int j=0;j<countH;j++)if(i!=j){
   const auto&x=names[i];const auto&u=names[j];
   if(x.size()<u.size())continue;
   if(x.size()==u.size()){
      bool ok=true;int gap=0;
      for(int p=0;p<int(x.size());p++)ok&=x[p]<=u[p],gap+=u[p]-x[p];
      if(!ok||gap>8)continue;
      others.push_back(Edge{x,u,i,j,1,0,{}});
   }else{
      int q=0,val=1;
      for(int a:x){
        if(q<int(u.size())&&a==u[q])q++;
        else val*=lower[a]-1;
      }
      if(q==int(u.size()))others.push_back(Edge{x,u,i,j,val,val-1,{}});
   }
 }
 edges.clear();
 for(auto&e:primary){
   for(int t=0;t<286;t++)if(e.delta[t])for(int j=0;j<nw;j++)
      bare[t][j]+=e.delta[t]*bare[286+e.i][j];
   edges.push_back(move(e));
 }
 for(auto&e:others){
   e.sum=e.j<0?-1:e.c-1;
   for(int t=0;t<286;t++){
      e.delta[t]+= (e.j<0?0:e.c*edges[e.j].delta[t])-edges[e.i].delta[t];
      e.sum+=e.delta[t];
   }
   edges.push_back(move(e));
 }
}
int h,m,side[maxr],bs[maxr],ai[maxr],ct[maxr];
alignas(64) double t[maxr+1][W],den[W],sc[W];
constexpr int rhs=0;
int card[10000];
int factor(int i){
    if(trial<2)return 1;
    unsigned t=i+trial*192817u;
    t^=t>>12;t*=0xa931389fU;t^=t>>17;
    return 1+(t&7);
}
void setup(){
 h=nw;m=1+nq+nw;
 assert(edges.size()<10000);memset(card,0,sizeof card);
 memset(t[h],0,sizeof t[h]);
 for(int j=0;j<nw;j++){
   int u=0;
   for(int i=0;i<nq;i++)u-=factor(i)*bare[i][j];
   side[j]=u<0?-1:1;
   memset(t[j],0,sizeof t[j]);
   t[j][rhs]=abs(u);
   t[j][ai[j]=bs[j]=1+nq+j]=1;
   for(int i=0;i<nq;i++){
      double z=bare[i][j]*side[j];
      t[j][i+1]=z;t[h][i+1]-=z;
   }
   t[h][rhs]-=abs(u);
 }
}
int append(int group){
 double y[nq];for(int i=0;i<nq;i++)y[i]=factor(i);
 for(int i=0;i<h;i++)if(bs[i]<=nq)y[bs[i]-1]+=t[i][rhs];
 array<pair<double,int>,10000> list;
 int len=0;
 double sums[286];
 for(int i=0;i<286;i++)sums[i]=y[i];
 for(int k=countH;k<int(edges.size());k++){
    if(card[k])continue;
    auto&v=edges[k];
    double r=-y[286+v.i]+(v.j<0?0:v.c*y[286+v.j]);
    for(int i=0;i<286;i++)r+=v.delta[i]*sums[i];
    if(r>1.e-6)list[len++]={-r,k};
 }
 if(!len)return 0;
 int add=min({len,group,maxr-h});if(!add)return -1;
 partial_sort(list.begin(),list.begin()+add,list.begin()+len);
 for(int k=0;k<add;k++){
   int key=list[k].second;
   card[key]=1;ct[h]=key;
   side[h]=-1;
   int newm=m+2;
   for(int j=0;j<=h;j++)t[j][m]=t[j][m+1]=0;
   memcpy(t[h+1],t[h],sizeof t[h]);
   memset(t[h],0,sizeof t[h]);
   auto&v=edges[key];t[h][rhs]=-factor(286+v.i)+(v.j<0?0:v.c*factor(286+v.j));
   for(int q=0;q<286;q++)t[h][rhs]+=v.delta[q]*factor(q);
   for(int i=0;i<286;i++)t[h][1+i]=-v.delta[i];
   t[h][1+286+v.i]=1;
   if(v.j>=0)t[h][1+286+v.j]=-v.c;
   t[h][m]=-1.;t[h][ai[h]=bs[h]=m+1]=1.;
   for(int i=0;i<h;i++){
     double d=t[h][bs[i]];
     if(abs(d)<1.e-14)continue;
     for(int j=0;j<m;j++)t[h][j]-=d*t[i][j];
     t[h][bs[i]]=0;
   }
   t[h+1][m+1]=1.;
   for(int j=0;j<newm;j++)t[h+1][j]-=t[h][j];
   m=newm;h++;
 }
 return 1;
}
int hist[8];long long sumh,steps;
int pivot(int group){
 setup();constexpr double eps=1.e-7;
 bool recalc=true;
 for(int iter=0;iter<(trial<2?1100:1600);iter++){
   steps++;
   int width=(m+7)&~7;
   if(recalc||iter%(trial<2?16:8)==0){
      recalc=false;
      for(int j=0;j<width;j++)den[j]=1;
      for(int i=0;i<h;i++)for(int j=0;j<width;j++)den[j]+=t[i][j]*t[i][j];
   }
   int e=-1;double best=-eps*eps;
   for(int j=0;j<width;j++)sc[j]=min(t[h][j],0.)*abs(t[h][j])/den[j];
   for(int j=1;j<m;j++)if(sc[j]<best){best=sc[j];e=j;}
   if(e<0){
      if(t[h][rhs]<-eps)return 1;
      int z=append(group);
      if(z<=0)return z;
      recalc=true;continue;
   }
   int k=-1;double f=1e80;
   for(int i=0;i<h;i++)if(t[i][e]>eps){
      double z=t[i][rhs]/t[i][e];
      if(z<f-eps||(abs(z-f)<eps&&k>=0&&bs[i]<bs[k]))f=z,k=i;
   }
   if(k<0)return -2;
   bs[k]=e;
   double v=1/t[k][e];
   for(int j=0;j<width;j++)t[k][j]*=v;
   t[k][e]=1;
   for(int i=0;i<=h;i++)if(i!=k&&abs(t[i][e])>1.e-12){
      double d=t[i][e];
      for(int j=0;j<width;j++)t[i][j]-=d*t[k][j];
      t[i][e]=0;
   }
 }
 return -3;
}
using V=array<long long,maxr>;
long long resid[nq];
bool cert(const V&x){
 __int128 obj[nq]={};bool pos=false;
 for(int i=0;i<nq;i++)for(int j=0;j<nw;j++)obj[i]+=(__int128)bare[i][j]*x[j];
 for(int r=nw;r<h;r++){
    if(x[r]<0)return false;
    auto&v=edges[ct[r]];
    for(int j=0;j<286;j++)obj[j]+=(__int128)x[r]*v.delta[j];
    obj[286+v.i]-=x[r];if(v.j>=0)obj[286+v.j]+=x[r]*v.c;
 }
 for(int i=0;i<nq;i++){if(obj[i]<0||obj[i]>(1LL<<60))return false;pos|=i<286&&obj[i]>0;resid[i]=obj[i];}
 return pos;
}
bool solve(V&v,int group){
 int ans=status=pivot(group);hist[3+ans]++;sumh+=h-nw;
 if(ans!=1)return false;
 double x[maxr];double mx=0;
 for(int i=0;i<h;i++){
   x[i]=side[i]*(t[h][ai[i]]-1);mx=max(mx,abs(x[i]));if(!(abs(x[i])<1e6))return false;
 }
 for(double tol:{1e-8,1e-6,1e-10,1e-4}){
   long long q=1;bool fail=false;
   for(int i=0;i<h;i++){
      double u=abs(x[i])*q;
      if(abs(u-nearbyint(u))<tol)continue;
      double z=u-floor(u);long long a=0,b=1;
      for(int k=0;k<50;k++){
         if(z<1.e-12||1/z>1.e9){fail=true;break;}
         long long w=static_cast<long long>(1/z);z=1/z-w;
         if(w>1000000000000LL/q/b){fail=true;break;}
         long long c=w*b+a;
         if(c>1000000000000LL/q){fail=true;break;}
         if(abs(u*c-nearbyint(u*c))<tol){
             q*=c;break;
         }
         a=b;b=c;
      }
      if(fail||mx*q>1.e13){fail=true;break;}
   }
   if(fail)continue;
   for(int i=0;i<h;i++)v[i]=llround(q*x[i]);
   if(cert(v))return true;
 }
 return false;
}
void emit(const V&v){
 cout<<"[\"mixed\",[";
 for(int i=0;i<D;i++){
   Z x[14]{};
   for(int j=0;j<12;j++)x[seq[j]]=v[12*i+j],x[0]-=v[12*i+j];
   if(i)cout<<",";
   cout<<"["<<x[0];for(int j=1;j<14;j++)cout<<","<<x[j];
   cout<<"]";
 }
 cout<<"],[";
 int n=0;
 auto one=[&](int k,long long val){
    if(!val)return;
    const auto&u=edges[k];
    if(n++)cout<<",";
    cout<<"[[";
    for(int i=0;i<int(u.top.size());i++){if(i)cout<<",";cout<<u.top[i];}
    cout<<"],[";
    for(int i=0;i<int(u.dn.size());i++){if(i)cout<<",";cout<<u.dn[i];}
    cout<<"],"<<u.c<<","<<val<<"]";
 };
 for(int k=0;k<countH;k++)one(k,resid[286+k]);
 for(int j=nw;j<h;j++)one(ct[j],v[j]);
 cout<<"]]\n";
}
using Big=mpz_class;
Big M[maxr][maxr+1],xv[maxr],res[nq];
mpq_class sol[maxr];
int cols[maxr],ri[maxr],ci[maxr],pop[maxr];
int exactn,exactok;
bool rational(){
 exactn++;
 for(int i=0;i<h;i++){
     int r=bs[i]-1;
     for(int j=0;j<=h;j++)M[i][j]=0;
     if(r<nq){
        for(int j=0;j<nw;j++)M[i][j]=bare[r][j];
        for(int j=nw;j<h;j++){
           const auto&e=edges[ct[j]];
           M[i][j]=r<286?e.delta[r]:r==286+e.i?-1:r==286+e.j?e.c:0;
        }
     }else{
        r-=nq;
        int j=r<nw?r:nw+(r-nw)/2;
        M[i][j]=1;
        M[i][h]=(r<nw||(r-nw)%2)?-side[j]:0;
     }
     ci[i]=ri[i]=i;
     pop[i]=0;for(int j=0;j<h;j++)pop[i]+=M[i][j]!=0;
 }
 for(int z=0;z<h;z++){
    int p=z;
    for(int i=z+1;i<h;i++)if(pop[ri[i]]<pop[ri[p]])p=i;
    swap(ri[z],ri[p]);int i=ri[z];
    if(!pop[i])return false;
    int pivot=-1,non=0;
    for(int j=z;j<h;j++){
       if(!M[i][ci[j]])continue;
       if(pivot<0||mpz_cmpabs(M[i][ci[j]].get_mpz_t(),M[i][ci[pivot]].get_mpz_t())<0)pivot=j;
    }
    if(pivot<0)return false;
    swap(ci[pivot],ci[z]);int k=ci[z];
    for(int j=z+1;j<h;j++)if(M[i][ci[j]])cols[non++]=ci[j];
    if(M[i][h])cols[non++]=h;
    for(int j=z+1;j<h;j++){
       int a=ri[j];
       if(!M[a][k])continue;
       Big c=M[i][k],w=M[a][k];
       if(c!=1&&c!=-1){
         Big g=gcd(c,w);c/=g;w/=g;
       }
       if(c<0){c=-c;w=-w;}
       if(c!=1){
          for(int l=z+1;l<h;l++)M[a][ci[l]]*=c;
          M[a][h]*=c;
       }
       M[a][k]=0;pop[a]--;
       for(int l=0;l<non;l++){
          int b=cols[l];auto&u=M[a][b];
          if(b!=h&&u==0)pop[a]++;
          mpz_submul(u.get_mpz_t(),M[i][b].get_mpz_t(),w.get_mpz_t());
          if(b!=h&&u==0)pop[a]--;
       }
       if(c!=1&&z+18<h){
          Big g=abs(M[a][h]);
          for(int l=z+1;l<h&&g!=1;l++)g=gcd(g,M[a][ci[l]]);
          if(g>1){
            for(int l=z+1;l<h;l++)M[a][ci[l]]/=g;
            M[a][h]/=g;
          }
       }
    }
 }
 Big den=1;
 for(int z=h-1;z>=0;z--){
    int i=ri[z],k=ci[z];
    mpq_class u=M[i][h];
    for(int j=z+1;j<h;j++)if(M[i][ci[j]])u-=M[i][ci[j]]*sol[ci[j]];
    sol[k]=u/M[i][k];
    den=lcm(den,sol[k].get_den());
    if(mpz_sizeinbase(den.get_mpz_t(),2)>512)return false;
 }
 for(int j=0;j<h;j++){
    xv[j]=sol[j].get_num()*(den/sol[j].get_den());
    if(j>=nw&&xv[j]<0)return false;
 }
 for(int r=0;r<nq;r++){
    res[r]=0;
    for(int j=0;j<nw;j++)if(bare[r][j])res[r]+=xv[j]*bare[r][j];
 }
 for(int j=nw;j<h;j++){
    auto&e=edges[ct[j]];
    for(int r=0;r<286;r++)if(e.delta[r])res[r]+=xv[j]*e.delta[r];
    res[286+e.i]-=xv[j];if(e.j>=0)res[286+e.j]+=xv[j]*e.c;
 }
 bool strict=false;
 for(int r=0;r<nq;r++){
    if(res[r]<0)return false;
    strict|=r<286&&res[r]>0;
 }
 if(strict)exactok++;
 return strict;
}
void emit_big(){
 cout<<"[\"mixed\",[";
 for(int i=0;i<D;i++){
   Big x[14]{};
   for(int j=0;j<12;j++)x[seq[j]]=xv[12*i+j],x[0]-=xv[12*i+j];
   if(i)cout<<",";
   cout<<"["<<x[0];for(int j=1;j<14;j++)cout<<","<<x[j];
   cout<<"]";
 }
 cout<<"],[";
 int n=0;
 auto one=[&](int k,const Big&val){
    if(!val)return;
    const auto&u=edges[k];
    if(n++)cout<<",";
    cout<<"[[";
    for(int i=0;i<int(u.top.size());i++){if(i)cout<<",";cout<<u.top[i];}
    cout<<"],[";
    for(int i=0;i<int(u.dn.size());i++){if(i)cout<<",";cout<<u.dn[i];}
    cout<<"],"<<u.c<<","<<val<<"]";
 };
 for(int k=0;k<countH;k++)one(k,res[286+k]);
 for(int j=nw;j<h;j++)one(ct[j],xv[j]);
 cout<<"]]\n";
}
int run(char**argv){
   ios::sync_with_stdio(false);cin.tie(nullptr);
   init();rounds=atoi(argv[2]);assert(rounds>=1&&rounds<=7);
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
   int count=0,ok=0;
   while(cin>>i){
      int rank[D];for(int j=0;j<D;j++){int t;assert(cin>>t);rank[t]=j;}
      prepare(G.at(i-1),rank);V v{};
      for(trial=0;trial<rounds;trial++){
         if(trial>0){
            if(trial%2){
                for(auto&row:bare)for(int j=0;j<nw-12;j++)row[j]-=row[j+12];
            }else{
                for(auto&row:bare)for(int j=nw-13;j>=0;j--)row[j]+=row[j+12];
            }
         }
         if(solve(v,trial<2?3:6)){
            if(trial%2)for(int j=nw-1;j>=12;j--)v[j]-=v[j-12];
            oktries[trial]++;ok++;emit(v);break;
         }
         if(status==1&&rational()){
            if(trial%2)for(int j=nw-1;j>=12;j--)xv[j]-=xv[j-12];
            oktries[trial]++;ok++;emit_big();break;
         }
         if(status==0)break;
      }
      if(trial>=rounds||status==0)cout<<"null\n";
      count++;
   }
   cerr<<count<<" checked "<<ok<<" solved CPU "<<clock()*1e-6<<" hist";
   for(int k=0;k<5;k++)cerr<<" "<<hist[k];
   cerr<<" avg extra "<<(double)sumh/count<<" avg it "<<double(steps)/count<<endl;
   cerr<<"exact "<<exactok<<"/"<<exactn<<" tries";for(int i=0;i<rounds;i++)cerr<<" "<<oktries[i];cerr<<endl;
   return 0;
}
}
int main(int argc,char**argv){return Cut::run(argv);}
