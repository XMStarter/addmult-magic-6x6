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
#include <functional>
#include <immintrin.h>
#include <cstring>
#include <numeric>
using namespace std;
using B=__m256i;using D=__m128i;
int loc[14][6],tr[2048];
void init(){
 for(int i=1,j=1;i<2048;i*=2,j*=3)tr[i]=j;
 for(int i=1;i<2048;i++)tr[i]=tr[i&-i]+tr[i&(i-1)];
 for(int i=0;i<6;i++){
   for(int j=0;j<6;j++)loc[i][j]=loc[j+6][i]=6*i+j;
   loc[12][i]=7*i;loc[13][i]=5*i+5;
 }
}
alignas(32) B cmp[177147],fut[177147],fast;
D Z[11][2048],A[11][11];
B comparisons(D x){
 B z={};
 for(int i=0;i<14;i++){
   D y=_mm_set1_epi8(((char*)&x)[i]);
   ((uint16_t*)&z)[i]=0x3fff&~(1u<<i)&~_mm_movemask_epi8(_mm_cmpgt_epi8(x,y));
 }
 return z;
}
int order[11],cut[11],kord[11],u[14],hist[6][5],sz[6],nhi,nsol,src,examined;
#include "double.hpp"
void setup(array<string,36>&cells,int*Q){
 string alphabet="0123456789A";
 memset(A,0,sizeof A);memset(u,0,sizeof u);
 int ix[36];nhi=0;
 for(int j=0;j<36;j++)if(cells[j].size()>2){
    assert(nhi<6);
    ix[j]=nhi;sz[nhi]=cells[j].size();assert(sz[nhi]<=5);
    for(int k=0;k<sz[nhi];k++)hist[nhi][k]=alphabet.find(cells[j][k]);
    nhi++;
 }
 int seen[36]={};
 for(int j=0;j<36;j++)assert(Q[j]>=0&&Q[j]<36&&++seen[Q[j]]==1);
 for(int i=0;i<14;i++){
   string t;
   for(int l:loc[i]){
     int j=Q[l];auto&s=cells[j];if(s=="_")continue;
     t+=s;if(s.size()>2)u[i]|=1<<ix[j];
     for(int a=0;a<s.size();a++)for(int b=0;b<s.size();b++)if(a!=b){
        auto &m=A[alphabet.find(s[a])][alphabet.find(s[b])];
        ((unsigned char*)&m)[i]++;
     }
   }
   sort(t.begin(),t.end());assert(t=="0123456789A");
 }
 for(int i=0;i<11;i++){
   Z[i][0]=D{};
   for(int s=1;s<2048;s++)Z[i][s]=_mm_add_epi8(Z[i][s&(s-1)],A[i][countr_zero(unsigned(s))]);
 }
 for(unsigned t=2047;t>0;t--){
   B diagonals=_mm256_set1_epi8(-1);
   for(unsigned q=2047^t;q;q&=q-1){
      unsigned r=t|(q&-q);diagonals=diagonals&fut[2*tr[r]];
   }
   for(int s=t;s;s=(s-1)&t){
      D z=Z[countr_zero(unsigned(s))][t];
      for(unsigned h=s&(s-1);h;h&=h-1)z=_mm_add_epi8(z,Z[countr_zero(h)][t]);
      cmp[tr[s]+tr[t]]=comparisons(z);numer[tr[s]+tr[t]]=z;
      B f=cmp[tr[s]+tr[t]];
      for(unsigned q=2047^t;q;q&=q-1)f=f&fut[tr[s]+tr[t|(q&-q)]];
      if(t==s)f=f&diagonals;
      fut[tr[s]+tr[t]]=f;
   }
 }
 fast=B{};
 for(int i=0;i<14;i++)for(int j=0;j<14;j++)if(i!=j&&!(u[j]&~u[i]))((uint16_t*)&fast)[i]|=1<<j;
}
bool strong(B x){
 int hi[6][5];
 for(int i=0;i<nhi;i++){
   for(int k=0;k<sz[i];k++)hi[i][k]=kord[hist[i][k]];
   sort(hi[i],hi[i]+sz[i],greater<int>());
 }
 for(int i=0;i<14;i++){
   for(unsigned v=((uint16_t*)&x)[i];v;v&=v-1){
     int j=countr_zero(v);
     unsigned a=u[i]&~u[j],b=u[j]&~u[i];
     if(!a||popcount(a)<popcount(b))continue;
     while(b){
       int g=countr_zero(b);b&=b-1;
       unsigned v=a;
       for(;v;v&=v-1){
         int r=countr_zero(v);if(sz[r]<sz[g])continue;
         bool yes=true;
         for(int k=0;k<sz[g];k++)if(hi[r][k]<hi[g][k])yes=false;
         if(yes){a^=1u<<r;break;}
       }
       if(!v)break;
       if(!b)return true;
     }
   }
 }
 return false;
}
template<int k>void dfs(int prev,B x){
 for(unsigned l=2047^prev;l;l&=l-1){
    int i=countr_zero(l),t=prev|(1<<i);
    order[k]=i;cut[k]=t;kord[i]=10-k;
    B g=x;
    for(int a=0;a<=k;a++)g=g&cmp[tr[cut[a]]+tr[t]];
    if constexpr(k<10){
       B f=g&fast;
       for(int a=0;a<=k;a++)f=f&fut[tr[cut[a]]+tr[t]];
       if(_mm256_testz_si256(f,f))dfs<k+1>(t,g);
    }
    else{
       if(!_mm256_testz_si256(g,fast))continue;
       if(!_mm256_testz_si256(g,g)&&strong(g))continue;
       if(excludes()){matched++;continue;}
       cout<<examined<<" "<<src;for(int e:order)cout<<" "<<e;cout<<"\n";nsol++;
    }
 }
}
int main(int argc,char**argv){
 ios::sync_with_stdio(false);cin.tie(nullptr);init();

 int Q[36];iota(Q,Q+36,0);
 int all=0;
 while(cin>>src){
   ++examined;
   array<string,36> cells;
   for(auto&s:cells)assert(cin>>s);
   set<string> names(cells.begin(),cells.end());assert(names.size()==36);
   setup(cells,Q);nsol=0;
   dfs<0>(0,_mm256_set1_epi8(-1));
   all+=nsol;
   if(nsol||examined%100==0)cerr<<examined<<" "<<src<<" "<<nsol<<" "<<all<<" "<<clock()*1e-6<<endl;
 }
 cerr<<"matched="<<matched<<" total="<<all<<" CPU="<<clock()*1e-6<<endl;
}
