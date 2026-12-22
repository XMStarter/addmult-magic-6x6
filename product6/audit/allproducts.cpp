#include <gmp.h>
#include <algorithm>
#include <cassert>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <ctime>
#include <vector>
using namespace std;
using U=uint64_t;
constexpr U B=6000000000ULL,A=5000000000ULL;
constexpr int UPPER=B/253000+140,PMAX=(UPPER-15)/6;
vector<int> primes;
vector<U> target;
mpz_t z,bound,actual;
U calls=0,terminal=0,passed=0,checked=0;
struct D {
   U a[30]={1};
   int n=1;
   // Add the separate ascending list (old divisors)*p^e to all powers already added.
   void append(const D& d,U power){
      if(n==30&&a[29]<power)return;
      int end=min(30,n+d.n);
      U buf[30];
      for(int k=0,i=0,j=0;k<end;k++){
         if(i<n&&(j==d.n||a[i]<power*d.a[j]))buf[k]=a[i++];
         else buf[k]=power*d.a[j++];
      }
      copy(buf,buf+end,a);n=end;
   }
};
bool reject(const D& prefix,int p,bool complete){
   ++checked;
   int s=max(556,6*p+15);
   int top=s/6-29;
   int known=complete?30:int(lower_bound(prefix.a,prefix.a+prefix.n,U(p))-prefix.a);
   mpz_set_ui(z,1);
   for(int i=0;i<30;i+=5){
      U prod=1;int rem=s;
      for(int k=i;k<i+5;k++){
         U x=k<known?prefix.a[k]:U(p+k-known);
         x=min(x,U(top+k));
         prod*=x;rem-=int(x);
      }
      assert(rem>=s/6);
      mpz_mul_ui(z,z,prod);
      mpz_mul_ui(z,z,rem);
   }
   return mpz_cmp(z,bound)>0;
}
void dfs(U base,int tau,const D& d,int start){
   ++calls;
   U cap=B/base;
   for(int i=start;i<int(primes.size());i++){
      int p=primes[i];
      if(U(p)>cap)break;
      if(U(p)*p>cap){
         // Only the single extra factor p remains possible in this tail.
         if(tau<18)break;
         if(base*p<=A){
            U minimum=A/base+1;
            i=lower_bound(primes.begin()+i,primes.end(),minimum)-primes.begin();
            if(i==int(primes.size()))break;
            p=primes[i];if(U(p)>cap)break;
         }
      }
      // All not-yet-considered primes are >= p. Each divisor below p is already known.
      if(reject(d,p,false))break;
      D next=d;
      U power=1;
      for(int e=1;power<=cap/p;e++){
         power*=p;
         U value=base*power;
         int mult=tau*(e+1);
         bool test=value>A&&mult>=36;
         bool more=i+1<int(primes.size())&&value*primes[i+1]<=B;
         if(!test&&!more&&power>cap/p)break;
         next.append(d,power);
         if(more)dfs(value,mult,next,i+1);
         if(test){
            ++terminal;
            assert(next.n==30&&value<=B);
            if(reject(next,p,true))continue;
            mpz_ui_pow_ui(actual,value,6);
            if(mpz_cmp(z,actual)>0)continue;
            assert(binary_search(target.begin(),target.end(),value));
            ++passed;
         }
      }
   }
}
int main(int argc,char**argv){
   assert(argc==2);
   bool composite[PMAX+1]={};
   for(int p=2;p<=PMAX;p++)if(!composite[p]){
      primes.push_back(p);
      for(int j=p*p;j<=PMAX;j+=p)composite[j]=true;
   }
   mpz_inits(z,bound,actual,nullptr);mpz_ui_pow_ui(bound,B,6);
   FILE*f=fopen(argv[1],"r");assert(f);
   char line[8192];
   while(fgets(line,sizeof line,f))target.push_back(strtoull(line,nullptr,10));
   sort(target.begin(),target.end());
   assert(adjacent_find(target.begin(),target.end())==target.end());
   dfs(1,1,D(),0);
   printf("prefixes=%lu bound_checks=%lu terminal=%lu accepted=%lu file=%zu cpu=%.3f\n",
       calls,checked,terminal,passed,target.size(),double(clock())/CLOCKS_PER_SEC);
   assert(passed==target.size());
}
