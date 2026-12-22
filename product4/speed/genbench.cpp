#include <bits/stdc++.h>
using namespace std;
using U=uint64_t;
struct Row{
 uint16_t a[6];
 bool dis(const Row&v) const{
   for(int i=0;i<5;i++)for(int j=0;j<5;j++)if(v.a[i]==a[j])return false;
   return true;
 }
};
struct Group{
 vector<Row> a;
 int x;bool both;
};
constexpr int N=15951;
vector<Group> accepted[N];
vector<Row> rows[N];
int valid[N],lp[N];
int main(int argc,char**argv){
 for(int i=2;i<N;i++)if(!lp[i])
  for(int j=i;j<N;j+=i)lp[j]=i;
 string line;U tested=0,total=0;
 int idx=0;
 while(getline(cin,line)){
  idx++;
  if(idx<atoi(argv[1]) || idx>atoi(argv[2]))continue;
  istringstream f(line);int h=0,l,lo=N;
  U P;f>>P;
  while(f>>l>>h){
   lo=min(lo,l);
   for(int s=l;s<=h;s++)valid[s]=idx;
  }
  int pmax=0;vector<int>d;
  for(int j=1;j<h;j++)if(P%j==0){pmax=max(pmax,lp[j]);d.push_back(j);}
  for(int x:d)if(6*x>=lo+15&&x+15<=h){
   int q=P/x;
   int tmax=min(h-x,5*x-15),tmin=max(15,lo-x);
   vector<int>dv,used;
   for(int z:d)if(q%z==0&&z<=tmax)dv.push_back(z);
   for(int a:dv){
    if(1LL*a*a*a*a*a>q)break;
    int u=q/a;
    for(int b:dv){
     if(b<=a)continue;
     if(1LL*b*b*b*b>u)break;
     if(u%b)continue;
     int v=u/b;
     for(int c:dv){
      if(c<=b)continue;
      if(1LL*c*c*c>v)break;
      if(v%c)continue;
      int w=v/c;
      for(int z:dv){
       if(z<=c)continue;
       if(z*z>=w)break;
       if(w%z)continue;
       int e=w/z,t=a+b+c+z+e;
       if(t>tmax||t<tmin||valid[x+t]!=idx)continue;
       if(rows[t].empty())used.push_back(t);
       rows[t].push_back(Row{(uint16_t)a,(uint16_t)b,(uint16_t)c,(uint16_t)z,(uint16_t)e,(uint16_t)x});
      }
     }
    }
   }
   for(int t:used){
    auto &ar=rows[t];
    bool good=false,both=false;
    for(auto&a:ar)if(a.a[4]<x){
     for(auto&b:ar)if(a.dis(b)){
      good=true;
      if(b.a[4]<x){both=true;break;}
     }
     if(both)break;
    }
    if(good&&(both||x+10<t)){
     accepted[x+t].push_back(Group{ar,x,both});
    }
    ar.clear();
   }
  }
  for(int s=lo;s<=h;s++){
   auto&a=accepted[s];
   if(a.empty())continue;
   int xmax=0,both=0,peak=0;
   for(auto&g:a){
    if(g.both)both++,xmax=max(xmax,g.x);
    peak+=g.a.size();
   }
   if(a.size()>=6&&a.size()+both>=12&&peak>=14&&xmax>=max(240,pmax*6)){
    vector<Row> lines;
    for(auto&g:a)if(g.x<=xmax)for(auto&r:g.a)if(r.a[4]<g.x)lines.push_back(r);
    int n=lines.size();
    fwrite(&s,4,1,stdout);fwrite(&P,8,1,stdout);fwrite(&n,4,1,stdout);fwrite(lines.data(),sizeof(Row),n,stdout);
    tested++;total+=n;
   }
   a.clear();
  }
  if(idx%25==0)cerr<<"idx="<<idx<<" tested="<<tested<<" lines="<<total<<" cpu="<<clock()*1e-6<<endl;
 }
 cerr<<"tested="<<tested<<" lines="<<total<<" cpu="<<clock()*1e-6<<endl;
}
