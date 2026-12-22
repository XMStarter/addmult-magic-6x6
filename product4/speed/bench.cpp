#include <bits/stdc++.h>
using namespace std;
using U=uint64_t;
int mode=0;
#include "bench.hpp"
int main(int argc,char**argv){
 mode=atoi(argv[1]);
 vector<Line> v;
 while(fread(&S,4,1,stdin)==1){
   U P;int n;fread(&P,8,1,stdin);fread(&n,4,1,stdin);
   uint16_t a[1536][6];assert(n<=1536);fread(a,12,n,stdin);
   v.resize(n);for(int i=0;i<n;i++)for(int j=0;j<6;j++)v[i].a[j]=a[i][j];
   check(P,v);
 }
 cerr<<"mode="<<mode<<" working="<<working<<" lines="<<totalLines<<" calls="<<calls<<" ac="<<ac<<" branch="<<branch<<" nodes="<<nodes<<" leaves="<<leaves<<" cpu="<<clock()*1e-6<<endl;
 for(int k=0;k<10;k++)cerr<<" "<<visits[k];cerr<<"\n";
}
