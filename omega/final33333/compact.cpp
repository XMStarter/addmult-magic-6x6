#include "../final4333/common.h"
#include <gmpxx.h>
#include <climits>
#include <bitset>
#include "triple.h"
using namespace std;
constexpr int M=132,T=1001,W=136;
long long calls,steps,timeout1,timeout2,cntpass,nact;
struct Model{
 alignas(64) double Q[T][W];
 int E[T][M],n;
 int basis[W],current;
 void setup(Board&g,Query&o,int p=2,bool fix=false,int x=0,int y=0,int x2=0,int y2=0){full.fill(g,o,E,n,p,fix,x,y,x2,y2);}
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
        double* __restrict__ a=Q[row];
        for(int j=0;j<end;j++)a[j]*=-f;
        a[c]=f;
        if(free)cost[c]=1;
        else{
          double t=cost[c];cost[c]=0;
          for(int j=0;j<end;j++)cost[j]+=a[j]*t;
        }
        for(int i=0;i<n;i++)if(i!=row){
            double* __restrict__ b=Q[i];double t=b[c];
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
              #pragma omp simd reduction(+:mag)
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
   bitset<M> nz[M];
   for(int j=0;j<=n;j++)live[j]=valid[j]=true;
   for(int i=0;i<n;i++)for(int j=0;j<=n;j++){
      int val=m.E[rows[i]][cols[j]];A[i][j]=val;
      if(val)nz[i].set(j);
   }
   for(int k=0;k<n;k++){
      int r=-1,h=-1,num=INT_MAX;
      for(int i=0;i<n;i++)if(valid[i]){
          int width=nz[i].count();
          if(!width)return false;
          if(width<num)r=i,num=width;
      }
      if(r<0)return false;
      int vmin=INT_MAX;
      for(int j=nz[r]._Find_first();j<M;j=nz[r]._Find_next(j)){
          int value=abs(A[r][j])==1?0:3;
          for(int i=0;i<n;i++)value+=valid[i]&&nz[i][j];
          if(value<vmin)h=j,vmin=value;
      }
      valid[r]=live[h]=false;rank[k]=r;which[k]=h;
      for(int i=0;i<n;i++)if(valid[i]&&nz[i][h]){
         Z a=A[r][h],b=A[i][h];
         if(abs(a)!=1&&abs(b)!=1){Z d=gcd(a,b);a/=d;b/=d;}
         Z d;
         auto z=nz[i]|nz[r];
         z.reset(h);
         for(int j=z._Find_first();j<M;j=z._Find_next(j)){
             Z&x=A[i][j];x=x*a-A[r][j]*b;
             if(x==0)z.reset(j);
             else if(d!=1)d=gcd(x,d);
         }
         nz[i]=z;A[i][h]=0;
         if(d>1)for(int j=z._Find_first();j<M;j=z._Find_next(j))A[i][j]/=d;
      }
   }
   for(auto&u:v)u=0;
   for(int j=0;j<=n;j++)if(live[j])v[cols[j]]=1;
   for(int k=n-1;k>=0;k--){
      int r=rank[k],h=which[k];
      Z a=A[r][h],x=0;
      for(int j=nz[r]._Find_first();j<M;j=nz[r]._Find_next(j))x-=A[r][j]*v[cols[j]];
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
string encode(const Vector&v){
 string s="[";
 for(int j=0;j<11;j++){
    bool nonzero=false;
    for(int k=0;k<12;k++)nonzero|=v[j*12+k]!=0;
    if(!nonzero)continue;
    if(s.size()>1)s+=",";
    s+="["+to_string(j);
    for(int k=0;k<12;k++)s+=","+v[j*12+k].get_str();
    s+="]";
 }
 return s+"]";
}
string branch(Board&g,Query&q,int p,bool fix,int x=0,int y=0,int x2=0,int y2=0){
  if(p==2&&fix&&q.order[9]==9){
      int seen=0;
      for(auto&line:loc){
          int n=0;
          for(int pos:line){
            Cell&c=g.cells[pos];n+=find(c.a,c.a+c.len,9)!=c.a+c.len;
          }
          seen|=1<<(n%2);
      }
      if(seen==3)return "[\"parity\"]";
  }
  m.setup(g,q,p,fix,x,y,x2,y2);
  Vector v;
  for(int opt:{1,2})if(m.pivot(fix?10:11,opt==1?440:760,opt)>0&&exact.solve(v))return encode(v);
  return {};
}
string minimum(Board&g,Query&q,int pos){
    constexpr int primes[]={2,3,5,7,11};
    int p=primes[pos];
    if(pos){
       string s=branch(g,q,p,false);
       if(!s.empty())return s;
    }
    if(pos>=4)return {};
    string a=branch(g,q,p,true);if(a.empty())return {};
    string b=minimum(g,q,pos+1);if(b.empty())return {};
    return "[\"min\","+a+","+b+"]";
}
string split(Board&g,Query&q){
    for(int i=1;i<=10;i++)for(int j=i+1;j<=10;j++){
        string a=branch(g,q,2,false,i,j);if(a.empty())continue;
        string b=branch(g,q,2,false,j,i);if(b.empty())continue;
        return "[\"cut\","+to_string(i-1)+","+to_string(j-1)+","+a+","+b+"]";
    }
    return {};
}
string cut(int i,int j,const string&a,const string&b){
   return "[\"cut\","+to_string(i-1)+","+to_string(j-1)+","+a+","+b+"]";
}
struct Pending{
  int i,j;string a,b;
};
string separate(Board&g,Query&q,int p,bool fix,int&budget,int x=0,int y=0){
   vector<Pending> more;
   for(int i=1;i<=10-fix;i++)for(int j=i+1;j<=10-fix;j++){
       if(budget--<=0)return {};
       string a=branch(g,q,p,fix,x,y,i,j);
       if(x&&a.empty())continue;
       string b=branch(g,q,p,fix,x,y,j,i);
       if(!a.empty()&&!b.empty())return cut(i,j,a,b);
       if(!x&&(!a.empty()||!b.empty()))more.push_back({i,j,a,b});
   }
   for(auto &[i,j,a,b]:more){
       if(budget<=0)return {};
       if(a.empty())a=separate(g,q,p,fix,budget,i,j);
       else b=separate(g,q,p,fix,budget,j,i);
       if(!a.empty()&&!b.empty())return cut(i,j,a,b);
   }
   return {};
}
string compound(Board&g,Query&q,int pos){
    constexpr int primes[]={2,3,5,7,11,13,17,19,23,29,31};
    int p=primes[pos];
    int budget=pos?110:260;
    if(pos){
       string s=branch(g,q,p,false);
       if(!s.empty())return s;
       s=separate(g,q,p,false,budget);
       if(!s.empty())return s;
    }
    if(pos>=10)return {};
    string a=branch(g,q,p,true);
    if(a.empty()){
       int b=175;a=separate(g,q,p,true,b);
       if(a.empty())return {};
    }
    string b=compound(g,q,pos+1);
    if(b.empty())return {};
    return "[\"min\","+a+","+b+"]";
}
string deep(Board&g,Query&q){
    int budget=230;
    string s=separate(g,q,2,false,budget);
    return s.empty()?compound(g,q,0):s;
}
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
 ios::sync_with_stdio(false);cin.tie(nullptr);init();full.init();
 assert(argc>=2&&argc<=4);
 bool narrow=argc==3,refine=argc==4;
 vector<char> known(1);
 if(refine){
   ifstream f(argv[3]);assert(f);
   int r;string code;
   while(f>>r>>code){assert(r>0);if(r>=known.size())known.resize(r+1);known[r]=1;}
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
    if(refine){
        if(total<known.size()&&known[total])continue;
        bool advanced=string(argv[2])=="deep";
        string s=advanced?deep(g,q):minimum(g,q,0);
        if(!advanced&&s.empty())s=split(g,q);
        cerr<<"try "<<total<<" "<<id<<" "<<(!s.empty())<<" "<<clock()*1e-6<<endl;
        if(s.empty()){F++;cerr<<"open "<<total<<" "<<id<<endl;}
        else{S++;cout<<total<<" "<<s<<endl;}
        continue;
    }
    m.setup(g,q);
    Vector v{};
    bool good=false;
    for(int k=int(history.size())-1;k>=max(0,int(history.size())-3);k--)if(history[k].use(v,q.order)){good=true;reuse++;break;}
    if(!good){
       for(int w:{5,8,11,11}){
         if(good)break;
         if(!narrow&&w<11)continue;
         int h=m.pivot(w,w<11?120:(opt==1?440:760),opt);
         if(h>0&&exact.solve(v)){history.emplace_back(v,q.order);good=true;}
         if(w==11)opt=2;
       }
       opt=1;
    }
    if(good){S++;cout<<total<<" "<<encode(v)<<"\n";}else{F++;cerr<<"open "<<total<<" "<<id<<"\n";}
    if(total%500==0)stats();

 }
 stats();
}
