struct R{U p,q;int operator[](int i)const{return int(p>>i&1)+int(q>>i&1);}};
constexpr int N=14763;
R Duo[N];
long long nk,filter1,filter2,joined,results,lim;
int cost[10][10][10];
void prep(){
 I6 p={0,1,2,3,4,5};
 vector<U> perm[3][3];
 do{
  U m=0;int a=0,b=0;
  for(int i=0;i<6;i++)m|=1ull<<(6*i+p[i]),a+=p[i]==i,b+=p[i]==5-i;
  if(a<=2&&b<=2)perm[a][b].push_back(m);
 }while(next_permutation(p.begin(),p.end()));
 set<pair<U,U>> reps;
 for(int a=0;a<3;a++)for(int b=0;b<3;b++)
  for(U u:perm[a][b])for(U v:perm[2-a][2-b])
    reps.insert({u|v,u&v});
 assert(reps.size()==N);
 int ix=0;for(auto [u,v]:reps)Duo[ix++]={u,v};
 for(int c=0;c<=9;c++)for(int i=0;i<=c;i++)for(int j=0;j<=i;j++){
   int a=c-i,b=i-j;
   cost[c][i][j]=max({a,b,j})>=4?40:a*(a-1)/2+b*(b-1)/2+j*(j-1)/2+i+j-minweight[c];
 }
}
#include "acc.hpp"
void out(R a,R b){
 results++;
 for(int i=0;i<36;i++){
   string f(a[i],'a');f+=string(b[i],'b');
   for(int j=0;j<7;j++)if(mono[T[j]]>>i&1)f+='1'+j;
   if(f.empty())f="-";
   cout<<f<<(i==35?'\n':' ');
 }
}
struct Candidate{U conflict;int id;};
void test(int slack){
 U sets[128]{};U single=0,groups[20];int lengths[20],ng=0;
 for(int i=0;i<36;i++){
   int k=0;for(int u:T)k=2*k+(mono[u]>>i&1);
   sets[k]|=1ull<<i;
 }
 Bits* index[36];int ni=0;
 for(int k=1;k<128;k++)if(sets[k]){
   int h=T[6-countr_zero(unsigned(k))];index[ni++]=&allowed[h][_pext_u64(sets[k],mono[h])];
 }
 int left=24;
 for(U x:sets)if(x){
   int l=popcount(x);
   left-=minweight[l];
   if(l==1)single|=x;else groups[ng]=x,lengths[ng++]=l;
 }
 assert(left==slack);
 static Candidate good[N];
 int n=0,c=lengths[0];U v=groups[0];
 auto act=[&](int j){
   R p=Duo[j];
   int f=cost[c][popcount(p.p&v)][popcount(p.q&v)]+popcount(p.p&single)+popcount(p.q&single);
   if(f>slack)return;
   filter1++;
   for(int i=1;i<ng;i++){
    f+=cost[lengths[i]][popcount(p.p&groups[i])][popcount(p.q&groups[i])];
    if(f>slack)break;
   }
   if(f>slack)return;
   filter2++;
   U conflict=0;
   for(int i=0;i<ng;i++){
    for(U u=groups[i];u;u&=u-1){
      int a=p[countr_zero(u)];
      for(U x=u&(u-1);x;x&=x-1)
        conflict=2*conflict+(a==p[countr_zero(x)]);
    }
   }
   for(int i=0;i<n;i++)if(!(good[i].conflict&conflict))out(p,Duo[good[i].id]);
   joined+=n;
   good[n++]={conflict,j};
 };
 switch(slack){
  case 0:shortlist<0>(index,ni,act);break;
  case 1:shortlist<1>(index,ni,act);break;
  case 2:shortlist<2>(index,ni,act);break;
  case 3:shortlist<3>(index,ni,act);break;
  default:for(int j=0;j<N;j++)act(j);
 }
 if(++nk%10000==0)cerr<<"nk="<<nk<<" f="<<filter1<<" opt="<<filter2<<" join="<<joined<<" result="<<results<<" cpu="<<clock()*1e-6<<endl;
 if(lim&&nk>=lim)exit(0);
}
