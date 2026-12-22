#include "base.h"
#include <fstream>
#include <map>
using namespace std;
int main(){
  ios::sync_with_stdio(false);cin.tie(nullptr);
  ofstream peak("peak"),h3("h3");
  map<array<int,3>,int> counts;
  int n,total=0;
  while(cin>>n){
     assert(n==10);
     string x[36],s[14];
     set<string> names;
     int k=0,h=0,p=0;
     for(int i=0;i<36;i++){
       cin>>x[i];assert(cin);
       names.insert(x[i]);
       if(x[i]=="_")continue;
       int d=x[i].size();h+=max(d-2,0);k+=d>2;p=max(p,d);
       s[i/6]+=x[i];s[6+i%6]+=x[i];
       if(i%7==0)s[12]+=x[i];
       if(i%6+i/6==5)s[13]+=x[i];
     }
     assert(names.size()==36&&p<=5);
     for(auto&t:s){sort(t.begin(),t.end());assert(t=="01234567899");}
     counts[{h,k,p}]++;total++;
     auto dump=[&](ofstream &f){
       f<<n;for(auto&t:x)f<<' '<<t;f<<'\n';
     };
     if(p==5)dump(peak);
     if(h==3)dump(h3);
  }
  for(auto [keys,count]:counts){
    for(auto i:keys)cout<<i<<' ';cout<<count<<'\n';
  }
  cout<<"all "<<total<<"\n";
}
