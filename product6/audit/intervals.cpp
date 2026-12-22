#include <cstdio>
#include <cstdlib>
#include <algorithm>
#include <vector>
#include <array>
#include <cstdint>
#include <cassert>
#include <ctime>
#include <climits>
using namespace std;
using U=uint64_t;
using W=__uint128_t;
constexpr int maxval=23900;
int L[maxval+1];
U countRanks,products,range_count,pairs;
void certify(){
   int wrong=0,least=INT_MAX;
   for(int n=1;n<=maxval;n++){
      int j=31-__builtin_clz(n),approx=j;
      U lo=U(n)<<(61-j),hi=lo,shortcut=U(n)<<(30-j);
      for(int k=0;k<20;k++){
         W lower=W(lo)*lo,upper=W(hi)*hi;
         bool bit=lower>=(W(1)<<123);
         assert(bit==(upper>=(W(1)<<123)));
         int shift=61+bit;
         lo=lower>>shift;
         hi=(upper+(W(1)<<shift)-1)>>shift;
         j=2*j+bit;
         U q=shortcut*shortcut;
         bool b=q>=(1ULL<<61);
         shortcut=q>>(30+b);
         approx=2*approx+b;
      }
      assert(j==approx||j==approx+1);
      L[n]=approx;
      wrong+=j!=approx;
      if(n>1)least=min(least,L[n]-L[n-1]);
   }
   assert(least>2);
   fprintf(stderr,"log_check=%d one_ulp_below_floor=%d min_step=%d\n",maxval,wrong,least);
}
int capsum(const vector<int>&D,int begin,int end,int cap){
   int n=D.size();assert(n>=36);
   ++countRanks;
   int offset=lower_bound(D.begin()+30,D.end(),(begin+20)/6)-(D.begin()+30);
   if(36+offset>n)return begin-1;
   int sl[6],cur=n;
   // For rank i (zero indexed), upper index is i + min_j (N_j - (42 - 6*j))
   // over the suffix of rank groups j from the largest to this one.
   for(int r=1;r<=6;r++){
      int c=r*(r-1)/2+(6-r)*(7-r)/2;
      int top=(end-c)/r;
      int count=upper_bound(D.begin(),D.end(),top)-D.begin();
      cur=min(cur,count-(42-6*r));
      if(cur<0||(r==1&&cur<offset))return begin-1;
      sl[6-r]=cur;
   }
   int least=0,budget=cap,full=0;
   int width[36],cost[36];
   for(int i=0;i<36;i++){
      int a=D[i+(i>=30?offset:0)],b=D[i+sl[i/6]];
      assert(a<=b);
      width[i]=b-a;cost[i]=L[b]-L[a];
      budget-=L[a];least+=a;full+=b;
   }
   if(budget<0)return begin-1;
   int spent=0,result=least;
   for(int i=35;i>=0;i--){
      spent+=cost[i];
      if(spent>budget){
         int64_t avail=budget-(spent-cost[i]);
         assert(avail>=0&&cost[i]>2);
         int64_t numerator=int64_t(result)*(cost[i]-2)+avail*width[i];
         return min<int>(end,numerator/(6LL*(cost[i]-2)));
      }
      result+=width[i];
   }
   assert(full==result);
   return min(end,full/6);
}
int main(int argc,char**argv){
   assert(argc==3);
   certify();
   auto in=fopen(argv[1],"r"),ref=fopen(argv[2],"r");
   assert(in&&ref);
   char line[131072];
   U p5[513],p4[1025];
   for(U x=0;x<=512;x++)p5[x]=x*x*x*x*x/3125;
   for(U x=0;x<=1024;x++)p4[x]=x*x*x*x;
   using Pair=pair<int,int>;
   vector<int>divs,D;
   vector<Pair> events,ans;
   int total=0,maxS=0;
   while(fgets(line,sizeof line,in)){
      ++total;
      char*end=nullptr;
      U p=strtoull(line,&end,10),left=p;
      int hi=strtoul(end,&end,10),lo=556;
      int primes[16],k=0,cap=0;
      divs.clear();divs.push_back(1);
      for(int f;(f=strtoul(end,&end,10));){
         primes[k++]=f;lo=max(lo,6*f+15);
         int start=0,stop=divs.size();
         do {
            cap+=6*(L[f]+2);
            left/=f;
            for(int i=start;i<stop;i++){
                int x=f*divs[i];
                if(x<=hi-15)divs.push_back(x);
            }
            start=stop;stop=divs.size();
         }while(left%f==0);
      }
      assert(left==1);
      events.clear();
      for(int x:divs){
         U q=p/x;
         int b=lower_bound(p5,p5+513,q)-p5;
         assert(b>=15&&b<=512);
         int i=k-1;
         while(i>=0&&q%primes[i])i--;
         assert(i>=0);
         U g=primes[i]*2;
         if(W(g)*g*g*g*g>=q){
            U needed=(256*q-1)/g+1;
            int m=lower_bound(p4,p4+1025,needed)-p4;
            assert(m<=1024);
            b=max<int>(b,g+m);
         }
         if(x+b<=hi)events.emplace_back(max(lo,x+b),x);
      }
      if(events.size()<36)continue;
      sort(events.begin(),events.end());
      int count[16]{},need=k;
      D.clear();ans.clear();
      for(int i=0,n=events.size();i<n;i++){
         int x=events[i].second;
         if(need){
            for(int j=0;j<k;j++)
              if(count[j]<6&&x%primes[j]==0&&++count[j]==6)--need;
         }
         D.insert(upper_bound(D.begin(),D.end(),x),x);
         int l=events[i].first,h=i+1<n?events[i+1].first-1:hi;
         if(l>h||need||i<35)continue;
         h=capsum(D,l,h,cap);
         if(h<l)continue;
         maxS=max(maxS,h);pairs+=h-l+1;
         if(!ans.empty()&&ans.back().second+1==l)ans.back().second=h;
         else ans.emplace_back(l,h);
      }
      if(ans.empty())continue;
      ++products;range_count+=ans.size();
      assert(fgets(line,sizeof line,ref));
      assert(strtoull(line,&end,10)==p);
      for(auto [a,b]:ans){
         assert(strtoul(end,&end,10)==unsigned(a));
         assert(strtoul(end,&end,10)==unsigned(b));
      }
      assert(*end=='\n');
   }
   assert(!fgets(line,sizeof line,ref));
   printf("all=%d accepted=%lu range_count=%lu pairs=%lu peak=%d steps=%lu cpu=%.3f\n",
       total,products,range_count,pairs,maxS,countRanks,double(clock())/CLOCKS_PER_SEC);
}
