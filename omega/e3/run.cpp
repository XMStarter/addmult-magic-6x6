#include <bits/stdc++.h>
using namespace std;
using U=uint64_t;
using I6=array<int,6>;using I8=array<int,8>;
constexpr U FULL=(1ull<<36)-1;
vector<U> mono;
vector<array<int,96>> mirror[96];
void build(){
 I6 p={0,1,2,3,4,5};
 do{
  U m=0;int a=0,b=0;
  for(int i=0;i<6;i++)m|=1ull<<(6*i+p[i]),a+=p[i]==i,b+=p[i]==5-i;
  if(a==1&&b==1)mono.push_back(m);
 }while(next_permutation(p.begin(),p.end()));
 assert(mono.size()==96);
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
I8 T;
int tmin[96][96];
U overlap[32];
long long tests[9],success[9],finals[5],picked,acc[9];
double endtime;
int limit;
#include "assign.hpp"
void assign(U one,U two,U three){
 int c=36-popcount(one);
 if(c<2||c>4)return;
 int w=c*(c-1)/2;
 int high=c-2;
 for(int u:T){
   int v=popcount(mono[u]&~two);
   if(v>4)return;
   w+=v*(v-1)/2;
   high+=max(0,v-2);
 }
 if(w>18||high>6)return;
 int distinct=0;
 if(three){
   for(int i=0;i<8;i++)for(int j=0;j<i;j++){
     int v=popcount(mono[T[i]]&mono[T[j]]&~three);
     w+=v*(v-1)/2;
   }
   if(popcount(three)==2){
    bool same=true;
    for(int u:T)if(popcount(mono[u]&three)==1){same=false;break;}
    if(same)w++;
   }
 }else{
   for(int i=0;i<8;i++)for(int j=0;j<i;j++){
     int v=popcount(mono[T[i]]&mono[T[j]]);
     w+=v*(v-1)/2;
   }
 }
 if(w>18)return;
 assert(w>=14);finals[18-w]++;run(18-w);
}
void dfs(int d,U one,U two,U three,int count,int cum){
 if(d==8){
   assign(one,two,three);
   return;
 }
 for(int j=T[d-1]+1;j<=96-(8-d);j++){
   tests[d]++;
   U m=mono[j];
   int extra=cum+popcount(m&two);if(extra>2)continue;
   U n3=three|(m&two);
   U n1=one|m;
   if(36-popcount(n1)<2||36-popcount(n1)>4+6*(7-d))continue;
   bool skip=false;
   int n=count;
   for(int i=0;i<d;i++){
     int r=T[i];
     if(d>=2&&tmin[j][r]<T[1]){skip=true;break;}
     U a=m&mono[r];if((a&(a-1)))overlap[n++]=a;
   }
   if(skip)continue;
   int cost=extra*2;constexpr int penalty[]={0,0,1,3,5,7,9};
   for(int i=0;i<n;i++)cost+=penalty[popcount(overlap[i]&~n3)];
   if(cost>4)continue;
   T[d]=j;
   acc[d]++;
   for(int i=0;i<=d;i++){
     for(auto&v:mirror[T[i]]){
       I8 W{};
       int y=100;
       for(int a=0;a<=d;a++)if(a!=i)y=min(y,v[T[a]]);
       if(y>T[1])continue;
       if(y<T[1]){skip=true;break;}
       for(int a=0;a<=d;a++)W[a]=v[T[a]];
       sort(W.begin(),W.begin()+d+1);
       if(lexicographical_compare(W.begin(),W.begin()+d+1,T.begin(),T.begin()+d+1)){skip=true;break;}
     }
     if(skip)break;
   }
   if(skip)continue;
   success[d]++;
   dfs(d+1,n1,two|(m&one),n3,n,extra);

   
 }
}
int main(int argc,char**argv){
 ios::sync_with_stdio(false);cin.tie(nullptr);build();init();
 endtime=argc>1?atof(argv[1]):100;
 for(int i=0;i<96;i++)for(int j=0;j<96;j++)
   tmin[i][j]=min({mirror[i][0][j],mirror[i][1][j],mirror[j][0][i],mirror[j][1][i]});
 T[0]=0;
 dfs(1,mono[0],0,0,0,0);
 for(int i=1;i<8;i++)cerr<<i<<" "<<tests[i]<<" "<<acc[i]<<" "<<success[i]<<endl;
 for(int i=0;i<=4;i++)cerr<<"slack "<<i<<" "<<finals[i]<<endl;
 cerr<<"visits="<<visits<<" outputs="<<outputs<<" cpu="<<clock()*1e-6<<endl;
}
