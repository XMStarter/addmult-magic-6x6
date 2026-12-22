#include <algorithm>
#include <array>
#include <cassert>
#include <charconv>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;
using Z=__int128;
struct Grid{
   vector<int> g[36];
   vector<int> h;
   vector<int> lines[14];
   void read(istream&f){
       
       for(int i=0;i<36;i++){
           string s;
           assert(f>>s);
           if(s!="_")for(char c:s){
               int a=(c=='A'?10:c-'0');
               assert(0<=a&&a<11);
               g[i].push_back(a);
           }
           assert(g[i].size()<=3&&is_sorted(g[i].begin(),g[i].end()));
           if(g[i].size()>=3)h.push_back(i);
           int r=i/6,c=i%6;
           lines[r].push_back(i);lines[6+c].push_back(i);
           if(r==c)lines[12].push_back(i);
           if(r+c==5)lines[13].push_back(i);
       }
       assert(h.size()==6&&count_if(h.begin(),h.end(),[&](int i){return g[i].size()==4;})==0);
       sort(h.begin(),h.end(),[&](int i,int j){return g[i]<g[j];});
       for(auto&v:lines){
           int seen=0;
           for(int i:v)for(int j:g[i]){assert(!(seen>>j&1));seen|=1<<j;}
           assert(seen==2047);
       }
   }
};
