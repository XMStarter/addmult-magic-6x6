#include <bits/stdc++.h>
#include <immintrin.h>
using namespace std;
using B=__m256i;using D=__m128i;
int loc[14][6];
void init(){
 for(int i=0;i<6;i++){
   for(int j=0;j<6;j++)loc[i][j]=loc[j+6][i]=6*i+j;
   loc[12][i]=7*i;loc[13][i]=5*i+5;
 }
}
alignas(32) B cmp[256][256],fast;
D Z[8][256],A[8][8];
B comparisons(D x){
 B z={};
 for(int i=0;i<14;i++){
   D y=_mm_set1_epi8(((char*)&x)[i]);
   ((uint16_t*)&z)[i]=0x3fff&~(1u<<i)&~_mm_movemask_epi8(_mm_cmpgt_epi8(x,y));
 }
 return z;
}
int order[8],cut[8],kord[8],u[14],hist[5][4],sz[5],nhi,nsol,src,examined;
void setup(array<string,36>&cells,int*Q){
 string alphabet="abc12345";
 memset(A,0,sizeof A);memset(u,0,sizeof u);
 int ix[36];nhi=0;
 for(int j=0;j<36;j++)if(cells[j].size()>2){
    assert(nhi<4);
    ix[j]=nhi;sz[nhi]=cells[j].size();assert(sz[nhi]<=4);
    for(int k=0;k<sz[nhi];k++)hist[nhi][k]=alphabet.find(cells[j][k]);
    nhi++;
 }
 int seen[36]={};
 for(int j=0;j<36;j++)assert(Q[j]>=0&&Q[j]<36&&++seen[Q[j]]==1);
 for(int i=0;i<14;i++){
   string t;
   for(int l:loc[i]){
     int j=Q[l];auto&s=cells[j];if(s=="-")continue;
     t+=s;if(s.size()>2)u[i]|=1<<ix[j];
     for(int a=0;a<s.size();a++)for(int b=0;b<s.size();b++)if(a!=b){
        auto &m=A[alphabet.find(s[a])][alphabet.find(s[b])];
        ((unsigned char*)&m)[i]++;
     }
   }
   sort(t.begin(),t.end());assert(t=="12345aabbcc");
 }
 for(int i=0;i<8;i++){
   Z[i][0]=D{};
   for(int s=1;s<256;s++)Z[i][s]=_mm_add_epi8(Z[i][s&(s-1)],A[i][countr_zero(unsigned(s))]);
 }
 for(unsigned t=1;t<256;t++){
   for(int s=t;s;s=(s-1)&t){
      D z=Z[countr_zero(unsigned(s))][t];
      for(unsigned h=s&(s-1);h;h&=h-1)z=_mm_add_epi8(z,Z[countr_zero(h)][t]);
      cmp[s][t]=comparisons(z);
   }
 }
 fast=B{};
 for(int i=0;i<14;i++)for(int j=0;j<14;j++)if(i!=j&&!(u[j]&~u[i]))((uint16_t*)&fast)[i]|=1<<j;
}
bool strong(B x){
 int hi[4][4];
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
 for(unsigned l=255^prev;l;l&=l-1){
    int i=countr_zero(l),t=prev|(1<<i);
    order[k]=i;cut[k]=t;kord[i]=7-k;
    B g=x;
    for(int a=0;a<=k;a++)g=g&cmp[cut[a]][t];
    if constexpr(k<7)dfs<k+1>(t,g);
    else{
       if(!_mm256_testz_si256(g,fast))continue;
       if(!_mm256_testz_si256(g,g)&&strong(g))continue;
       cout<<examined<<" "<<src;for(int e:order)cout<<" "<<e;cout<<"\n";nsol++;
    }
 }
}
int main(int argc,char**argv){
 ios::sync_with_stdio(false);cin.tie(nullptr);init();
 ifstream f("boards2");
 vector<array<string,36>> data(32780);
 for(int i=1;i<=32779;i++)for(auto&s:data[i])assert(f>>s);
 int Q[36];int all=0;
 while(cin>>src){
   ++examined;for(int&v:Q)assert(cin>>v);
   if(examined<atoi(argv[1])||examined>atoi(argv[2]))continue;
   setup(data[src],Q);nsol=0;
   dfs<0>(0,_mm256_set1_epi8(-1));
   all+=nsol;
   if(nsol||examined%100==0)cerr<<examined<<" "<<src<<" "<<nsol<<" "<<all<<" "<<clock()*1e-6<<endl;
 }
 cerr<<"total="<<all<<" CPU="<<clock()*1e-6<<endl;
}
