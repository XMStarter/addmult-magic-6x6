#include <bits/stdc++.h>
using namespace std;
using U=uint64_t;
struct Strips{
  static constexpr U all=(1ULL<<36)-1;
  string X[36];int val[36];int dest;
  vector<U> lines;
  int peak,nn[36];
  bool load(){
     string alpha="abc12345";
     auto enc=[&](string s){int y=0;for(char c:s)if(c!='-')y+=1<<(4*alpha.find(c));return y;};
     dest=enc("aabbcc12345");
     peak=0;
     for(int i=0;i<36;i++){
        if(!(cin>>X[i]))return false;
        val[i]=enc(X[i]);nn[i]=0;peak=max(peak,int(X[i].size()));
     }
     return true;
  }
  template<int k>void gen(int l,int left,U used){
     for(int i=l;i<=36-k;i++){
       int z=left-val[i];if(z&0x88888888u)continue;
       U m=used|(1ULL<<i);
       if constexpr(k>1)gen<k-1>(i+1,z,m);
       else if(!z)lines.push_back(m);
     }
  }
  void build(){
     lines.clear();gen<6>(0,dest,0);
     for(U m:lines)for(;m;m&=m-1)nn[countr_zero(m)]++;
  }
};
