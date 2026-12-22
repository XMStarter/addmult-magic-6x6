#define main previous_main
#include "enumer.cpp"
#undef main
using T=array<unsigned,3>;
struct Item{int type;unsigned bit;};
vector<array<array<Item,32>,3>>actions;
void setup(){
 init();
 array<int,3> p={0,1,2};
 do{
   for(int a=0;a<32;a++){
      array<array<Item,32>,3> w;
      auto move=[&](int i){
         int k=min(i,5-i);
         return ((i>2)^bool(a>>k&1))?5-p[k]:p[k];
      };
      for(int i=0;i<3;i++)for(int j=0;j<32;j++){
         u m=0;
         for(int h:masks[i][j].c){
            int x=move(h/6),y=move(h%6);
            if(a&8)swap(x,y);
            if(a&16)y=5-y;
            m|=1ull<<(6*x+y);
         }
         int b=0;
         while(b<32&&masks[p[i]][b].m!=m)b++;
         assert(b<32);
         w[i][j]={p[i],1u<<b};
      }
      actions.push_back(w);
   }
 }while(next_permutation(p.begin(),p.end()));
 assert(actions.size()==192);
}
int canonical(T c){
 int stab=0;
 for(auto&f:actions){
    T a{};
    for(int i=0;i<3;i++){
       for(unsigned r=c[i];r;r&=r-1){
         auto k=f[i][__builtin_ctz(r)];a[k.type]|=k.bit;
       }
    }
    bool sorted=__builtin_popcount(a[0])<=__builtin_popcount(a[1])&&__builtin_popcount(a[1])<=__builtin_popcount(a[2]);
    if(sorted&&a<c)return 0;
    stab+=a==c;
 }
 assert(stab&&192%stab==0);
 return 192/stab;
}
map<string,array<int,4>>stats;
int main(){
 setup();
 T t;long long all=0,k=0;string alpha="0123456789A";
 string corners="000";
 while(cin>>t[0]>>t[1]>>t[2]){
   int wt=canonical(t);
   if(!wt)continue;
   array<string,36> cells{};
   int z=0;
   for(int i=0;i<3;i++){
      corners[i]='0'+__builtin_popcount(t[i]);
      for(unsigned r=t[i];r;r&=r-1){
         for(int c:masks[i][__builtin_ctz(r)].c)cells[c]+=alpha[z];z++;
      }
   }
   assert(z==11);
   array<string,36> tmp=cells;sort(tmp.begin(),tmp.end());
   assert(unique(tmp.begin(),tmp.end())==tmp.end());
   string prof;int e=0;
   for(auto&a:cells){if(a.empty())e++;if(a.size()>2)prof+='0'+a.size();}
   if(prof.empty())prof="-";
   sort(prof.rbegin(),prof.rend());
   k++;all+=wt;stats[prof][2*e]++;stats[prof][2*e+1]+=wt;
   cout<<prof<<" "<<corners<<" "<<e<<" "<<wt;
   for(auto&a:cells)cout<<" "<<(a.size()?a:"_");cout<<"\n";
 }
 for(auto &[a,b]:stats)cerr<<a<<" "<<b[0]<<" "<<b[1]<<" "<<b[2]<<" "<<b[3]<<"\n";
 cerr<<"Total "<<k<<" "<<all<<" CPU "<<clock()*1e-6<<endl;
}
