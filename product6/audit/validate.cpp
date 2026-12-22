#include <gmp.h>
#include <cstdint>
#include <algorithm>
#include <vector>
#include <cstdio>
#include <cassert>
#include <ctime>
#include <cmath>
using namespace std;
using U=uint64_t;
constexpr U B=6000000000;
constexpr U upper=B/253000+140;
mpz_t z,x;
bool ok(const vector<U>&d,int s){
 mpz_set_ui(z,1);
 for(int i=0;i<30;i+=5){
   int t=s;
   for(int j=i;j<i+5;j++){
     int y=min(d[j],U(j+1+s/6-30)); t-=y;
     mpz_mul_ui(z,z,y);
   }
   assert(t>0);mpz_mul_ui(z,z,t);
 }
 return mpz_cmp(z,x)<=0;
}
int main(int argc,char**argv){
 mpz_inits(z,x,nullptr);
 auto f=fopen(argv[1],"r"),g=fopen(argv[2],"r");
 assert(f&&g);char buf[4096],line[65536],*head=nullptr;
 U active=0,all=0,ranges=0,intervals=0,pairs=0,tau=0,maxp=0;
 int peak=0,hi0=0;
 vector<U>d;
 auto next=[&](){
   if(!fgets(line,sizeof(line),g)){active=0;return;}
   active=strtoull(line,&head,10);
   assert(head!=line);
 };
 next();
 while(fgets(buf,sizeof(buf),f)){
   char *st=nullptr;
   U n=strtoull(buf,&st,10),s=strtoul(st,&st,10),r=n;
   all++;
   assert(n>5000000000ULL&&n<=B&&s>=556&&s<=upper);
   hi0=max(hi0,int(s));
   int prev=0;
   d.clear();d.push_back(1);
   while(U p=strtoul(st,&st,10)){
    assert(p>U(prev)&&r%p==0&&6*p+15<=s);
    for(U v=2;v*v<=p;v++)assert(p%v!=0);
    prev=p;maxp=max(maxp,p);
    size_t k=d.size();
    U v=1;
    while(r%p==0){
      v*=p;r/=p;
      for(size_t j=0;j<k;j++)d.push_back(v*d[j]);
    }
   }
   assert(r==1&&d.size()>=36);
   tau=max(tau,d.size());
   partial_sort(d.begin(),d.begin()+30,d.end());
   mpz_ui_pow_ui(x,n,6);
   assert(ok(d,s)&&!ok(d,s+1));
   if(active==n){
    ranges++;
    int last=0;
    while(int lo=strtoul(head,&head,10)){
     int hi=strtoul(head,&head,10);
     assert(lo>=556&&lo>last&&lo>=6*prev+15&&hi>=lo&&hi<=int(s)&&hi<=int(upper)&&(!last||lo>last+1));
     last=hi;peak=max(peak,hi);
     intervals++;pairs+=hi-lo+1;
    }
    assert(last>0);
    next();
   }
 }
 assert(!active);
 printf("checked=%lu ranges=%lu intervals=%lu pairs=%lu maxS=%d peak=%d maxprime=%lu maxtau=%lu cpu=%.3f\n",all,ranges,intervals,pairs,hi0,peak,maxp,tau,double(clock())/CLOCKS_PER_SEC);
}
