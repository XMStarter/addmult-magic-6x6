#include <cstdint>
#include <string>
#include <algorithm>
#include <cassert>
#include <iostream>
#include <vector>
#include <array>

#include <ctime>
using namespace std;
using U=uint64_t;
struct Big{
 U a[5]{};
 Big(U v=0){a[0]=v;}
 void operator*=(U w){__uint128_t v=0;for(int i=0;i<5;i++){v+=(__uint128_t)w*a[i];a[i]=U(v);v>>=64;} assert(v==0);}
 bool operator>(const Big&b)const{for(int j=4;j>=0;j--)if(a[j]!=b.a[j])return a[j]>b.a[j];return false;}
};

int s0,n,hi;
U B;
Big bound;
vector<int> primes;
int E[32], Q[32];
struct Divs{
 U a[30]{};int sz;
 Divs():sz(1){a[0]=1;}
 Divs(const Divs&d,int p,int e):sz(d.sz){
   U v[30];
   copy(d.a,d.a+sz,a);
   for(int k=1;k<=e;k++){
    int i=0,j=0,m=min(30,sz+d.sz);
    for(int r=0;r<m;r++){
      if(j==d.sz || (i<sz && a[i]*p<d.a[j])) v[r]=a[i++]*p;
      else v[r]=d.a[j++];
    }
    copy(v,v+m,a); sz=m;
   }
 }
 bool ok(int s,const Big& limit)const{
   int h=s/6-30;
   Big prod=1;
   for(int i=0;i<30;i+=5){
     U w=1;
     int t=s;
     for(int j=i;j<i+5;j++){
       int x=min(a[j],U(h+j+1));
       w*=x;t-=x;
     }
     prod*=w;
     if(prod>limit)return false;
     prod*=t;if(prod>limit)return false;
   }
   return true;
 }
};
U cnt=0,steps=0;
Big pow6(U x){Big y=1;for(int k=0;k<6;k++)y*=x;return y;}
void rec(int idx,int start,U b,const Divs& d){
 for(int i=start;i+n-idx<=int(primes.size());i++){
  U c=b,branch=0;Divs m=d,child;
  for(int j=idx;j<n;j++){
    int p=primes[i+j-idx];
    for(int u=0;u<E[j];u++){
      c*=p;if(c>B)return;
    }
    if(m.sz<30||m.a[29]>p)m=Divs(m,p,E[j]);
    if(j==idx){branch=c;child=m;}
  }
  int last=primes[i+n-idx-1],s=max(s0,6*last+15);
  steps++;
  if(!m.ok(s,bound))return;
  Q[idx]=primes[i];
  if(idx+1==n){
   auto p6=pow6(c);
   if(m.ok(s,p6)){
     int r=hi+1;
     while(r-s>1){int mid=(s+r)/2;if(m.ok(mid,p6))s=mid;else r=mid;}
     cout<<c<<' '<<s;
     for(int j=0;j<n;j++)cout<<' '<<Q[j];
     cout<<'\n';
     ++cnt;
   }
  }else rec(idx+1,i+1,branch,child);
 }
}
void exponents(int j,U x,int count){
 if(count>=36){n=j;rec(0,0,1,Divs());}
 int p=primes.at(j);
 for(E[j]=1;x*p<=B;E[j]++){x*=p;exponents(j+1,x,count*(1+E[j]));}
}
int main(int argc,char**argv){
 B=stoull(argv[1]);s0=stoi(argv[2]);hi=B/253000+140;
 assert(B<=6000000000ULL&&s0>=540&&hi>=s0);
 bound=pow6(B);
 for(int p=2;p<=(hi-15)/6;p++){
  bool ok=true;for(int q:primes){if(q*q>p)break;if(p%q==0){ok=false;break;}}
  if(ok)primes.push_back(p);
 }
 exponents(0,1,1);
 cerr<<"B="<<B<<" s0="<<s0<<" count="<<cnt<<" steps="<<steps<<" cpu="<<clock()*1e-6<<'\n';
}
