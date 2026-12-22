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
#include "glue.hpp"
#include "attach.hpp"
int main(int argc,char**argv){
   Param z(6000000000ULL,556);
   Groups g(z);
   vector<vector<U>> bins(1+(z.high>>bits));
   U count=0,same=0,keys=0,matches=0,anchors=0;
   vector<size_t> sizes(bins.size());
   z.gen([&](int,int,int,int,int,int t,U q){
     if(t<=g.needed[q])sizes[q>>bits]++;
   });
   cerr<<"counted="<<accumulate(sizes.begin(),sizes.end(),U(0))<<" CPU="<<clock()*1e-6<<endl;
   for(size_t h=0;h<bins.size();h++) bins[h].reserve(sizes[h]);
   g.lines.reserve(270000000);
   g.pool.reserve(54000000);
   z.gen([&](int a,int b,int c,int d,int e,int t,U q){
     if(t>g.needed[q])return;count++;bins[q>>bits].push_back(code(a,b,c,d,t,q));
   });
   vector<unsigned short>().swap(g.needed);
   for(size_t h=0;h<bins.size();h++)assert(sizes[h]==bins[h].size());
   cerr<<"enumerated="<<count<<" CPU="<<clock()*1e-6<<endl;
   vector<int>lp(z.n+1);
   for(int i=2;i<=z.n;i++)if(!lp[i])for(int j=i;j<=z.n;j+=i)lp[j]=i;
   int peak=0;U passes=0;
   for(int h=0;auto &bin:bins){
      auto w=bin.data();
      sort(bin.begin(),bin.end());
      for(int i=0,j;i<int(bin.size());i=j){
          U u=w[i]>>offset;
          for(j=i+1;j<int(bin.size())&&(w[j]>>offset)==u;j++);
          if(j==i+1)continue;
          same++;
          int t=u&65535;U q=(u>>16)+(h<<bits);
          int mx=0,min1=z.n,min2=z.n;
          for(int k=i;k<j;k++){
             Row a=line(w[k]);assert(U(a.a)*a.b*a.c*a.d*a.e==q);
             mx=max({lp[a.a],lp[a.b],lp[a.c],lp[a.d],lp[a.e]});
             if(2*mx+10>t)break;
             for(int l=k+1;l<j;l++){
                Row b=line(w[l]);if(!a.dis(b))continue;
                min1=min<int>(min1,min(a.e,b.e));min2=min<int>(min2,max(a.e,b.e));
             }
          }
          if(min1==z.n)continue;
          keys++;
          peak=max(peak,j-i);
          g.add(q,t,min1,min2,mx,w+i,j-i);
      }
      vector<U>().swap(bin);
      h++;
   }
   cerr<<"same="<<same<<" keys="<<keys<<" groups="<<g.pool.size()<<" lines="<<g.lines.size()<<" peak="<<peak<<" CPU="<<clock()*1e-6<<endl;
   int begin=atoi(argv[1]),end=atoi(argv[2]);assert(begin>=0&&begin<end&&end<=275396);
   g.sweep(begin,end,[&](int S,U p,int xmax,vector<unsigned>&list){
       return check(g,S,p,xmax,list);
   });
   cerr<<"accepted="<<accepted<<" working="<<working<<" lines="<<totalLines<<" maxline="<<mc<<" maxval="<<mvalues<<" calls="<<calls<<" nodes="<<nodes<<" leaves="<<leaves<<endl;
}
