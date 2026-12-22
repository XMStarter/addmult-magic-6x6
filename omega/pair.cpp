#include "load.hpp"
#include <immintrin.h>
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
U cnt[14],hits;
U Y[6],X[6];
int step;
template<int K>
struct Engine{
 using B=Bits<K>;
 B inc[36],cr[512*K],sp[512*K];
 U M[512*K];
 void done(B d){
   for(int a;(a=d.pop())>=0;){
     B p=d&sp[a];if(!p.any())continue;
     int q[6];
     for(int i=0;i<6;i++)for(int j=0;j<6;j++)if(X[i]&Y[j]&M[a])q[i]=j;
     for(int b;(b=p.pop())>=0;){
        int w[6];for(int i=0;i<6;i++)for(int j=0;j<6;j++)if(X[i]&Y[q[j]]&M[b])w[i]=j;
        bool ok=true;for(int i=0;i<6;i++)if(w[w[i]]!=i){ok=false;break;} if(!ok)continue;
        int idx[6],n=0;
        for(int i=0;i<6;i++)if(i<w[i]){idx[n]=i;idx[5-n++]=w[i];}
        assert(n==3);++hits;
        cout<<step;for(int i:idx)for(int j:idx)cout<<" "<<countr_zero(X[i]&Y[q[j]]);cout<<"\n";
     }
   }
 }
 void dfs(int h,int v,U R,U T,const B&A,const B&C,const B&D){
   cnt[h+v]++;
   if(h+v==12){done(D);return;}
   int best=INT_MAX; B opt;bool vert;
   auto cover=[&](U x,const B& can,bool direction){
      while(x){
         int l=countr_zero(x);x&=x-1;
         B z=can&inc[l];
         if(!z.any())return false;
         if(best>1){
            int n=z.size();
            if(n<best)best=n,opt=z,vert=direction;
         }
      }
      return true;
   };
   if(!cover(R&~T,C,true)||!cover(T&~R,A,false))return;
   assert(best<INT_MAX);
   for(int i;(i=opt.pop())>=0;){
     B d=D&cr[i];
     if(!d.any())continue;
     B a=A&(vert?cr[i]:sp[i]),c=C&(vert?sp[i]:cr[i]);
     if(h+v>=4){
        int t=d.size();if(t<2)continue;
        B rem=d,good={};bool yes=false;
        for(int u;(u=rem.pop())>=0;){
           B others=rem&sp[u];
           if(!others.any())continue;
           yes=true;
           if(t>4)break;
           for(int w;(w=others.pop())>=0;)good=good|(cr[u]&cr[w]);
        }
        if(!yes)continue;
        if(t<=4)a=a&good,c=c&good;
     }
     if(vert){
         Y[v]=M[i];dfs(h,v+1,R,T|M[i],a,c,d);
     }else{
         X[h]=M[i];dfs(h+1,v,R|M[i],T,a,c,d);
     }
   }
 }
 void solve(Strips&b){
   int n=b.lines.size();assert(n<=K*512);
   fill(inc,inc+36,B{});
   for(int i=0;i<n;i++)for(U w=M[i]=b.lines[i];w;w&=w-1)inc[countr_zero(w)].set(i);
   for(int i=0;i<n;i++){
      U w=M[i];
      B one=inc[countr_zero(w)],two={};
      while(w&=w-1){
         auto &u=inc[countr_zero(w)];two=two|(one&u);one=one|u;
      }
      cr[i]=one&~two;sp[i]=~one;
   }
   B I=inc[min_element(b.nn,b.nn+36)-b.nn];
   for(int i;(i=I.pop())>=0;){
      B J=I&cr[i];
      for(int j;(j=J.pop())>=0;){
         X[0]=M[i];Y[0]=M[j];
         B d=cr[i]&cr[j],e=d;
         for(int k;(k=e.pop())>=0;)if((e&sp[k]).any()){
           dfs(1,1,M[i],M[j],sp[i]&cr[j],cr[i]&sp[j],d);break;
         }
      }
   }
 }
};
template<int K>void solve(Strips&b){static Engine<K> eng;eng.solve(b);}
int main(int argc,char**argv){
   ios::sync_with_stdio(false);cin.tie(nullptr);
   Strips b;
   int lo=atoi(argv[1]),hi=atoi(argv[2]),first=atoi(argv[3]),last=atoi(argv[4]);
   while(b.load()){
      if(++step<first||b.peak<lo||b.peak>hi)continue;
      if(step>last)break;
      fill(cnt,cnt+14,0);hits=0;auto t=clock();
      b.build();
      int n=b.lines.size();
      if(n<=512)solve<1>(b);
      else if(n<=1024)solve<2>(b);
      else solve<3>(b);
      cerr<<step<<" "<<b.peak<<" "<<n<<" "<<*min_element(b.nn,b.nn+36)<<" "<<hits<<" "<<(clock()-t)*1e-6;
      for(int j=2;j<=12;j++)cerr<<" "<<cnt[j];
      cerr<<endl;
   }
   cerr<<"CPU="<<clock()*1e-6<<endl;
}
