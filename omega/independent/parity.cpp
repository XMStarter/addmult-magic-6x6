#include <bits/stdc++.h>
using namespace std;
using U=uint32_t;
using Grid=array<int,36>;
constexpr int M=32768;
vector<pair<U,U>> prefixes;
U id[8][8],cache[M],stamp[M],cur;
vector<U> supports;
long long built,scanned,survive,passed,formal,invis,degenerate;
void precompute(){
 int k=0;
 for(int i=0;i<8;i++)for(int j=i;j<8;j++)if(i<3||j>i){
   id[i][j]=id[j][i]=1u<<k;++k;
 }
 assert(k==31);
 for(int p=0;p<6561;p++){
   int u[8],v=p;
   for(int a=0;a<8;a++)u[a]=v%3,v/=3;
   U reject=0,active=0;
   for(int i=0;i<8;i++)for(int j=i;j<8;j++){
    if(u[i]+u[j]<2)reject|=id[i][j];
    if(u[i]+u[j]==2)active|=id[i][j];
   }
   prefixes.push_back({reject,active});
 }
}
void close(U E){
 supports.clear();cur++;
 auto add=[](U x){
   if(!x)return false;
   int h=(x*2654435761u)>>(32-15);
   while(stamp[h]==cur){
     if(cache[h]==x)return false;
     h=(h+1)&(M-1);
   }
   stamp[h]=cur;cache[h]=x;
   supports.push_back(x);assert(supports.size()<M/2);return true;
 };
 add(E);
 // Intersection with the next mask where necessary.
 // A mask must not be skipped merely because it coincides with the previous one:
 // this follows automatically from the closedness of the previous family.
 for(auto [reject,active]:prefixes)if(!(reject&E)){
    U v=active&E;int n=supports.size();
    if(!add(v))continue;
    for(int i=0;i<n;i++)add(v&supports[i]);
 }
 built++;scanned+=supports.size();
}
int main(int argc,char**argv){
 precompute();
 ifstream file(argc>1?argv[1]:"../boards2");assert(file);
 string alpha="abc12345",X[36];
 map<int,vector<Grid>> solutions;
 int n;
 while(cin>>n){
   Grid q;for(int&v:q)cin>>v;
   assert(cin);
   solutions[n].push_back(q);
 }
 int row=0;
 for(auto&[s,vec]:solutions){
   while(row<s){for(auto&c:X)file>>c;row++;assert(file);}
   U E=0,all=0,P[36]{};
   int dec[36]{},goal=0;
   for(int j=0;j<36;j++){
     auto&c=X[j];
     if(c=="-")continue;
     for(int a=0;a<c.size();a++){
       int z=alpha.find(c[a]);
       dec[j]+=1<<(4*z);
       for(int b=0;b<a;b++){
        U y=id[z][alpha.find(c[b])];assert(y);
        P[j]^=y;E|=y;
       }
     }
     all|=P[j];
   }
   for(char c:string("aabbcc12345"))goal+=1<<(4*alpha.find(c));
   close(E);
   for(auto&g:vec){
      U mask[14]{};int val[14]{};
      uint64_t use=0;
      for(int i=0;i<36;i++){
        int j=g[i];assert(j>=0&&j<36);
        use|=1ull<<j;
        auto update=[&](int a){mask[a]^=P[j];val[a]+=dec[j];};
        update(i/6);update(i%6+6);
        if(i/6==i%6)update(12);
        if(i/6+i%6==5)update(13);
      }
      assert(use+1==1ull<<36);
      for(int a:val)assert(a==goal);
      U good=0,bad=0;
      for(U v:supports){
        int sum=popcount(v&mask[0])&1;
        bool ok=true;
        for(int i=1;i<14;i++)if((popcount(v&mask[i])&1)!=sum){ok=false;break;}
        if(!ok)continue;
        formal++;
        if(v&all)good++;else bad++;
      }
      if(good||bad){
        passed++;invis+=!!bad;degenerate+=!good;
        cout<<s;for(int j:g)cout<<" "<<j;cout<<"\n";
      }
      survive++;
   }
 }
 cerr<<"boards="<<built<<" supports="<<scanned<<" placements="<<survive<<" passed="<<passed<<" masks="<<formal<<" invisible="<<invis<<" invisibleOnly="<<degenerate<<" cpu="<<clock()*1e-6<<endl;
}
