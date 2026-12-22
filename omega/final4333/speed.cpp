#include "common.h"
#include <gmpxx.h>
#include <climits>
using namespace std;
constexpr int M=132,T=3003,W=136;
int nc[11][66];
// Indices of the monomials of degree up to 3. Zero places stand for one.
void cubic(){
    int N=0,ix[11][11][11]{};
    for(int a=0;a<11;a++)for(int b=0;b<=a;b++)for(int c=0;c<=b;c++)ix[a][b][c]=N++;
    assert(N==286);
    for(int i=0;i<11;i++)for(int j=0;j<=i;j++)for(int k=0;k<11;k++){
        int a=max(i,k),c=min(j,k),b=i+j+k-a-c;
        nc[k][idx(i,j)]=ix[a][b][c];
    }
}
long long calls,steps,timeout1,timeout2,cntpass,nact;
#include "full.h"
struct Model{
 alignas(64) double Q[T][W];
 int E[T][M],n;
 int basis[W],current;
 void setup(Board&g,Query&o,bool lift){
   if(lift){full.fill(g,o,E);n=3003;}else{
   Search s;s.setup(g,o);
   Row lines[14]{};s.make(lines);
   n=286+11*s.nup;
   memset(E,0,n*sizeof E[0]);
   for(int a=0;a<R;a++){
     const auto&x=lines[seq[a]],&y=lines[0];
     for(int j=0;j<11;j++)for(int i=0;i<11;i++)E[nc[i][j?idx(j,0):0]][12*i+a]=x.linear[j]-y.linear[j];
     for(int j=0;j<10;j++)for(int k=0;k<=j;k++){
         int h=x.q[idx(j,k)]-y.q[idx(j,k)];
         for(int i=0;i<11;i++)E[nc[i][idx(j+1,k+1)]][12*i+a]=h;
     }
     for(int j=0;j<s.nup;j++)for(int i=0;i<11;i++)E[286+i*s.nup+j][12*i+a]=x.r[j]-y.r[j];
   }
   }
   int q=0;
   for(int i=0;i<n;i++){
     if(i&&!any_of(E[i],E[i]+M,[](int a){return a;}))continue;
     if(i!=q)copy(E[i],E[i]+M,E[q]);
     q++;
   }
   n=q;
 }
 int pivot(int width,int maxit,int opt){
     calls++;
     int J=width*12;
     int end=(J+7)&~7;
     auto Q=this->Q;
     for(int i=0;i<n;i++){
         int j=0;
         for(;j<J;j++)Q[i][j]=E[i][j];
         for(;j<end;j++)Q[i][j]=0;
     }
     for(int j=0;j<J;j++)basis[j]=-j-1;
     int count=0;double cost[W]{};
     // Q gives the coefficients in the new coordinates. The pivot column c
     // is replaced by a variable equal to the expression of the row "row".
     // After the first pivot the constant term is fixed at 1.
     int row=0;
     int first=-1;
     double eps=opt>1?1.e-13:1.e-11;
     for(int it=0;it<maxit;it++){
        steps++;
        int c=-1;
        double best=1.e100;
        bool free=false;
        for(int j=0;j<J;j++)if(j!=first){
          if(basis[j]<0){
            double t=abs(Q[row][j]);
            if(t>1.e-9&&(!free||t>best)){
                free=true;c=j;best=t;
            }
          }else if(!free&&Q[row][j]>1.e-8){double y=cost[j]/Q[row][j];if(y<best)best=y,c=j;}
        }
        if(c<0){timeout1++;return -1;}
        double f=1/Q[row][c];
        if(!it)first=c;
        count+=basis[c]<0;
        basis[c]=row;
        double* a=Q[row];
        for(int j=0;j<end;j++)a[j]*=-f;
        a[c]=f;
        if(free)cost[c]=1;
        else{
          double t=cost[c];cost[c]=0;
          for(int j=0;j<end;j++)cost[j]+=a[j]*t;
        }
        for(int i=0;i<n;i++)if(i!=row){
            double* b=Q[i];double t=b[c];
            if(abs(t)>1.e-14){
               b[c]=0;
               for(int j=0;j<end;j++)b[j]+=t*a[j];
            }
        }
        for(int j=0;j<end;j++)a[j]=0;
        a[c]=1;
        row=-1;
        double minval=-eps;
        if(it<maxit*3/4){
           for(int i=1;i<n;i++)if(Q[i][first]<-eps){
              double mag=(opt==1?1:.001);
              for(int j=0;j<J;j++)mag+=Q[i][j]*Q[i][j];
              double t=Q[i][first]/sqrt(mag);
              if(opt>1)t*=1.+0.0007*((i*871863u+117*it)%1024);
              if(row==-1||t<minval)minval=t,row=i;
           }
        }else{
           for(int i=1;i<n;i++){
              double t=Q[i][first];
              if(t<minval){minval=t;row=i;}
           }
        }
        if(row==-1){
            cntpass++;nact+=count;
            current=J;return count;
        }
     }
     timeout2++;
     return -2;
 }
};
Model m;
using Z=mpz_class;
using Vector=array<Z,M>;
bool cert(const Vector&v){
 Z temp1;
 int a[M],n=0;
 for(int k=0;k<M;k++)if(v[k]!=0)a[n++]=k;
 for(int i=0;i<m.n;i++){
   temp1=0;
   for(int k=0;k<n;k++){
      int j=a[k],z=m.E[i][j];
      if(z>0)mpz_addmul_ui(temp1.get_mpz_t(),v[j].get_mpz_t(),z);
      else if(z<0)mpz_submul_ui(temp1.get_mpz_t(),v[j].get_mpz_t(),-z);
   }
   if(temp1<(i==0))return false;
 }
 return true;
}
// The integer weight vector is recovered from the active equalities.
 // Any failure leaves the order for the next attempt.
struct Exact{
 Z A[M][M];
 int rows[M],cols[M],n;
 int rank[M],which[M];
 bool live[M];
 bool valid[M];
 bool solve(Vector&v){
   bool used[M]{};
   n=0;
   for(int j=0;j<m.current;j++)if(m.basis[j]<0){
      used[-1-m.basis[j]]=true;
   }else if(m.basis[j]>0) rows[n++]=m.basis[j];
   int c=0;
   for(int j=0;j<m.current;j++)if(!used[j])cols[c++]=j;
   assert(c==n+1);
   for(int j=0;j<=n;j++)live[j]=valid[j]=true;
   for(int i=0;i<n;i++)for(int j=0;j<=n;j++)A[i][j]=m.E[rows[i]][cols[j]];
   for(int k=0;k<n;k++){
      int r=-1,h=-1,num=INT_MAX;
      int count[M]{};
      for(int i=0;i<n;i++)if(valid[i]){
          int width=0;
          for(int j=0;j<=n;j++)if(live[j]&&A[i][j]!=0)width++,count[j]++;
          if(!width)return false;
          if(width<num)r=i,num=width;
      }
      if(r<0)return false;
      int vmin=INT_MAX;
      for(int j=0;j<=n;j++)if(live[j]&&A[r][j]!=0){
          int value=count[j]+(abs(A[r][j])==1?0:3);
          if(value<vmin)h=j,vmin=value;
      }
      valid[r]=live[h]=false;rank[k]=r;which[k]=h;
      for(int i=0;i<n;i++)if(valid[i]&&A[i][h]!=0){
         Z a=A[r][h],b=A[i][h];
         if(abs(a)!=1&&abs(b)!=1){Z d=gcd(a,b);a/=d;b/=d;}
         Z d;
         for(int j=0;j<=n;j++)if(live[j]&&(A[r][j]!=0||A[i][j]!=0)){
             Z&x=A[i][j];x=x*a-A[r][j]*b;
             if(d!=1&&x!=0)d=gcd(x,d);
         }
         A[i][h]=0;
         if(d>1)for(int j=0;j<=n;j++)if(live[j]&&A[i][j]!=0)A[i][j]/=d;
      }
   }
   for(auto&u:v)u=0;
   for(int j=0;j<=n;j++)if(live[j])v[cols[j]]=1;
   for(int k=n-1;k>=0;k--){
      int r=rank[k],h=which[k];
      Z a=A[r][h],x=0;
      for(int j=0;j<=n;j++)if(A[r][j]!=0)x-=A[r][j]*v[cols[j]];
      if(a!=1&&a!=-1){Z d=gcd(a,x);a/=d;x/=d;}
      if(a!=1&&a!=-1){
         for(int j=0;j<=n;j++)if(v[cols[j]]!=0)v[cols[j]]*=a;
         a=1;
      }
      v[cols[h]]=a==1?x:-x;
   }
   Z value=0;
   for(int j=0;j<=n;j++)value+=m.E[0][cols[j]]*v[cols[j]];
   if(value<0)for(auto&u:v)u=-u;
   return cert(v);
 }
};
Exact exact;
void emit(int line,const Vector&v){
 cout<<line<<" [";
 bool comma=false;
 for(int j=0;j<11;j++){
    bool nonzero=false;
    for(int k=0;k<12;k++)nonzero|=v[j*12+k]!=0;
    if(!nonzero)continue;
    if(comma)cout<<",";comma=true;
    cout<<"["<<j;
    for(int k=0;k<12;k++)cout<<","<<v[j*12+k];
    cout<<"]";
 }
 cout<<"]\n";
}
// Coefficients of the linear factors by the labels of the original primes,
 // before the variables u are substituted for a particular order.
struct Cached{
 Vector delta;
 Cached(const Vector&v,int*o){
    for(int j=0;j<12;j++){
       delta[j]=v[j];
       for(int a=0;a<10;a++){
           Z&z=delta[12*(1+o[a])+j];
           z=v[12*(a+1)+j];
           if(a)z-=v[12*a+j];
           delta[j]-=z*base[a];
       }
    }
 }
 bool use(Vector&v,int*o){
   for(int j=0;j<12;j++){
       v[j]=delta[j];
       for(int a=0;a<10;a++){
           auto&z=delta[12*(1+o[a])+j];
           v[j]+=z*base[a];
           v[12*(a+1)+j]=z;
           if(a)v[12*(a+1)+j]+=v[12*a+j];
       }
    }
    return cert(v);
 }
};
int main(int argc,char**argv){
 ios::sync_with_stdio(false);cin.tie(nullptr);init();cubic();
 assert(argc==2||argc==3);
 bool lift=argc==3;
 set<int>known;
 if(lift){
    full.init();
    ifstream in(argv[2]);assert(in);string data;int x;
    while(in>>x>>data) known.insert(x);
 }
 ifstream grids(argv[1]);assert(grids);
 int id,d,num=0,total=0;
 Board g{};
 int opt=1;
 int S=0,F=0,reuse=0;
 vector<Cached>history;
 auto stats=[&](){cerr<<"passed="<<S<<" out="<<F<<" steps="<<steps/max(1ll,calls)<<" support="<<nact/max(1ll,cntpass)<<" neg="<<timeout1<<" timeout="<<timeout2<<" reuse="<<reuse<<" cpu="<<clock()*1e-6<<endl;};
 while(cin>>id>>d){
    if(id!=num)history.clear();
    assert(id>=num&&d==10);
    while(num<id){readboard(grids,g);num++;}
    Query q{};
    int mask=0;
    for(int j=0;j<D;j++){
       int k;assert(cin>>k);assert(0<=k&&k<10);
       q.order[j]=k;q.rank[k]=j;mask|=1<<k;
    }
    assert(mask==1023);
    total++;
    if(known.contains(total))continue;
    m.setup(g,q,lift);
    Vector v{};
    bool good=false;
    for(int k=int(history.size())-1;k>=max(0,int(history.size())-3);k--)if(history[k].use(v,q.order)){good=true;reuse++;break;}
    if(!good){
       for(int w:{5,8,11,11}){
         if(good)break;
         if(lift&&w<11)continue;
         int h=m.pivot(w,w<11?120:(lift?(opt==1?440:760):(opt==1?360:480)),opt);
         if(h>0&&exact.solve(v)){history.emplace_back(v,q.order);good=true;}
         if(w==11)opt=2;
       }
       opt=1;
    }
    if(good){S++;emit(total,v);}else{F++;cerr<<"open "<<total<<" "<<id<<"\n";}
    if(total%500==0)stats();

 }
 stats();
}
