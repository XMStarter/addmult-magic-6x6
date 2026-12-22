struct Option{int gap;array<int,4> y;};
vector<Option> options[5];
U token[36];
constexpr U UNIT=0x11111111111111ULL,GOAL=3*UNIT;
void init(){
 for(int c=1;c<=4;c++){
   array<int,4> y={0,1,2,3};
   do{
     if(!is_sorted(y.begin()+c,y.end()))continue;
     int g=accumulate(y.begin(),y.begin()+c,0)-c*(c-1)/2;
     options[c].push_back({g,y});
   }while(next_permutation(y.begin(),y.end()));
   sort(options[c].begin(),options[c].end(),[](const Option&a,const Option&b){
      return tie(a.gap,a.y)<tie(b.gap,b.y);
   });
 }
 for(int i=0;i<36;i++){
   auto setbit=[&](int j){token[i]|=1ull<<(4*j);};
   setbit(i/6);setbit(6+i%6);
   if(i/6==i%6)setbit(12);
   if(i/6+i%6==5)setbit(13);
 }
}
struct Block{
 int c,pos[4],sel;
 U add[24];
};
Block blocks[36];
int nb;
long long visits,outputs;
U highbound[37];
void output(){
  outputs++;
  int e[36]{};
  for(int j=0;j<nb;j++){
    auto &b=blocks[j];auto&o=options[b.c][b.sel];
    for(int k=0;k<b.c;k++)e[b.pos[k]]=o.y[k];
  }
  for(int j=0;j<36;j++){
    string s(e[j],'a');
    for(int k=0;k<8;k++)if(mono[T[k]]>>j&1)s+='1'+k;
    if(s.empty())s="-";
    if(j)cout<<' ';cout<<s;
  }
  cout<<'\n';
}
void solve(int d,int slack,U amount){
   visits++;
   if(!slack&&(d==nb||blocks[d].c==1)){
     if(amount==GOAL){
       for(int j=d;j<nb;j++)blocks[j].sel=0;
       output();
     }
     return;
   }
   if(d==nb)return;
   if((highbound[d]+slack*UNIT-(GOAL-amount))&(8*UNIT))return;
   Block&b=blocks[d];
   const auto&opts=options[b.c];
   int n=opts.size();
   for(int i=0;i<n;i++){
     if(opts[i].gap>slack)break;
     U v=amount+b.add[i];
     if(v&(12*UNIT))continue;
     b.sel=i;
     solve(d+1,slack-opts[i].gap,v);
   }
}
void run(int slack){
  U cell[256]{};
  for(int j=0;j<36;j++){
    int q=0;for(int a=0;a<8;a++)q|=((mono[T[a]]>>j)&1)<<a;
    cell[q]|=1ull<<j;
  }
  nb=0;int left=18;
  for(U x:cell)if(x){
     auto& b=blocks[nb++];b.c=0;
     for(U m=x;m;m&=m-1){assert(b.c<4);b.pos[b.c++]=countr_zero(m);}
     left-=b.c*(b.c-1)/2;
  }
  assert(left==slack);
  stable_sort(blocks,blocks+nb,[](const Block&a,const Block&b){return a.c>b.c;});
  int bound[14]{};
  for(int j=nb-1;j>=0;j--){
     Block&b=blocks[j];
     for(int k=0;k<b.c;k++){
        U z=token[b.pos[k]];
        while(z){bound[countr_zero(z)/4]+=b.c-1;z&=z-1;}
     }
     U cap=0;
     for(int i=0;i<14;i++)cap|=U(min(3,bound[i]))<<(4*i);
     highbound[j]=cap;
     int i=0;
     for(const auto&o:options[b.c]){
        U z=0;
        for(int k=0;k<b.c;k++)z+=token[b.pos[k]]*o.y[k];
        b.add[i++]=z;
     }
  }
  solve(0,slack,0);
}
