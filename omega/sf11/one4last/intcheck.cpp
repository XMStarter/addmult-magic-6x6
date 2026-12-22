#include <algorithm>
#include <array>
#include <cassert>
#include <charconv>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;
using Z=__int128;
constexpr int primes[]={31,29,23,19,17,13,11,7,5,3,2};
using Cert=array<long long,48>;
struct Grid{
   vector<int> g[36];
   vector<int> h;
   vector<int> lines[14];
   void read(istream&f){
       
       for(int i=0;i<36;i++){
           string s;
           assert(f>>s);
           if(s!="_")for(char c:s){
               int a=(c=='A'?10:c-'0');
               assert(0<=a&&a<11);
               g[i].push_back(a);
           }
           assert(g[i].size()<=4&&is_sorted(g[i].begin(),g[i].end()));
           if(g[i].size()>=3)h.push_back(i);
           int r=i/6,c=i%6;
           lines[r].push_back(i);lines[6+c].push_back(i);
           if(r==c)lines[12].push_back(i);
           if(r+c==5)lines[13].push_back(i);
       }
       assert(h.size()==6&&count_if(h.begin(),h.end(),[&](int i){return g[i].size()==4;})==1);
       sort(h.begin(),h.end(),[&](int i,int j){return g[i]<g[j];});
       for(auto&v:lines){
           int seen=0;
           for(int i:v)for(int j:g[i]){assert(!(seen>>j&1));seen|=1<<j;}
           assert(seen==2047);
       }
   }
   void check(const int*rank,const Cert&proof)const{
       Z coeff[36]={},weight[14]={};
       for(int i=1;i<=10;i++)weight[i]=proof[i-1];
       weight[12]=proof[10];weight[13]=proof[11];
       for(int i=1;i<=13;i++)weight[0]-=weight[i];
       for(int i=0;i<14;i++)for(int x:lines[i])coeff[x]+=weight[i];
       int posi=12;
       auto next=[&](){assert(posi<48);return Z(proof[posi++]);};
       Z a[11][11]={},b[6]={};int w[6][4]={};int H=h.size();
       for(int i=0;i<36;i++)for(int x:g[i])for(int y:g[i])if(x<y)
           a[rank[x]][rank[y]]+=coeff[i];
       int D[6];
       for(int j=0;j<H;j++){
           b[j]=coeff[h[j]];D[j]=g[h[j]].size();
           int*u=w[j];
           for(int k=0;k<D[j];k++)u[k]=rank[g[h[j]][k]];
           sort(u,u+D[j]);
           for(int k=0;k<D[j];k++)for(int l=k+1;l<D[j];l++){
               Z z=next();assert(z>=0);
               b[j]-=z;
               int c=1;
               for(int e=0;e<D[j];e++)if(e!=k&&e!=l)c*=primes[u[e]];
               a[u[k]][u[l]]+=z*(c-1);
               if(D[j]==4){
                   int m[2],n=0;
                   for(int e=0;e<4;e++)if(e!=k&&e!=l)m[n++]=u[e];
                   a[m[0]][m[1]]+=z*(primes[u[k]]+primes[u[l]]-2);
               }
           }
       }
       for(int j=0;j<H;j++)for(int k=0;k<H;k++)if(j!=k&&D[j]>=D[k]){
           auto*x=w[j];auto*y=w[k];
           bool dom=true;
           for(int t=0;t<3;t++)dom&=x[t]<=y[t];
           if(!dom)continue;
           if(D[k]==4){
               if(x[3]>y[3])continue;
               Z z=next();assert(z>=0);
               b[j]-=z;b[k]+=z;
               for(int e=0;e<4;e++){
                   int d=2*(y[e]-x[e])-(y[e]==10&&x[e]!=10);
                   int r[3],n=0;
                   for(int m=0;m<4;m++)if(m!=e)r[n++]=m<e?y[m]:x[m];
                   for(int u=0;u<3;u++)for(int v=u+1;v<3;v++)a[r[u]][r[v]]+=z*d;
                   a[r[0]][r[1]]+=z*d*(primes[r[2]]-1);
               }
               continue;
           }
           Z z=next();assert(z>=0);
           int c=D[j]==4?primes[x[3]]:1;
           b[j]-=z;b[k]+=z*c;
           for(int t=0;t<3;t++){
               int d=2*(y[t]-x[t])-(y[t]==10&&x[t]!=10);
               int terms[2],m=0;
               for(int e=0;e<3;e++)if(e!=t)terms[m++]=e<t?y[e]:x[e];
               a[terms[0]][terms[1]]+=z*c*d;
               a[x[(t+1)%3]][x[(t+2)%3]]+=z*(c-1);
           }
       }
       assert(posi<=48);
       bool pos=false;
       for(auto x:b){assert(x>=0);pos|=x>0;}
       for(int i=0;i<11;i++)for(int j=1;j<11;j++)a[i][j]+=a[i][j-1];
       for(int i=1;i<11;i++)for(int j=0;j<11;j++)a[i][j]+=a[i-1][j];
       for(int i=0;i<11;i++)for(int j=0;j<=i;j++){
           Z v=a[i][j]+a[j][i];assert(v>=0);pos|=v>0;
       }
       assert(pos);
   }
};
int main(int argc,char**argv){
   ios::sync_with_stdio(false);cin.tie(nullptr);
   ifstream grids(argv[1]),ord(argv[2]);
   int n,k=0,r=0;
   vector<Grid> G;
   while(grids>>n){assert(n==11);G.emplace_back();G.back().read(grids);}
   Cert last[12]{};int used=0;
   while(ord>>n){
       k++;
       int rank[11],o[11],seen=0;
       for(int i=0;i<11;i++){
           int x;assert(ord>>x&&0<=x&&x<11);
           o[i]=x;rank[x]=i;seen|=1<<x;
       }
       assert(seen==2047);
       int tag=cin.get();assert(tag>=0&&tag<=13);
       if(tag==0){
           r++;
           cout<<n;for(int x:o)cout<<" "<<x;cout<<"\n";
           continue;
       }
       if(tag==13){
           if(used<12)used++;
           for(int i=used-1;i>0;i--)last[i]=last[i-1];
           for(int i=0;i<48;i++){
               long long x=0;
               for(int j=0;;j+=7){
                   assert(j<42);
                   int c=cin.get();assert(c!=EOF);
                   x|=static_cast<long long>(c&127)<<j;
                   if(c<128)break;
               }
               x=(x&1)?-(x+1)/2:x/2;
               assert(x>=-1000000000000LL&&x<=1000000000000LL);
               if(i>=12)assert(x>=0);
               last[0][i]=x;
           }
       }else{
           assert(tag<=used);
           swap(last[0],last[tag-1]);
       }
       G.at(n-1).check(rank,last[0]);
   }
   assert(cin.get()==EOF);
   cerr<<"Orders "<<k<<" simple "<<k-r<<" remaining "<<r<<" OK\n";
return 0;
}
