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
using Z=long long;
constexpr int primes[]={31,29,23,19,17,13,11,7,5,3,2};
struct Grid{
   vector<int> g[36];
   array<int,3> h;
   vector<int> lines[14];
   void read(istream&f){
       int b=0;
       for(int i=0;i<36;i++){
           string s;
           assert(f>>s);
           if(s!="_")for(char c:s){
               int a=(c=='A'?10:c-'0');
               assert(0<=a&&a<11);
               g[i].push_back(a);
           }
           assert(g[i].size()<=3&&is_sorted(g[i].begin(),g[i].end()));
           if(g[i].size()==3){assert(b<3);h[b++]=i;}
           int r=i/6,c=i%6;
           lines[r].push_back(i);lines[6+c].push_back(i);
           if(r==c)lines[12].push_back(i);
           if(r+c==5)lines[13].push_back(i);
       }
       assert(b==3);
       sort(h.begin(),h.end(),[&](int i,int j){return g[i]<g[j];});
       for(auto&v:lines){
           int seen=0;
           for(int i:v)for(int j:g[i]){assert(!(seen>>j&1));seen|=1<<j;}
           assert(seen==2047);
       }
   }
   void check(const int*rank,const string&proof)const{
       assert(proof.starts_with("[0,[[")&&proof.ends_with("]]]"));
       auto p=proof.data()+5,q=proof.data()+proof.size()-3;
       bool first=true;
       auto next=[&](){
           if(!first){assert(p<q&&*p==',');p++;}
           first=false;Z x;
           auto t=from_chars(p,q,x);
           assert(t.ec==errc()&&t.ptr>p&&-10000000000LL<=x&&x<=10000000000LL);
           p=t.ptr;
           return x;
       };
       Z coeff[36]={},sum=0;
       for(auto&v:lines){
           Z c=next();
           sum+=c;
           for(int i:v)coeff[i]+=c;
       }
       assert(!sum);
       Z a[11][11]={},b[3]={};int w[3][3];
       for(int i=0;i<36;i++)for(int x:g[i])for(int y:g[i])if(x<y)
           a[rank[x]][rank[y]]+=coeff[i];
       for(int j=0;j<3;j++){
           b[j]=coeff[h[j]];
           int *u=w[j];
           for(int k=0;k<3;k++)u[k]=rank[g[h[j]][k]];
           sort(u,u+3);
           for(int k=0;k<3;k++)for(int l=k+1;l<3;l++){
               Z z=next();assert(z>=0);
               b[j]-=z;
               a[u[k]][u[l]]+=z*(primes[u[3-k-l]]-1);
           }
       }
       for(int j=0;j<3;j++)for(int k=0;k<3;k++)if(j!=k){
           bool dom=true;
           for(int t=0;t<3;t++)dom&=w[j][t]<=w[k][t];
           if(dom){
               Z z=next();assert(z>=0);
               b[j]-=z;b[k]+=z;
           }
       }
       assert(p==q);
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
int main(){
   ios::sync_with_stdio(false);cin.tie(nullptr);
   ifstream grids("input"),ord("all.orders");
   int n,k=0,r=0;
   vector<Grid> G;
   while(grids>>n){assert(n==11);G.emplace_back();G.back().read(grids);}
   string s;
   while(ord>>n){
       k++;
       int rank[11],o[11],seen=0;
       for(int i=0;i<11;i++){
           int x;assert(ord>>x&&0<=x&&x<11);
           o[i]=x;rank[x]=i;seen|=1<<x;
       }
       assert(seen==2047&&cin>>s);
       if(s=="null"){
           r++;
           cout<<n;for(int x:o)cout<<" "<<x;cout<<"\n";
       }else G.at(n-1).check(rank,s);
   }
   assert(!(cin>>s));
   cerr<<"Orders "<<k<<" simple "<<k-r<<" remaining "<<r<<" OK\n";
}
