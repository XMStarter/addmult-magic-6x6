#include "../ten2/base.h"
#include <immintrin.h>
#include <cstring>
#include <numeric>
using namespace std;
using B=__m256i;using D=__m128i;
int loc[14][6];
void init(){
 for(int i=0;i<6;i++){
   for(int j=0;j<6;j++)loc[i][j]=loc[j+6][i]=6*i+j;
   loc[12][i]=7*i;loc[13][i]=5*i+5;
 }
}
alignas(32) B cmp[59049],fut[59049],fast,excludeSelf;
int key[1024];
alignas(64) unsigned char orderMask[4][64];
D Z[10][1024],A[10][10];
inline B comparisons(D x){
 __m512i u=_mm512_broadcast_i32x4(x);
 auto bits=[&](int i)->uint64_t{
    return _mm512_cmple_epi8_mask(u,_mm512_shuffle_epi8(u,_mm512_load_si512(orderMask[i])));
 };
 return _mm256_set_epi64x(bits(3),bits(2),bits(1),bits(0))&excludeSelf;
}
int order[10],cut[10],kord[10],u[14],hist[6][5],sz[6],nhi,nsol,src,examined;
D numer[59049];
long long matched=0;
bool excludes(){
   alignas(64) unsigned char matrix[14][64]{};
   int t=0;
   for(int a=0;a<10;a++)for(int b=0;b<=a;b++){
      D d=numer[key[cut[b]]+key[cut[a]]];
      for(int i=0;i<14;i++)matrix[i][t]=((unsigned char*)&d)[i];
      t++;
   }
   for(int i=0;i<14;i++)for(int j=0;j<nhi;j++)matrix[i][t+j]=(u[i]>>j)&1;
   __m512i H[105];
   int n=0;
   for(int i=0;i<14;i++)for(int j=0;j<=i;j++){
      __m512i h=_mm512_add_epi8(_mm512_load_si512(matrix[i]),_mm512_load_si512(matrix[j]));
      for(int k=0;k<n;k++){
         auto less=_mm512_cmplt_epu8_mask(H[k],h);
         auto more=_mm512_cmpgt_epu8_mask(H[k],h);
         if((less==0)!=(more==0))return true;
      }
      H[n++]=h;
   }
   return false;
}

void setup(array<string,36>&cells,int*Q){
 string alphabet="0123456789";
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
   sort(t.begin(),t.end());assert(t=="01234567899");
 }
 for(int i=0;i<10;i++){
   Z[i][0]=D{};
   for(int s=1;s<1024;s++)Z[i][s]=_mm_add_epi8(Z[i][s&(s-1)],A[i][countr_zero(unsigned(s))]);
 }
 for(unsigned t=1023;t>0;t--){
   B diagonals=_mm256_set1_epi8(-1);
   int high[10],n=0;
   for(unsigned q=1023^t;q;q&=q-1){
      unsigned r=t|(q&-q);diagonals=diagonals&fut[2*key[r]];high[n++]=key[r];
   }
   D tmp[1024];tmp[0]=D{};
   for(unsigned s=t&-t;s;s=(s-t)&t){
      D z=tmp[s]=_mm_add_epi8(tmp[s&(s-1)],Z[countr_zero(s)][t]);
      int k=key[s],q=k+key[t];
      B f=cmp[q]=comparisons(z);numer[q]=z;
      for(int j=0;j<n;j++)f=f&fut[k+high[j]];
      if(t==s)f=f&diagonals;
      fut[q]=f;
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
 for(unsigned l=1023^prev;l;l&=l-1){
    int i=countr_zero(l),t=prev|(1<<i);
    order[k]=i;cut[k]=t;kord[i]=9-k;
    B g=x;
    for(int a=0;a<=k;a++)g=g&cmp[key[cut[a]]+key[t]];
    if constexpr(k<9){
       B f=g&fast;
       for(int a=0;a<=k;a++)f=f&fut[key[cut[a]]+key[t]];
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

 for(int i=0;i<16;i++){
   for(int j=0;j<16;j++)orderMask[i/4][16*(i%4)+j]=i;
   if(i<14)((uint16_t*)&excludeSelf)[i]=0x3fff&~(1u<<i);
 }
 for(int i=1,j=1;i<1024;i*=2,j*=3)key[i]=j;
 for(int i=1;i<1024;i++)key[i]=key[i&(i-1)]+key[i&-i];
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
