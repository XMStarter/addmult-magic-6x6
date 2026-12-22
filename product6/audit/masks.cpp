#include <algorithm>
#include <array>
#include <bit>
#include <cassert>
#include <climits>
#include <cmath>
#include <cstdint>
#include <iostream>
#include <vector>
#include <immintrin.h>
using namespace std;
using U=uint64_t;
struct Line {int a[6];};
long long calls=0,nodes=0,leaves=0;
int S=23900,M=1000;
namespace extended{
#include "../extra.hpp"
}
int main(){
 using namespace extended;
 Mask total=0;
 for(int i=0;i<512;i++){
  Mask v=Mask(1)<<i;
  assert(v&&pc(v)==1&&pos(v)==i&&(v>total));
  total|=v;
  assert(pc(total)==i+1);
 }
 for(int i=0;i<512;i++)assert(take(total)==i);
 assert(!total);
 vector<Line> v;
 for(int i=1;i<=469;i+=6)v.push_back({i,i+1,i+2,i+3,i+4,i+5});
 v.push_back({1,2,3,4,475,476});
 for(int i=0;i<6;i++){
  Line a,b;
  for(int j=0;j<6;j++){a.a[j]=23850+6*i+j;b.a[j]=23850+i+6*j;}
  v.push_back(a);v.push_back(b);
 }
 v.push_back({23850,23857,23864,23871,23878,23885});
 v.push_back({23855,23860,23865,23870,23875,23880});
 sort(v.begin(),v.end(),[](auto&a,auto&b){return a.a[5]<b.a[5];});
 solve(0,v);
 return 1;
}
