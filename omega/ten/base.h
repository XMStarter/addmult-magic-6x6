#include <algorithm>
#include <array>
#include <cassert>
#include <cstdint>
#include <bit>
#include <ctime>
#include <iostream>
#include <set>
#include <string>
#include <vector>
using namespace std;
using U=uint64_t;
using I6=array<int,6>;using I8=array<int,9>;
constexpr U FULL=(1ull<<36)-1;
vector<U> mono;
vector<array<int,96>> mirror[96];
void build(){
 I6 p={0,1,2,3,4,5};
 do{
  U m=0;int a=0,b=0;
  for(int i=0;i<6;i++)m|=1ull<<(6*i+p[i]),a+=p[i]==i,b+=p[i]==5-i;
  if(a==1&&b==1)mono.push_back(m);
 }while(next_permutation(p.begin(),p.end()));
 assert(mono.size()==96);
 do{
  if(p[0]+p[5]!=5||p[1]+p[4]!=5||p[2]+p[3]!=5)continue;
  for(int c=0;c<2;c++)for(int t=0;t<2;t++){
   array<int,96> mov;int k=-1;
   for(int i=0;i<96;i++){
     U z=0;
     for(U m=mono[i];m;m&=m-1){
       int j=countr_zero(m);int a=p[j/6],b=p[c?5-j%6:j%6];
       z|=1ull<<(t?6*b+a:6*a+b);
     }
     mov[i]=find(mono.begin(),mono.end(),z)-mono.begin();
     assert(mov[i]<96);if(mov[i]==0)k=i;
   }
   assert(k>=0);mirror[k].push_back(mov);
  }
 }while(next_permutation(p.begin(),p.end()));
 for(auto&v:mirror)assert(v.size()==2);
}
I8 T;
int tmin[96][96];
