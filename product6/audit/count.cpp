#include <algorithm>
#include <cstdint>
#include <iostream>
using namespace std;
using U=uint64_t;
int main(){
 U B=6000000000ULL, high=6*B/556,n=B/253000+140;
 U ans=0,a0=0,b0=0,c0=0,d0=0,e0=0,t0=0;
 for(U a=1;a*a*a*a*a<=high;a++)for(U b=a+1;a*b*b*b*b<=high;b++)
 for(U c=b+1;a*b*c*c*c<=high;c++)for(U d=c+1;a*b*c*d*d<=high;d++){
  U t=a+b+c+d; if(t>=n-1)continue;
  U e=min(n-t-1,high/(a*b*c*d));
  if(e<=d)continue;
  ans+=e-d;
  a0=max(a0,a);b0=max(b0,b);c0=max(c0,c);d0=max(d0,d);e0=max(e0,e);t0=max(t0,t+e);
 }
 cout<<high<<" "<<n<<" "<<a0<<" "<<b0<<" "<<c0<<" "<<d0<<" "<<e0<<" "<<t0<<" cnt="<<ans<<"\n";
}
