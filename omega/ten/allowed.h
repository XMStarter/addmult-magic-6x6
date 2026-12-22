struct R{U p,q;int operator[](int i)const{return int(p>>i&1)+int(q>>i&1);}};
constexpr int N=14763;
constexpr int NW=(N+63)/64;
R Duo[N];
U possible[36*36][NW];
long long totals[7][2][8],total,peakstat[8][7],hcount[7];
int stop=0,emit=0;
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
 for(int i=0;i<36;i++)for(int j=i+1;j<36;j++)for(int k=0;k<N;k++)
   if(Duo[k][i]!=Duo[k][j])possible[36*i+j][k/64]|=1ull<<(k%64);
}
void found(int id,U one,U two,U three){
 R a=Duo[id];
 int z=36-popcount(one|a.p);
 int f=popcount((one&~two&~a.p)|(~one&a.p&~a.q));
 int h=2*z+f-6,k=popcount(three|(two&a.p)|(one&a.q));
 assert(z<=1&&f<=10&&0<=h&&h<=6&&k<=h);
 int peak=2;
 if(k<h)for(U s=three|(two&a.p)|(one&a.q);s;s&=s-1){
   int v=countr_zero(s);int g=a[v];
   for(int u:T)g+=mono[u]>>v&1;
   peak=max(peak,g);
 }
 if(k&&k==h)peak=3;
 totals[h][z][k]++;peakstat[peak][h]++;hcount[h]++;total++;
 if(emit==1||(emit==2&&peak>=5)||(emit>2&&h==emit)){
   cout<<"10";
   for(int j=0;j<36;j++){
     string s;
     for(int i=0;i<9;i++)if(mono[T[i]]>>j&1)s+='0'+i;
     s+=string(a[j],'9');
     if(s.empty())s="_";
     cout<<" "<<s;
   }
   cout<<"\n";
 }
}
void place(U *groups,int ng,U one,U two,U three){
 const U *h[32];int n=0;
 for(int i=0;i<ng;i++)for(U s=groups[i];s;s&=s-1){
    int v=countr_zero(s);
    for(U t=s&(s-1);t;t&=t-1)h[n++]=possible[v*36+countr_zero(t)];
 }
 assert(n>=5&&n<=12);
 alignas(64) U words[NW];
 for(int i=0;i<NW;i++)words[i]=h[0][i]&h[1][i]&h[2][i]&h[3][i]&h[4][i];
 for(int j=5;j<n;j++)
   for(int i=0;i<NW;i++)words[i]&=h[j][i];
 for(int i=0;i<NW;i++)for(U m=words[i];m;m&=m-1)found(i*64+countr_zero(m),one,two,three);
}
