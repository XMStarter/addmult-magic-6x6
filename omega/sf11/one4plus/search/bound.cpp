#define main simple_main
#include "fast.cpp"
#undef main
namespace Lift{
constexpr int K3=286+H*11,R3=12*11,Q3=((K3+R3+8)&~7);
int ix[D][K];
int n,m;
alignas(64) double t[R3+1][Q3];
alignas(64) int a[K3][R3],sgn[R3],bs[R3];
using V=array<long long,R3>;
void init(){
    int key[D][D][D]={};
    int u=0;
    for(int h=0;h<D;h++)for(int i=0;i<=h;i++)for(int j=0;j<=i;j++)key[j][i][h]=u++;
    assert(u==286);
    for(int l=0;l<D;l++){
        for(int i=0;i<D;i++)for(int j=0;j<=i;j++){
            int y[3]={i,j,l};sort(y,y+3);
            ix[l][i*(i+1)/2+j]=key[y[0]][y[1]][y[2]];
        }
        for(int i=0;i<H;i++)ix[l][66+i]=286+l*H+i;
    }
}
int B[K][12],bn[H];
// Subtract the bound for the higher remainder by the pair of the first ranks.
void prepare(const Grid&g,const int*rank){
    for(int i=0;i<K;i++)for(int j=0;j<12;j++)B[i][j]=A[i][j];
    for(int i=0;i<H;i++){
        auto v=g.cell[g.high[i]];
        for(int&x:v)x=rank[x];
        sort(v.begin(),v.end());
        bn[i]=v.size()==3?3:6;
        int c=lower[v[2]]*(v.size()==3?1:lower[v[3]])-1;
        for(int x=v[0];x<11;x++)for(int y=v[1];y<11;y++){
            int t=max(x,y)*(max(x,y)+1)/2+min(x,y);
            for(int j=0;j<12;j++)B[t][j]+=c*A[66+i][j];
        }
    }
}
void matrix(){
    memset(a,0,sizeof a);
    for(int i=0;i<K;i++)for(int l=0;l<D;l++)
        memcpy(a[ix[l][i]]+12*l,B[i],sizeof(int)*12);
}
bool cert(const V&x){
    bool pos=false;
    for(int i=0;i<K3;i++){
        auto&r=a[i];
        long long v=0;
        for(int j=0;j<R3;j++)v+=r[j]*x[j];
        if(v<0)return false;
        pos|=i<286&&v>0;
    }
    return pos;
}
void setup(){
    n=0;int b[R3]={};
    for(int i=0;i<K3;i++){
        bool nonzero=false;
        for(int j=0;j<R3;j++){
            int u=a[i][j];b[j]-=u;
            t[j][n]=u;
            nonzero|=u!=0;
        }
        n+=nonzero;
    }
    m=n+R3;
    memset(t[R3],0,sizeof t[R3]);
    for(int j=0;j<R3;j++){
        sgn[j]=b[j]<0?-1:1;
        memset(t[j]+n,0,(Q3-n)*sizeof(double));
        if(sgn[j]<0)for(int k=0;k<n;k++)t[j][k]=-t[j][k];
        t[j][m]=abs(b[j]);t[j][bs[j]=n+j]=1;
        for(int k=0;k<n;k++)t[R3][k]-=t[j][k];
        t[R3][m]-=abs(b[j]);
    }
}
// The squared edge lengths are recomputed in groups, every 16 pivots.
alignas(64) double den[Q3],sc[Q3];
int pivot(){
    setup();
    constexpr double eps=1.e-7;
    int width=(m+8)&~7;
    for(int h=0;h<800;h++){
        if(h%16==0){
            for(int j=0;j<width;j++)den[j]=1;
            for(int i=0;i<R3;i++)for(int j=0;j<width;j++)den[j]+=t[i][j]*t[i][j];
        }
        int e=-1;double best=-eps*eps;
        for(int j=0;j<width;j++)sc[j]=min(t[R3][j],0.)*abs(t[R3][j])/den[j];
        for(int j=0;j<m;j++)if(sc[j]<best){best=sc[j];e=j;}
        if(e<0)return t[R3][m]<-eps?1:0;
        int k=-1;double f=1e80;
        for(int i=0;i<R3;i++)if(t[i][e]>eps){
            double z=t[i][m]/t[i][e];
            if(z<f-eps||(abs(z-f)<eps&&k>=0&&bs[i]<bs[k]))f=z,k=i;
        }
        if(k<0)return -1;
        bs[k]=e;
        double v=1/t[k][e];
        for(int j=0;j<width;j++)t[k][j]*=v;
        t[k][e]=1;
        for(int i=0;i<=R3;i++)if(i!=k&&abs(t[i][e])>1.e-12){
            double d=t[i][e];
            for(int j=0;j<width;j++)t[i][j]-=d*t[k][j];
            t[i][e]=0;
        }
    }
    return -1;
}
bool solve(V&v){
    if(pivot()!=1)return false;
    double x[R3];double mx=0;
    for(int i=0;i<R3;i++){
       x[i]=sgn[i]*(t[R3][n+i]-1);mx=max(mx,abs(x[i]));if(!(abs(x[i])<1e6))return false;
    }
    for(double tol:{1e-8,1e-6,1e-10,1e-4}){
       long long q=1;bool fail=false;
       for(double y:x){
           double u=abs(y)*q;
           if(abs(u-nearbyint(u))<tol)continue;
           double z=u-floor(u);long long a=0,b=1;
           for(int k=0;k<50;k++){
               if(z<1.e-12||1/z>1.e9){fail=true;break;}
               long long w=static_cast<long long>(1/z);z=1/z-w;
               if(w>1000000000LL/q/b){fail=true;break;}
               long long c=w*b+a;
               if(c>1000000000LL/q){fail=true;break;}
               if(abs(u*c-nearbyint(u*c))<tol){
                   q*=c;break;
               }
               a=b;b=c;
           }
           if(fail||mx*q>1.e11){fail=true;break;}
       }
       if(fail)continue;
       for(int i=0;i<R3;i++)v[i]=llround(q*x[i]);
       if(cert(v))return true;
    }
    return false;
}
void emit(const V&v){
    cout<<"[0,[";
    for(int i=0;i<D;i++){
        Z x[14]{};
        for(int j=0;j<12;j++)x[seq[j]]=v[12*i+j],x[0]-=v[12*i+j];
        if(i)cout<<",";
        cout<<"["<<x[0];for(int j=1;j<14;j++)cout<<","<<x[j];
        int k=12;
        for(int r=0;r<H;r++){
            Z c=0;
            for(int j=0;j<12;j++)c+=A[66+r][j]*v[12*i+j];
            for(int p=0;p<bn[r];p++)cout<<","<<(p?0:c),k++;
        }
        for(;k<used;k++)cout<<",0";

        cout<<"]";
    }
    cout<<"]]\n";
}
struct C{
    V delta{};
    C(const V&v,int*r){
        for(int i=0;i<D;i++)for(int j=0;j<12;j++)
            delta[12*i+j]=v[12*r[i]+j]-(r[i]?v[12*r[i]+j-12]:0);
    }
    bool test(V&v,int*r){
        for(int i=0;i<D;i++)for(int j=0;j<12;j++)v[12*r[i]+j]=delta[12*i+j];
        for(int i=12;i<R3;i++)v[i]+=v[i-12];
        return cert(v);
    }
};
int run(char**argv){
   ios::sync_with_stdio(false);cin.tie(nullptr);
   init();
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
   int count=0,ok=0,cache=0,prev=-1;vector<C> history;
   while(cin>>i){
      int rank[D];for(int j=0;j<D;j++){int t;assert(cin>>t);rank[t]=j;}
      if(i!=prev){history.clear();prev=i;}
      build(G.at(i-1),rank);prepare(G.at(i-1),rank);matrix();V v{};
      bool solved=false;
      for(int j=int(history.size())-1;j>=0;j--)if(history[j].test(v,rank)){
          cache++;solved=true;
          if(j+1<history.size())swap(history[j],history.back());break;
      }
      if(!solved&&solve(v)){
          history.push_back(C(v,rank));if(history.size()>32)history.erase(history.begin());
          solved=true;
      }
      if(solved){ok++;emit(v);}
      else cout<<"null\n";
      if(++count%500==0)cerr<<count<<" checked "<<ok<<" solved "<<cache<<" cached CPU "<<clock()*1e-6<<endl;
   }
   cerr<<count<<" checked "<<ok<<" solved "<<cache<<" cached CPU "<<clock()*1e-6<<endl;
   return 0;
}
}
int main(int argc,char**argv){return Lift::run(argv);}
