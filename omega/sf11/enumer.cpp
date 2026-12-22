#include <cstdint>
#include <cstdlib>
#include <algorithm>
#include <array>
#include <iostream>
#include <ctime>
#include <cassert>
#include <map>
#include <vector>
#include <string>
using namespace std;
using u=uint64_t;
struct mask{
 int c[6];u m;};
mask masks[3][32];
int n[3];
void init(){
 array<int,6> p={0,1,2,3,4,5};
 do{
   int a=0,b=0,c=0; u m=0;
   for(int i=0;i<6;i++)a+=p[i]==i,b+=p[i]+i==5,c+=(p[i]==i||p[i]+i==5)?min(i,5-i):0,m|=1ull<<(6*i+p[i]);
   if(a==1&&b==1){
     auto &r=masks[3-c][n[3-c]++];r.m=m;
     for(int i=0;i<6;i++)r.c[i]=6*i+p[i];
   }
 }while(next_permutation(p.begin(),p.end()));
}
struct Type{
 unsigned char e[12];
 unsigned occ;
 unsigned long long eq1,eq2;
};
struct Conf{
 Type q[3];
 unsigned idx;
};
vector<Conf> V[3][6];
int cell[3][12],cnt[3];
typedef unsigned U;
int act[3][32][32];
void conf(int i,int K){
 U N=(1u<<K)-1;
 for(;;){
   Conf w{};
   w.idx=N;
   for(int j=0;j<3;j++)if(i!=j){
      auto &d=w.q[j];
      for(int l=0;l<12;l++){
        int h=cell[j][l];
        U a=N;int b=0;
        while(a){int k=__builtin_ctz(a);a&=a-1;d.e[l]|=((masks[i][k].m>>h)&1)<<b;b++;}
        if(d.e[l])d.occ|=1u<<l;
      }
      int z=0;
      for(int l=0;l<12;l++)for(int k=0;k<l;k++,z++)if(d.e[l]==d.e[k]){
        if(z<64)d.eq1|=1ull<<z;
        else d.eq2|=1ull<<(z-64);
      }
   }
   V[i][K].push_back(w);
   U a=N&-N,b=N+a;if(!b)break;
   N=b|(((N^b)>>2)/a);
 }
}
bool leader(U N){
 for(int i=1;i<32;i++){
   U t=0,m=N;
   while(m){int b=__builtin_ctz(m);m&=m-1;t|=1u<<act[0][i][b];}
   if(t<N)return false;
 }
 return true;
}
struct Match{
 const Conf*b;unsigned x,y; bool miss;
};
bool test(const Type&a,const Type&b,unsigned &x,unsigned &y){
 if((a.eq1&b.eq1)||(a.eq2&b.eq2))return false;
 x=y=0;
 for(unsigned r=4095^b.occ;r;r&=r-1)x|=1u<<a.e[__builtin_ctz(r)];
 for(unsigned r=4095^a.occ;r;r&=r-1)y|=1u<<b.e[__builtin_ctz(r)];
 return true;
}
int main(int argc,char**argv){
 init();
 int empty=atoi(argv[1]);
 for(int i=0;i<36;i++){
    int r=min(i/6,5-i/6),s=min(i%6,5-i%6),g=(6-r-s)%3;cell[g][cnt[g]++]=i;
 }
 for(int i=0;i<32;i++)for(int l=0;l<32;l++){
    u m=0;
    for(int h:masks[0][l].c){
       int a=h/6,b=h%6;
       if((i>>min(a,5-a))&1)a=5-a;
       if((i>>min(b,5-b))&1)b=5-b;
       if(i&8)swap(a,b);if(i&16)b=5-b;
       m|=1ull<<(6*a+b);
    }
    int t=0;while(t<32&&masks[0][t].m!=m)t++;assert(t<32);act[0][i][l]=t;
 }
 for(int a=1;a<=3;a++)for(int b=a;b<=5;b++){
 int c=11-a-b;if(c<b||c>5)continue;
 if(V[0][a].empty())conf(0,a);
 if(V[1][b].empty())conf(1,b);
 if(V[2][c].empty())conf(2,c);
 long long n=0,nb=0,nc=0,nn=0,lim=0,hist[20]={};
 for(auto&A:V[0][a]){
  if(!leader(A.idx))continue;
  n++;
  vector<Match> vb,vc;
  auto make=[&](auto&list,int k,auto &out){
    auto&r=A.q[k];
    for(auto &B:list){
      auto&s=B.q[k];bool miss=(r.occ|s.occ)!=4095;
      if(miss&&!empty)continue;
      unsigned x,y;
      if(!test(r,s,x,y))continue;
      out.push_back({&B,x,y,miss});
    }
  };
  make(V[1][b],2,vb);if(vb.empty())continue;
  make(V[2][c],1,vc);
  nb+=vb.size();nc+=vc.size();
  for(auto &B:vb){
    auto &r=B.b->q[0];
    for(auto &C:vc){
      lim++;
      if(B.x&C.x)continue;
      auto &s=C.b->q[0];
      if(int((r.occ|s.occ)!=4095)+B.miss+C.miss!=empty)continue;
      unsigned x,y;
      if(!test(r,s,x,y)|| (x&B.y)||(y&C.y)) continue;
      nn++;
      constexpr U single=2u|4u|16u|256u|65536u;
      int excess=__builtin_popcount((B.x|C.x)&single)+__builtin_popcount((x|B.y)&single)+__builtin_popcount((y|C.y)&single)-6+2*empty;assert(excess>=0&&excess<8);
      hist[excess]++;
      cout<<A.idx<<" "<<B.b->idx<<" "<<C.b->idx<<"\n";
    }
  }
 }
 cerr<<a<<" "<<b<<" "<<c<<" anchor="<<n<<" bn="<<nb<<" cn="<<nc<<" pairs="<<lim<<" ok="<<nn;
 cerr<<" hist";for(int i=0;i<12;i++)cerr<<" "<<hist[i];
 cerr<<" CPU="<<clock()*1e-6<<endl;
 }
return 0;
}
