#include <bits/stdc++.h>
using namespace std;
using U=uint64_t;
using I5=array<int,5>;using I6=array<int,6>;using H=array<unsigned char,32>;
constexpr U FULL=(1ull<<36)-1;
struct R{U p=0,q=0;int get(int i)const{return int(p>>i&1)+int(q>>i&1);}};
struct Layout{
 int nonempty,cnt[32],w[32],nr=0;
 void init(H h){
   nonempty=0;int bits=3;
   for(int k=1;k<32;k++)if(h[k]){
    cnt[nonempty]=k;w[nonempty++]=bit_width(unsigned(h[k]));bits+=bit_width(unsigned(h[k]))*2;
   }
   assert(bits<=64);
 }
 U key(const array<U,32>&m,R r)const{
   U f=popcount(r.q);
   for(int i=0;i<nonempty;i++){
    U v=m[cnt[i]];
    f=(f<<w[i])|popcount(r.p&v);
    f=(f<<w[i])|popcount(r.q&v);
   }
   return f;
 }
};
struct TBoard{
 int id;
 I5 p;
 int key[3];
 int pairpop[3];
};
struct Shape{
 Layout l;vector<I5> autos;
 vector<TBoard> boards;
 unordered_map<U,int> codes;
 int reg(U f){int x=codes.size();return codes.emplace(f,x).first->second;}
};
struct WS{int g;I5 p;};
vector<Shape> G;
map<H,WS> indexer;
vector<array<U,32>> BH;
vector<array<R,3>> BR;
vector<I5> perms;
int move5(int m,const I5&p){int n=0;for(int i=0;i<5;i++)if(m>>i&1)n|=1<<p[i];return n;}
I5 inverse(I5 p){I5 q;for(int i=0;i<5;i++)q[p[i]]=i;return q;}
int intersection(R a,R b){
 return popcount(a.p&b.p)|(popcount(a.p&b.q)<<4)|(popcount(a.q&b.p)<<8)|(popcount(a.q&b.q)<<12);
}
void input(){
 I5 p={0,1,2,3,4};do{perms.push_back(p);}while(next_permutation(p.begin(),p.end()));
 string cell;
 while(cin>>cell){
   H h{};array<U,32> group{};array<R,3> em{};
   for(int j=0;j<36;j++){
    if(j)cin>>cell;
    int m=0;
    for(char c:cell){
      if(c>='1'&&c<='5')m|=1<<(c-'1');
      else if(c>='a'&&c<='c'){
       auto&r=em[c-'a'];if(r.p>>j&1)r.q|=1ull<<j;
       r.p|=1ull<<j;
      }else assert(c=='-');
    }
    h[m]++;group[m]|=1ull<<j;
   }
   if(!indexer.count(h)){
     int g=G.size();G.emplace_back();auto&S=G.back();S.l.init(h);
     for(auto q:perms){
       H t{};for(int k=0;k<32;k++)t[move5(k,q)]=h[k];
       indexer[t]={g,inverse(q)};
       if(t==h)S.autos.push_back(q);
     }
   }
   auto [g,v]=indexer[h];auto&S=G[g];
   int id=BH.size();BH.push_back(group);BR.push_back(em);
   for(auto q:S.autos){
    TBoard b{};b.id=id;
    for(int k=0;k<5;k++)b.p[k]=q[v[k]];
    array<U,32> m{};
    for(int k=0;k<32;k++)m[move5(k,b.p)]=group[k];
    for(int k=0;k<3;k++){
      b.key[k]=S.reg(S.l.key(m,em[k]));
      b.pairpop[k]=intersection(em[k],em[(k+1)%3]);
    }
    S.boards.push_back(b);
   }
 }
}
vector<U> mono;
vector<R> duo;
vector<array<int,96>> mirror[96];
void build(){
 I6 p={0,1,2,3,4,5};
 vector<pair<U,int>> masks[3][3];
 do{
  U m=0;int a=0,b=0;
  for(int i=0;i<6;i++)m|=1ull<<(6*i+p[i]),a+=p[i]==i,b+=p[i]==5-i;
  if(a<=2&&b<=2)masks[a][b].push_back({m,0});
  if(a==1&&b==1)mono.push_back(m);
 }while(next_permutation(p.begin(),p.end()));
 assert(mono.size()==96);
 set<pair<U,U>> reps;
 for(int a=0;a<3;a++)for(int b=0;b<3;b++)
  for(auto u:masks[a][b])for(auto v:masks[2-a][2-b])
    reps.insert({u.first|v.first,u.first&v.first});
 for(auto [u,v]:reps)duo.push_back({u,v});
 assert(duo.size()==14763);
 do{
  if(p[0]+p[5]!=5||p[1]+p[4]!=5||p[2]+p[3]!=5)continue;
  for(int c=0;c<2;c++)for(int t=0;t<2;t++){
   array<int,96> mov;int k=-1;
   for(int i=0;i<96;i++){
     U z=0;
     for(U m=mono[i];m;m&=m-1){
       int j=countr_zero(m);int a=p[j/6],b=p[c?5-j%6:j%6];
       z|=1ull<<(t?6*b+a:6*a+b);
     }
     mov[i]=find(mono.begin(),mono.end(),z)-mono.begin();
     assert(mov[i]<96);if(mov[i]==0)k=i;
   }
   assert(k>=0);mirror[k].push_back(mov);
  }
 }while(next_permutation(p.begin(),p.end()));
 for(auto&v:mirror)assert(v.size()==2);
}
long long tested,valid,raw,matched,nt;
long long tally[2000];
bool process(int g,const array<U,32>&m);
void choose5(){
 I5 T={0,0,0,0,0};
 for(T[1]=1;T[1]<93;T[1]++)
 for(T[2]=T[1]+1;T[2]<94;T[2]++)
 for(T[3]=T[2]+1;T[3]<95;T[3]++)
 for(T[4]=T[3]+1;T[4]<96;T[4]++){
   raw++;bool skip=false;
   for(int u:T){
     for(auto&v:mirror[u]){
       I5 W;for(int i=0;i<5;i++)W[i]=v[T[i]];
       sort(W.begin(),W.end());if(W<T){skip=true;break;}
     }
     if(skip)break;
   }
   if(skip)continue;
   nt++;
   H h{};array<U,32> M{};
   for(int j=0;j<36;j++){
      int k=0;for(int i=0;i<5;i++)k|=(mono[T[i]]>>j&1)<<i;
      h[k]++;M[k]|=1ull<<j;
   }
   auto it=indexer.find(h);if(it==indexer.end())continue;
   auto [g,p]=it->second;
   array<U,32> m{};for(int k=0;k<32;k++)m[move5(k,p)]=M[k];
   matched++;tally[g]++;tested+=G[g].boards.size();
   if(!process(g,m))break;
 }
}
long long match1,match2,match3,cp,ca,cm,full,bare;
int limit;
void finish(const TBoard&b,const array<U,32>&m,R a,R r,R c){
   full++;
   int look[27*32];
   fill(look,look+27*32,-1);
   const auto&em=BR[b.id];
   for(int k=0;k<32;k++){
     int g=move5(k,b.p);
     for(U x=BH[b.id][k];x;x&=x-1){
       int j=countr_zero(x);
       int h=27*g+em[0].get(j)+3*em[1].get(j)+9*em[2].get(j);
       assert(look[h]<0);
       look[h]=j;
     }
   }
   int who[36];
   for(int k=0;k<32;k++){
      for(U x=m[k];x;x&=x-1){
       int j=countr_zero(x);
       int h=27*k+a.get(j)+3*r.get(j)+9*c.get(j);
       if(look[h]<0)return;
       who[j]=look[h];
       look[h]=-1;
      }
   }
   bare++;
   cout<<b.id+1;for(int u:who)cout<<" "<<u;
   cout<<"\n";
}
bool process(int g,const array<U,32>&m){
 if(limit&&matched>limit)return false;
 auto&S=G[g];
 static vector<R> opt[10000];
 assert(S.codes.size()<10000);
 for(int j=0;j<S.codes.size();j++)opt[j].clear();
 for(auto r:duo){
    U f=S.l.key(m,r);
    auto it=S.codes.find(f);if(it==S.codes.end())continue;
    opt[it->second].push_back(r);
 }
 for(const auto&b:S.boards){
   int small=0,big=1;
   int size[3];for(int j=0;j<3;j++)size[j]=opt[b.key[j]].size();
   if(!size[0]||!size[1]||!size[2])continue;
   match3++;int h=0;
   if(size[1]>size[h])h=1;
   if(size[2]>size[h])h=2;
   int i=(h+1)%3,k=(i+1)%3;
   R x[3];
   for(R a:opt[b.key[i]])for(R r:opt[b.key[k]]){
      cp++;
      if(intersection(a,r)!=b.pairpop[i])continue;
      ca++;
      x[i]=a;x[k]=r;
      for(R c:opt[b.key[h]]){
         cm++;
         if(intersection(r,c)!=b.pairpop[k]||intersection(c,a)!=b.pairpop[h])continue;
         x[h]=c;
         finish(b,m,x[0],x[1],x[2]);
      }
   }
 }
 if(matched%1000==0||limit==matched)
 cerr<<matched<<" tests="<<tested<<" options="<<match3<<" pairs="<<cp<<" survivors="<<ca<<" third="<<cm<<" full="<<full<<" bare="<<bare<<" cpu="<<clock()*1e-6<<endl;
 return true;
}

int main(int argc,char**argv){
 ios::sync_with_stdio(false);cin.tie(nullptr);input();build();limit=argc>1?atoi(argv[1]):0;
 cerr<<"N="<<BH.size()<<" shapes="<<G.size()<<" aliases="<<indexer.size()<<" cpu="<<clock()*1e-6<<endl;
 choose5();
 for(int i=0;i<(int)G.size();i++)cerr<<i<<" copies="<<G[i].boards.size()<<" codes="<<G[i].codes.size()<<" masks="<<tally[i]<<" combos="<<tally[i]*G[i].boards.size()<<"\n";
 cerr<<"bare="<<bare<<" full="<<full<<" raw="<<raw<<" nt="<<nt<<" matched="<<matched<<" tested="<<tested<<" cpu="<<clock()*1e-6<<endl;
}
