#include <cassert>
#include <random>
#include <algorithm>
#define main original_main
#include "chart.cpp"
#undef main
int mod(int x){return (x%3+3)%3;}
U bit(int i,int x){int c=mod(x);return c?1ull<<(i+32*(c==2)):0;}
int main(){
 std::mt19937 rng(31);
 for(int j=0;j<32;j++)for(int x=0;x<3;x++)for(int y=0;y<3;y++){
   assert(add(bit(j,x),bit(j,y))==bit(j,x+y));
   assert(neg(bit(j,x))==bit(j,-x));
 }
 for(int trial=0;trial<1024;trial++){
   int m=1+rng()%13,n=1+rng()%9,p=rng()%10;
   int J[13][18]={};U data[18]={};
   for(int i=0;i<m;i++)for(int j=0;j<n+p;j++){
     J[i][j]=rng()%3;
     data[j]|=bit(i,J[i][j]);
   }
   Basis b;
   for(int j=0;j<p;j++)b.put(data[j]);
   for(int j=0;j<n;j++)b.put(data[p+j]|bit(13+j,1));
   for(int test=0;test<5;test++){
     int a[13][19]={};U rhs=0;
     for(int i=0;i<m;i++){
       for(int j=0;j<p+n;j++)a[i][j]=J[i][j];
       a[i][p+n]=rng()%3;rhs|=bit(i,-a[i][p+n]);
     }
     int r=0,base=0;
     for(int j=0;j<p+n;j++){
        int i=r;while(i<m&&!a[i][j])i++;
        if(i==m)continue;
        std::swap(a[r],a[i]);
        int w=a[r][j];for(int c=j;c<=p+n;c++)a[r][c]=mod(w*a[r][c]);
        for(int t=0;t<m;t++)if(t!=r){
          int g=a[t][j];
          for(int c=j;c<=p+n;c++)a[t][c]=mod(a[t][c]-g*a[r][c]);
        }
        r++;if(j<p)base++;
     }
     assert(n-r+base==b.d);
     bool ok=true;for(int t=r;t<m;t++)if(a[t][p+n])ok=false;
     U sol=b.red(rhs);
     assert(bool(active(sol)&rm)==!ok);
     auto check=[&](U x,int factor){
       for(int i=base;i<r;i++){
         int w=0;
         for(int j=0;j<n;j++)w+=coeff(x,13+j)*a[i][p+j];
         assert(mod(w-factor*a[i][p+n])==0);
       }
     };
     if(ok)check(sol,1);
     for(int i=0;i<b.d;i++)check(b.deps[i],0);
   }
 }
 cout<<"32 coordinate tests, 5120 linear systems OK\n";
}
