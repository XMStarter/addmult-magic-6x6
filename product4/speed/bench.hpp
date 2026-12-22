struct Line{int a[6];};
long long calls=0,nodes=0,leaves=0;
int S,M=240;
#include "benchsolve.hpp"
int hist[12001];
U accepted,working,totalLines,mc,mvalues;
bool check(U p,vector<Line>&v){
   ++accepted;
   static vector<int> used;
   used.clear();
   for(auto&r:v)for(int y:r.a)if(!(hist[y]++))used.push_back(y);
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
   if(two>256||v.size()>8192){
      cerr<<"limit "<<S<<" "<<p<<" "<<two<<" "<<v.size()<<endl;abort();
   }
   if(mode>=0)solve(p,v);
   return true;
}
