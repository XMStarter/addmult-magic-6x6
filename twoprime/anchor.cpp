#include <algorithm>
#include <array>
#include <cassert>
#include <cmath>
#include <cstdint>
#include <ctime>
#include <iostream>
#include <string>
#include <vector>
#include <gmpxx.h>
using namespace std;
using m_int=mpz_class;
using ll=uint64_t;
using z=__uint128_t;
constexpr int N=96;
ll sumlimit;
constexpr ll Plimit=1000000000000000000ULL;
constexpr int BITS=12;
constexpr ll MASK=(1ULL<<BITS)-1;
constexpr ll D=76000000;
struct Val{ll x;int a,b;};
struct Pwr{z P;int a,b;};
struct Five{ll s,c;};
struct Hit{ll t;unsigned low,high;};
vector<Hit> hits[N][N];
struct Tmp{ll s;unsigned idx,lo,hi;};
vector<ll> packed;
ll filter0,filter1,filter2,maxlines;
unsigned mark[4096],once[4096],total[4096],stamp;
using Row=array<int,6>;
vector<Row> pool;
extern ll qual; extern vector<Tmp> aux;
ll filtered3,filtered4,large;
ll anchors,completed_stars,potential;
template<typename U>inline int lastbit(U m){
    if constexpr(sizeof(U)==8)return __builtin_ctzll(m);
    else return ll(m)?__builtin_ctzll(ll(m)):64+__builtin_ctzll(ll(m>>64));
}
template<typename U>inline int countbits(U m){
    if constexpr(sizeof(U)==8)return __builtin_popcountll(m);
    else return __builtin_popcountll(ll(m))+__builtin_popcountll(ll(m>>64));
}
template<typename U>
bool star(U *apart,U *one,U *cross,U chosen,U todo,U rows,U diag,int depth){
    if(countbits(rows)<5||countbits(diag)<2)return false;
    if(depth==6){
       ++completed_stars;
       return true;
    }
    U cols=todo&cross[depth];
    while(cols){
       int c=lastbit(cols);cols&=cols-1;
       if(star(apart,one,cross,chosen|(U(1)<<c),todo&apart[c],rows&one[c],diag&one[c],depth+1))return true;
    }
    return false;
}
template<typename U>bool viable(){
 static U index[4096];
 static U cross[256][6],apart[256];
 const int n=pool.size();
 if(n>int(8*sizeof(U))){large++;return true;}
 U all=~U(0);if(n<int(8*sizeof(U)))all=(U(1)<<n)-1;
 for(auto& row:pool)for(int e:row)index[e]=0;
 for(int k=0;k<n;k++)for(int e:pool[k])index[e]|=U(1)<<k;
 auto pop=[](U x){if constexpr(sizeof(U)==8)return __builtin_popcountll(x);else return __builtin_popcountll(ll(x))+__builtin_popcountll(ll(x>>64));};
 U active=all;
 for(int k=0;k<n;k++){
   auto&r=pool[k];U a=index[r[0]],b=index[r[1]],c=index[r[2]],d=index[r[3]],e=index[r[4]],f=index[r[5]];
   U g=a|b,h=c|d,i=e|f;
   apart[k]=all&~(g|h|i);
   if(pop(apart[k])<5){active&=~(U(1)<<k);continue;}
   cross[k][0]=a&~(b|h|i);cross[k][1]=b&~(a|h|i);
   cross[k][2]=c&~(d|g|i);cross[k][3]=d&~(c|g|i);
   cross[k][4]=e&~(f|g|h);cross[k][5]=f&~(e|g|h);
 }
 while(pop(active)>=12){
   U prev=active;
   for(int k=0;k<n;k++)if((active>>k)&1){
      bool pass=pop(apart[k]&active)>=5;
      for(int j=0;j<6&&pass;j++)pass=bool(cross[k][j]&active);
      if(!pass)active&=~(U(1)<<k);
   }
   if(prev==active)break;
 }
 if(pop(active)<12)return false;
 ++filtered3;
 U diag=0;
 static U one[256];
 for(int k=0;k<n;k++){
    U m[6];for(int j=0;j<6;j++)m[j]=index[pool[k][j]];
    one[k]=0;
    bool ok=true;
    for(int j=0;j<6;j++){
       U S=m[j]&all;
       for(int g=0;g<6;g++)if(g!=j)S&=~m[g];
       one[k]|=S;
       if(pop(S&active)<2)ok=false;
    }
    if(ok)diag|=U(1)<<k;
 }
 if(pop(diag)<2)return false;
 ++potential;
 U todo=active;
 while(todo){
    int k=lastbit(todo);todo&=todo-1;
    if(pop(todo)<11)break;
    ++anchors;
    if(star(apart,one,cross[k],U(0),todo,todo&apart[k],diag&one[k],0))return true;
 }
 return false;
}
bool check(int k,int m,int p,int q,int a,int b,z P){
  if(m-k<6)return false;
  ++qual;
  ++stamp;assert(stamp);
  int doubles=0,triples=0,count=0;
  auto visit=[&](int v){
     if(mark[v]!=stamp){mark[v]=stamp;total[v]=1;}
     else if(++total[v]==2)++doubles;
     else if(total[v]==3)++triples;
  };
  for(int j=k;j<m;j++){
     auto [s,idx,lo,hi]=aux[j];
     for(unsigned h=lo;h<hi;h++){
        ++count;visit(idx);
        ll v=packed[h];for(int i=0;i<5;i++,v>>=BITS)visit(v&MASK);
     }
  }
  maxlines=max(maxlines,ll(count));
  if(count<14||doubles<36||triples<12)return false;
  ++filter0;
  pool.clear();
  for(int j=k;j<m;j++){
     auto [s,idx,lo,hi]=aux[j];
     for(unsigned h=lo;h<hi;h++){
        Row r;r[0]=idx;
        ll v=packed[h];for(int i=1;i<6;i++,v>>=BITS)r[i]=v&MASK;
        bool valid=true;for(int e:r)if(total[e]<2)valid=false;
        if(valid)pool.push_back(r);
     }
  }
  if(pool.size()<14)return false;
  ++filter1;
  return pool.size()<=64?viable<ll>():viable<z>();
}

vector<Tmp> aux;
vector<Val> vals;
vector<Pwr> prods;
vector<int> divs[N][N];
int lower0[6][N][N];
int ids[N][N];
z powers[N][N],bound;
unsigned high0[N][N];
vector<Five> tab;
ll strips,groupcount,pairs0,qual,candidates,orders,pqs,peak;
string asstr(z x){
  string s;do{s.push_back(char('0'+x%10));x/=10;}while(x);reverse(s.begin(),s.end());return s;
}
z powerlimit(ll x,int m,z limit){
   z v=1;
   while(m-->0){ if(v>limit/x)return limit+1;v*=x;}
   return v;
}
bool possible(int p,int q){
  vector<m_int> list;
  for(m_int u=1,i=0;i<36;i++,u*=p)
    for(m_int v=u,j=0;j<36;j++,v*=q)list.push_back(v);
  nth_element(list.begin(),list.begin()+36,list.end());
  m_int r=1,s=1;
  for(int i=0;i<36;i++)r*=list[i];
  for(int i=0;i<6;i++)s*=m_int(asstr(bound));
  return r<=s;
}
bool disj(ll a,ll b){
  for(int i=0;i<5;i++,a>>=BITS){
    ll c=b;
    for(int j=0;j<5;j++,c>>=BITS)if((a&MASK)==(c&MASK))return false;
  }
  return true;
}
template<int k>
inline void five(int a,int b,int lim,ll s,ll code){
  if(lim<k-1)return;
  auto &d=divs[a][b];
  int begin=lower0[k][a][b];
  if(begin>=int(d.size())||d[begin]>lim)return;
  for(int i=begin;i<int(d.size());i++){
     int j=d[i];if(j>lim)break;
     auto v=vals[j];
     if(sumlimit&&s+v.x>=sumlimit)break;
     if constexpr(k==2){
        int h=ids[a-v.a][b-v.b];
        assert(h>=0&&h<j);
        if(!sumlimit||s+v.x+vals[h].x<sumlimit)tab.push_back({s+v.x+vals[h].x,code+(ll(j)<<BITS)+ll(h)});
     }else{
        five<k-1>(a-v.a,b-v.b,j-1,s+v.x,code+(ll(j)<<(BITS*(k-1))));
     }
  }
}
void prepare(int p,int q){
  vals.clear();prods.clear();
  for(z u=1,a=0;u<=bound;u*=p,a++)for(z v=u,b=0;v<=bound;v*=q,b++){
     assert(a<N&&b<N);
     int i=a,j=b;
     prods.push_back({v,i,j});powers[i][j]=v;
     divs[i][j].clear();hits[i][j].clear();ids[i][j]=-1;
     high0[i][j]=0;
     if(v*D<=6*bound&&(!sumlimit||v<sumlimit))vals.push_back({ll(v),i,j});
  }
  sort(vals.begin(),vals.end(),[](auto u,auto v){return u.x<v.x;});
  assert(vals.size()<=MASK);
  for(int i=0;i<int(vals.size());i++)ids[vals[i].a][vals[i].b]=i;
  for(auto [P,a,b]:prods){
    auto &d=divs[a][b];
    for(int i=0;i<int(vals.size());i++)if(vals[i].a<=a&&vals[i].b<=b)d.push_back(i);
    for(int k=2;k<=5;k++){
       int i=0;
       while(i<int(d.size())&&powerlimit(vals[d[i]].x,k,P)<=P)++i;
       lower0[k][a][b]=i;
    }
  }
}
void solve(int p,int q){
 ++pqs;packed.clear();
 prepare(p,q);
 for(auto [P,a,b]:prods){
    if(P<37916487141ULL||(sumlimit&&P<=Plimit))continue;
    ++orders;
    for(int idx:divs[a][b]){
       auto [x,i,j]=vals[idx];
       if(z(x)*D>6*P)break;
       int A=a-i,B=b-j;
       if(sumlimit && powerlimit(sumlimit-x,5,3125*powers[A][B])<=3125*powers[A][B])continue;
       if(powerlimit(x,5,powers[A][B])<=powers[A][B])continue;
       high0[A][B]=max(high0[A][B],unsigned(idx));
    }
 }
 for(auto [Q,a,b]:prods)if(high0[a][b]){
    unsigned top=high0[a][b];
    ll upper=vals[top].x;
    int lim=upper_bound(vals.begin(),vals.end(),5*upper,[](ll x,Val v){return x<v.x;})-vals.begin()-1;
    tab.clear();
    five<5>(a,b,lim,0,0);
    peak=max(peak,ll(tab.size()));strips+=tab.size();
    sort(tab.begin(),tab.end(),[](auto x,auto y){return x.s<y.s;});
    for(int i=0,j;i<int(tab.size());i=j){
       for(j=i+1;j<int(tab.size())&&tab[i].s==tab[j].s;j++){}
       if(j==i+1)continue;
       ++groupcount;
       assert(packed.size()<100000000);unsigned start=packed.size();
       for(int g=i;g<j;g++){
          unsigned y=tab[g].c>>(BITS*4);
          if(y>=top)continue;
          for(int h=i;h<j;h++){
             if(h==g||!disj(tab[g].c,tab[h].c))continue;
             packed.push_back(tab[g].c);break;
          }
       }
       if(start!=packed.size()){
          sort(packed.begin()+start,packed.end());
          hits[a][b].push_back({tab[i].s,start,unsigned(packed.size())});++pairs0;
       }
    }
 }
 for(auto [P,a,b]:prods){
    if(P<37916487141ULL||(sumlimit&&P<=Plimit))continue;
    aux.clear();
    for(int idx:divs[a][b]){
      auto [x,i,j]=vals[idx];
      if(z(x)*D>6*P)break;
      for(auto [t,r,h]:hits[a-i][b-j]){
        if((sumlimit&&x+t>sumlimit)||z(x+t)*D>6*P)break;
        while(h>r&&(packed[h-1]>>(BITS*4))>=unsigned(idx))--h;
        if(h>r)aux.push_back({x+t,unsigned(idx),r,h});
      }
    }
    sort(aux.begin(),aux.end(),[](auto a,auto b){return a.s<b.s||(a.s==b.s&&a.idx<b.idx);});
    for(int i=0,j;i<int(aux.size());i=j){
       for(j=i+1;j<int(aux.size())&&aux[i].s==aux[j].s;j++){}
       if(!check(i,j,p,q,a,b,P))continue;
       ++candidates;
       cout<<p<<" "<<q<<" "<<a<<" "<<b<<" "<<asstr(P)<<" "<<aux[i].s<<" "<<pool.size()<<"\n";
    }
 }
 cerr<<p<<" "<<q<<" tuples "<<strips<<" repeats "<<groupcount<<" pairs "<<pairs0<<" six "<<qual<<" candidates "<<candidates<<" peak "<<peak<<" packed "<<packed.size()<<" filters "<<filter0<<" "<<filter1<<" "<<filter2<<" active "<<filtered3<<" potential "<<potential<<" anchors "<<anchors<<" overflow "<<large<<" maxlines "<<maxlines<<" CPU "<<clock()*1.0/CLOCKS_PER_SEC<<"\n";
}
bool prime(int x){for(int i=2;i*i<=x;i++)if(!(x%i))return false;return true;}
int main(int argc,char**argv){
 int n=18;
 if(argc>1)sumlimit=atoi(argv[1]);
 assert(sumlimit<=60000);
 bound=Plimit;
 if(sumlimit){bound=1;for(int i=0;i<6;i++)bound*=sumlimit;bound/=46656;}
 for(int p=2;p<100;p++)if(prime(p)){
    bool any=false;
    for(int q=p+1;q<100000;q++)if(prime(q)){
       if(!possible(p,q))break;
       any=true;solve(p,q);
    }
    if(!any)break;
 }
 cerr<<"LimitS "<<sumlimit<<" N "<<n<<" pairs "<<pqs<<" orders "<<orders<<"\n";
}
