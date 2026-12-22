#include <immintrin.h>
struct Mask{
  __m256i m;
  Mask(U x=0):m(_mm256_set_epi64x(0,0,0,x)){}
  Mask(__m256i z):m(z){}
  explicit operator bool() const{return _mm256_test_epi64_mask(m,m);}
  Mask operator<<(int i)const{__m256i t{};t[i>>6]=1ull<<(i&63);return t;}
  Mask operator&(Mask a)const{return m&a.m;}
  Mask operator|(Mask a)const{return m|a.m;}
  Mask operator~()const{return ~m;}
  Mask&operator|=(Mask a){m|=a.m;return *this;}
  bool operator>(Mask a)const{for(int j=3;j>=0;j--)if(m[j]!=a.m[j])return U(m[j])>U(a.m[j]);return false;}
};
inline int pc(Mask x){auto z=_mm256_popcnt_epi64(x.m);return z[0]+z[1]+z[2]+z[3];}
inline bool single(Mask u){return pc(u)==1;}
inline int pos(Mask x){int l=countr_zero(unsigned(_mm256_test_epi64_mask(x.m,x.m)));return l*64+countr_zero(U(x.m[l]));}
int val[256],id[701];
bool pivot[256];
Mask row[6],col[6];
U currP;
long long ac=0;
void verify(vector<Mask>&D) {
 ++leaves;
 bool tall=false;
 for(int i=0;i<6;i++)for(Mask m=row[i];m;){
    int x=pos(m);m.m[x>>6]&=m.m[x>>6]-1ULL;
    if(val[x]>=M){tall=true;break;}
 }
 if(!tall)return;

 for(auto d:D){
   int q[6];
   for(int i=0;i<6;i++)for(int j=0;j<6;j++)if(d&row[i]&col[j])q[i]=j;
   for(auto e:D)if(e>d&&!(e&d)){
     int perm[6];for(int i=0;i<6;i++)for(int j=0;j<6;j++)if(e&row[i]&col[q[j]])perm[i]=j;
     bool ok=true;
     for(int i=0;i<6;i++)if(perm[perm[i]]!=i)ok=false;
     if(!ok)continue;
     int ord[6],n=0;
     for(int i=0;i<6;i++)if(i<perm[i]){ord[n]=i;ord[5-n++]=perm[i];}
     cout<<"SOLVED S="<<S<<" P="<<currP<<endl;
     for(int i:ord){for(int j:ord)cout<<val[pos(row[i]&col[q[j]])]<<" ";cout<<"\n";}
     exit(0);
   }
 }
}
#include <immintrin.h>
long long branch=0;
#include "blocks.hpp"
template<int K> struct Bits {
 __m512i b[K];
 void set(int j){auto p=(U*)b;p[j>>6]|=1ULL<<(j&63);}
 int pop() {
  for(int j=0;j<K;j++){
   auto m=_mm512_test_epi64_mask(b[j],b[j]);if(!m)continue;
   int t=countr_zero(unsigned(m));U &u=((U*)b)[j*8+t];int i=countr_zero(u);u&=u-1;return j*512+64*t+i;
  }
  return -1;
 }
 bool any()const{
  auto x=b[0];for(int j=1;j<K;j++)x=_mm512_or_si512(x,b[j]);return _mm512_test_epi64_mask(x,x);
 }
 int size()const{
  auto x=_mm512_popcnt_epi64(b[0]);
  for(int j=1;j<K;j++)x=_mm512_add_epi64(x,_mm512_popcnt_epi64(b[j]));
  return _mm512_reduce_add_epi64(x);
 }
 Bits operator &(const Bits &z)const{Bits v;for(int j=0;j<K;j++)v.b[j]=b[j]&z.b[j];return v;}
 Bits operator |(const Bits &z)const{Bits v;for(int j=0;j<K;j++)v.b[j]=b[j]|z.b[j];return v;}
 Bits operator ~()const{Bits v;for(int j=0;j<K;j++)v.b[j]=~b[j];return v;}
};
struct Code{Mask mask; int i[6];};
Code codes[8192];
template<int K> struct Engine{
 using B=Bits<K>;
 B inc[256],cross[512*K],sep[512*K];
 B pool[12][11];
 inline bool match(B v){
   for(int i;(i=v.pop())>=0;)if((v&sep[i]).any())return true;
   return false;
 }
 bool possible(B d,int open){
    for(int u;(u=d.pop())>=0;){
       B t=d&sep[u];
       for(int w;(w=t.pop())>=0;){
           if(window(open,codes[u].mask,codes[w].mask))return true;
       }
    }
    ++pruned; return false;
 }
 template<int stage> void dfs(int h,int v,Mask rows,Mask cols,const B&A,const B&C,const B&diags,B cand,bool isRow){
   int depth=stage<3?stage:h+v-2;
   ++nodes;visits[depth]++;
   int y=h+isRow,x=v+!isRow;
   int open=(31&~((1<<(y-1))-1))|((31&~((1<<(x-1))-1))<<5);
   for(int idx;(idx=cand.pop())>=0;){
      B d=diags&cross[idx];
      if(!d.any())continue;
      if(depth<2){
        B a=A&(isRow?sep[idx]:cross[idx]),c=C&(isRow?cross[idx]:sep[idx]);
        if(!match(d))continue;
        Mask m=codes[idx].mask;
        Mask R=isRow?rows|m:rows,T=isRow?cols:cols|m;
        int cell[8];
        auto pull=[&](Mask need,int start,int top){
           for(int part=0;part<4;part++){
             U cells=need.m[part];
             while(cells){
               cell[start++]=countr_zero(cells)+64*part;
               if(start==top)return;
               cells&=cells-1;
             }
           }
           assert(false);
        };
        bool which;
        B choice;
        if(depth){
            pull(R&~T,0,4);pull(T&~R,4,8);
        }else pull(isRow?(R&~T):(T&~R),0,8);
        const B& first=depth||isRow?c:a;
        const B& second=depth||!isRow?a:c;
        auto count=[&](int i,const B& can){
           const B &u=inc[cell[i]];
           __m512i v=_mm512_popcnt_epi64(u.b[0]&can.b[0]);
           for(int j=1;j<K;j++)v=_mm512_add_epi64(v,_mm512_popcnt_epi64(u.b[j]&can.b[j]));
           return v;
        };
        auto block=[&](int i,const B& can){
           auto z=count(i,can)|_mm512_slli_epi64(count(i+1,can),16)|_mm512_slli_epi64(count(i+2,can),32)|_mm512_slli_epi64(count(i+3,can),48);
           return _mm512_reduce_add_epi64(z);
        };
        __m128i test=_mm_minpos_epu16(_mm_set_epi64x(block(4,second),block(0,first)));
        int score=_mm_cvtsi128_si32(test);
        if(!(score&65535))continue;
        int k=score>>16;
        which=depth?k>=4:!isRow;
        choice=inc[cell[k]]&(which?a:c);
        (isRow?row[h]:col[v])=m;
        dfs<(stage<3?stage+1:3)>(y,x,R,T,a,c,d,choice,which);
        continue;
      }
      int count=d.size();
      if(count<2)continue;
      Mask m=codes[idx].mask;
      Mask R=isRow?rows|m:rows,T=isRow?cols:cols|m;
      auto ok=[&](Mask need,const B& can){
        for(int j=0;j<4;j++){
          U bits=need.m[j];while(bits){
             int l=countr_zero(bits)+64*j;
             if(!(can&inc[l]).any())return false;
             bits&=bits-1;
          }
        }
        return true;
      };
      B good;
      if(count<=3){
         B t=d;
         int u=t.pop(),w=t.pop();
         good=cross[u]&cross[w];
         if(count==3){
             int z=t.pop();
             good=good|((cross[u]|cross[w])&cross[z]);
         }
      }
      B a,c;
      if(isRow){
         c=C&cross[idx];
         if(count<=3)c=c&good;
         if(!ok(R&~T,c))continue;
         a=A&sep[idx];
         if(count<=3)a=a&good;
         if(!ok(T&~R,a))continue;
      }else{
         a=A&cross[idx];
         if(count<=3)a=a&good;
         if(!ok(T&~R,a))continue;
         c=C&sep[idx];
         if(count<=3)c=c&good;
         if(!ok(R&~T,c))continue;
      }
      int best=INT_MAX;
      B choice;bool which;
      auto cover=[&](Mask need,const B& can,bool direction){
         for(int l=0;l<4;l++){
           U part=need.m[l];
           while(part){
              int i=countr_zero(part)+l*64;part&=part-1;
              const B &z=inc[i];
              if(best>1){
                B q=can&z;
                if(depth<2&&!q.any())return false;
                int n=q.size();
                if(n<best)best=n,choice=q,which=direction;
              }else if(depth>=2)return true;else if(!(can&z).any())return false;
           }
         }
         return true;
      };
      if(isRow){
         if(!cover(R&~T,c,false)||!cover(T&~R,a,true))continue;
      }else if(!cover(T&~R,a,true)||!cover(R&~T,c,false))continue;
      if(!match(d))continue;
      (isRow?row[h]:col[v])=m;
      if(depth==3&&!possible(d,open))continue;
      if(open){
        assert(best!=INT_MAX);
        dfs<(stage<3?stage+1:3)>(y,x,R,T,a,c,d,choice,which);
      }else{
        vector<Mask>D;
        for(int j;(j=d.pop())>=0;)D.push_back(codes[j].mask);
        verify(D);
      }
   }
 }
 void start(int r,int c,int peak,B limit){
  ++calls;
  B d=limit&cross[r]&cross[c];
  if(!match(d))return;
  ++ac;
  B A=limit&cross[c]&sep[r],C=limit&cross[r]&sep[c];
  int best=INT_MAX,sel=-1;B q;
  for(int i=0;i<5;i++){
    B a=A&inc[codes[c].i[i]],b=C&inc[codes[r].i[i]];
    if(!a.any()||!b.any())return;
    int p=a.size(),z=b.size();
    if(p<best)best=p,sel=i,q=a;
    if(z<best)best=z,sel=i+5,q=b;
  }
  row[0]=codes[r].mask;col[0]=codes[c].mask;
  ++branch;
  dfs<0>(1,1,row[0],col[0],A,C,d,q,sel<5);
 }
 void solve(int sz,int n){
   for(int i=0;i<sz;i++)inc[i]=B{};
   bool useful=false;
   for(int i=0;i<n;i++)for(int x:codes[i].i)inc[x].set(i);
   for(int j=0;j<sz;j++)if(val[j]>=M&&inc[j].size()>=2)useful=true;
   if(!useful)return;
   for(int i=0;i<n;i++){
     B any=inc[codes[i].i[0]],two={};
     for(int k=1;k<6;k++){
       B &u=inc[codes[i].i[k]];
       two=two|(any&u);any=any|u;
     }
     cross[i]=any&~two;sep[i]=~any;
   }
   B limit={};
   Mask one=0,two=0,three=0;
   for(int l=0,r;l<n;l=r){
     int x=codes[l].i[5];
     for(r=l;r<n&&codes[r].i[5]==x;r++){
       Mask u=codes[r].mask;three|=two&u;two|=one&u;one|=u;limit.set(r);
     }
     if(!pivot[x]||pc(two)<36||pc(three)<12)continue;
     for(int i=l;i<r;i++)if(!(codes[i].mask&~two))
     for(int j=l;j<i;j++)if(!(codes[j].mask&~two)&&single(codes[i].mask&codes[j].mask))
         start(i,j,x,limit);
   }
 }
};
template<int K>void go(int sz,int n){static Engine<K> eng;eng.solve(sz,n);}
#include "order.hpp"
void solve(U P,vector<Line>&a){
 currP=P;
 fill(id,id+S+1,-1);int sz=0;
 for(auto&t:a)for(int x:t.a)id[x]++;
 for(int i=1;i<=S;i++)if(id[i]>=0){assert(sz<256);val[sz++]=i;}
 if(sz<36||val[sz-1]<M)return;
 // Cell selection still scans rare labels first. Initial intersections use arrange().
 sort(val,val+sz,[](int i,int j){return id[i]<id[j]||(id[i]==id[j]&&i>j);});
 for(int j=0;j<sz;j++)id[val[j]]=j;
 int n=a.size();assert(n<=8192);
 n=arrange(a,n,sz);
 if(n<14)return;
 if(n<=512)go<1>(sz,n);else if(n<=1024)go<2>(sz,n);else if(n<=1536)go<3>(sz,n);else if(n<=2048)go<4>(sz,n);else if(n<=3072)go<6>(sz,n);else if(n<=4096)go<8>(sz,n);else go<16>(sz,n);
}
