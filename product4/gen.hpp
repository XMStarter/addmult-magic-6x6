#include <bits/stdc++.h>
using namespace std;
using U=uint64_t;
struct Param{
 U B;int s0,n;U high;
 Param(U b,int s):B(b),s0(s),n(int(b/253000)+140),high(6*b/s){
    __uint128_t f=1,z=1;for(int i=1;i<=30;i++)f*=i;for(int i=1;i<=6;i++)z*=253000;
    assert(z<f);
    assert(n<100000);
 }
 template<class C>void gen(C add){
    for(U a=1;a*a*a*a*a<=high;a++)for(U b=a+1;a*b*b*b*b<=high;b++)
    for(U c=b+1;a*b*c*c*c<=high;c++)for(U d=c+1;a*b*c*d*d<=high;d++){
       U base=a*b*c*d;
       int t=a+b+c+d;
       if(t>=n-1)continue;
       int emax=min<U>(n-t-1,high/base);
       // e largest of 5 on the complementary row or column. Its sum with the crossing cell is <= n.
       for(int e=d+1;e<=emax;e++){
          U q=e*base;int sum=t+e;
          if(q*U(max({1,s0-sum,(sum+4)/5}))<=B)add(a,b,c,d,e,sum,q);
       }
    }
 }
};
