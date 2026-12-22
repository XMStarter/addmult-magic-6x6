#include "gen.hpp"
struct Row{
  unsigned short a,b,c,d,e;
  bool dis(const Row&v)const{
     for(auto x:{a,b,c,d,e})if(x==v.a||x==v.b||x==v.c||x==v.d||x==v.e)return false;
     return true;
  }
};
constexpr int bits=14;
constexpr U low=(1<<bits)-1;
constexpr int offset=34;
constexpr U mask=(1ULL<<offset)-1;
// Keep only a,b,c,d,total. 6+7+9+12=34, and 16 for total.
inline U code(int a,int b,int c,int d,int t,int q){
  assert(0<a&&a<64&&b<128&&c<512&&d<4096&&t<65536);
  return a+(b<<6)+(c<<13)+(U(d)<<22)+(U(t)<<34)+((q&low)<<50);
}
inline Row line(U w){
    int a=w&63,b=(w>>6)&127,c=(w>>13)&511,d=(w>>22)&4095,t=(w>>34)&65535;
    return Row{(unsigned short)a,(unsigned short)b,(unsigned short)c,(unsigned short)d,(unsigned short)(t-a-b-c-d)};
}
