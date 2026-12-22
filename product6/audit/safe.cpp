#include <gmp.h>
#include <cassert>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <random>
using W=__uint128_t;
using namespace std;
#include "feasible.inc"
mpz_t z0,l,r,j;
long exact=0,yes=0,guard=0;
void test(int m,int s,W z){
   bool reference=false,big=false;
   mpz_import(z0,1,-1,sizeof(W),0,0,&z);
   if(m>=0&&m<=9&&s>=m*(m+1)/2&&z>0){
      if(m==0)reference=(s==0&&z==1);
      else if(m==1)reference=(W(s)==z);
      else if(mpz_even_p(z0)||(m-s)%2==0){
          mpz_ui_pow_ui(l,m,m);
          mpz_mul(l,z0,l);
          mpz_ui_pow_ui(r,s,m);
          big=mpz_sizeinbase(l,2)>128||mpz_sizeinbase(r,2)>128;
          reference=mpz_cmp(l,r)<=0;
          if(m==2&&reference){
             mpz_sub(j,r,l);
             reference=mpz_sgn(j)>0&&mpz_perfect_square_p(j);
          }
      }
   }
   bool got=feasible(m,s,z);
   assert(got||!reference);
   if(got!=reference){assert(big&&m>=3);++guard;}
   else ++exact;
   if(reference)++yes;
}
int main(){
   mpz_inits(z0,l,r,j,nullptr);
   mt19937_64 rnd(23900);
   for(int m=-1;m<=10;m++){
      for(int s:{-200000,-1,0,1,2,3,44,45,46,23900,18207*9,23900*9}){
         for(int k=0;k<128;k++)for(int x=-1;x<=1;x++){
            test(m,s,(W(1)<<k)+x);
         }
         test(m,s,~W(0));
      }
      for(int rep=0;rep<12000;rep++){
          int s=rnd()%(23900*9+1);
          W z=(W(rnd())<<64)|rnd();
          test(m,s,z>>(rnd()%128));
          if(m==2){
             int a=1+rnd()%23900,b=1+rnd()%23900;
             test(m,a+b,W(a)*b);
             test(m,a+b,W(a)*b+1);
             test(m,a+b,W(a)*b-1);
          }
      }
   }
   mpz_ui_pow_ui(z0,6000000000ULL,2);
   mpz_fdiv_q_ui(z0,z0,40320);mpz_mul(z0,z0,z0);mpz_mul_2exp(z0,z0,24);
   mpz_ui_pow_ui(l,6000000000ULL,3);mpz_mul_ui(l,l,387420489);
   assert(mpz_sizeinbase(l,2)<=128&&mpz_sizeinbase(z0,2)<=128);
   printf("block_bits=%zu overlap_bits=%zu exact=%ld reference_true=%ld conservative=%ld\n",
         mpz_sizeinbase(z0,2),mpz_sizeinbase(l,2),exact,yes,guard);
}
