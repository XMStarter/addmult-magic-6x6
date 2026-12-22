#include <bits/stdc++.h>
using namespace std;
using U=uint64_t;
constexpr int scale=1<<20;
constexpr int mx=23900;
int logs[mx+1];
int lg(int n){
 int j=31-__builtin_clz(n);U v=U(n)<<(30-j);
 for(int i=0;i<20;i++){
  v=v*v>>30;
  j*=2;
  if(v>=1ULL<<31)j++,v>>=1;
 }
 return j;
}
constexpr int c[7]={0,15,11,9,9,11,15};
int limit(int mx1,const vector<int>&d,int lo,int hi,int p6){
 int up[36],low[36];
 int j=d.size();
 for(int r=1;r<=6;r++){
  if(r==1)j=mx1;else j=min(j,int(upper_bound(d.begin(),d.end(),(hi-c[r])/r)-d.begin()));
  if(j<42-6*r)return -1;
  for(int z=0;z<6;z++)up[41-6*r-z]=d[--j];
 }
 j=max(30,int(lower_bound(d.begin(),d.end(),(lo+20)/6)-d.begin()));
 if(int(d.size())<j+6)return -1;
 int budget=p6,total=0;
 for(int k=0;k<36;k++){
  low[k]=d[k<30?k:k-30+j];
  if(low[k]>up[k])return -1;
  budget-=logs[low[k]];total+=low[k];
 }
 if(budget<0)return -1;
 for(int k=35;k>=0;k--){
  int a=low[k],b=up[k];
  if(a==b)continue;
  int cost=logs[b]-logs[a];
  assert(cost>2);
  if(cost>budget){
   total+=int((int64_t(b-a)*budget)/(cost-2));
   break;
  }
  total+=b-a;
  budget-=cost;
 }
 return min(hi,total/6);
}
int main(int argc,char**argv){
 ios::sync_with_stdio(false);cin.tie(nullptr);
 for(int j=1;j<=mx;j++)logs[j]=lg(j);
 U cnt=0,np=0,ni=0,tt=0;
 int peak=0,s0=stoi(argv[1]);string line;
 while(getline(cin,line)){
  istringstream f(line);int p,hi,lo=s0;U P;f>>P>>hi;
  assert(hi<=mx);
  vector<int>d{1},pr;
  int p6=0;
  U m=P;
  while(f>>p){
   lo=max(lo,6*p+15);pr.push_back(p);
   int n=d.size();U a=1;
   while(m%p==0){
    a*=p;m/=p;
    p6+=6*(logs[p]+2);
    if(a<=hi-15)
     for(int i=0;i<n;i++)if(d[i]*a<=hi-15)d.push_back(int(d[i]*a));
   }
  }
  assert(m==1);
  sort(d.begin(),d.end());
  vector<pair<int,int>>out;
  vector<pair<int,int>> enter;
  for(int x:d){
   U q=P/x;
   int a=0,b=512;
   while(b-a>1){
    U t=(a+b)/2;
    if(t*t*t*t*t>=3125*q)b=t;else a=t;
   }
   for(int z=int(pr.size())-1;z>=0;--z)if(q%pr[z]==0){
    U g=pr[z]*2;
    if(5*g>=U(b)){
     int l=0,h=1024;
     while(h-l>1){
      U t=(l+h)/2;
      if(t*t*t*t>=((256*q+g-1)/g))h=t;else l=t;
     }
     b=max(b,int(g+h));
    }
    break;
   }
   if(x+b<=hi)enter.emplace_back(max(lo,x+b),x);
  }
  sort(enter.begin(),enter.end());
  d.clear();
  vector<int>hits(pr.size());
  for(int i=0;i<int(enter.size());i++){
   auto [bot,x]=enter[i];
   d.insert(lower_bound(d.begin(),d.end(),x),x);
   for(int j=0;j<int(pr.size());j++)if(x%pr[j]==0)hits[j]++;
   int end=i+1<int(enter.size())?enter[i+1].first-1:hi;
   if(bot>end||d.size()<36||*min_element(hits.begin(),hits.end())<6)continue;
   ++tt;
   int top=limit(d.size(),d,bot,end,p6);
   if(top>=bot){
    if(!out.empty()&&bot==out.back().second+1)out.back().second=top;
    else out.emplace_back(bot,top);
    cnt+=top-bot+1;peak=max(peak,top);
   }
  }
  if(out.empty())continue;
  ++np;ni+=out.size();cout<<P;
  for(auto [l,u]:out)cout<<' '<<l<<' '<<u;
  cout<<'\n';
 }
 cerr<<"products="<<np<<" intervals="<<ni<<" pairs="<<cnt<<" peak="<<peak<<" steps="<<tt<<" cpu="<<clock()*1e-6<<"\n";
}
