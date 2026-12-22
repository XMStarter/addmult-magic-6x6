struct Line{int a[6];};
long long calls=0,nodes=0,leaves=0;
int S,M=240;
#include "solve.hpp"
namespace extended{
#include "extra.hpp"
}
int hist[23901];
U accepted,working,totalLines,mc,mvalues;
bool check(Groups&g,int target,U p,int xmax,const vector<unsigned>&list){

   ++accepted;
   S=target;
   static vector<Line> v;
   v.clear();
   static vector<int> used;
   used.clear();
   for(int id:list){
      auto &k=g.pool[id];
      int x=S-k.t;
      if(x>xmax)continue;
      for(int i=k.off;i<k.end;i++){
         auto &r=g.lines[i];
         if(r.e>=x)continue;
         v.push_back({r.a,r.b,r.c,r.d,r.e,x});
         for(int y:v.back().a)if(!(hist[y]++))used.push_back(y);
      }
   }
   bool done=v.size()<14||used.size()<36;
   if(!done){
      for(;;){
         int j=0;
         for(int i=0;i<int(v.size());i++){
            auto &a=v[i].a;
            if(hist[a[0]]<2||hist[a[1]]<2||hist[a[2]]<2||hist[a[3]]<2||hist[a[4]]<2||hist[a[5]]<2){
                for(int y:a)hist[y]--;
            }else v[j++]=v[i];
         }
         if(j<14){done=true;break;}
         if(j==int(v.size()))break;
         v.resize(j);
      }
   }
   int two=0,three=0;
   for(int y:used){two+=hist[y]>=2;three+=hist[y]>=3;hist[y]=0;}
   if(done||two<36||three<12)return false;
   ++working;totalLines+=v.size();mc=max(mc,U(v.size()));mvalues=max(mvalues,U(two));
   if(two>512||v.size()>8192){
      cerr<<"limit "<<S<<" "<<p<<" "<<two<<" "<<v.size()<<endl;abort();
   }
   if(two>256)extended::solve(p,v);else solve(p,v);
   return true;
}
