#include <cstring>
#include <algorithm>
#include <array>
#include <bit>
#include <cassert>
#include <cstdint>
#include <ctime>
#include <fstream>
#include <iostream>
#include <numeric>
#include <string>
#include <vector>
#include <functional>
#include <sstream>
#include <cmath>
using namespace std;
constexpr int D=11;
constexpr int base[D]={21,19,17,15,13,11,9,7,5,3,2};
struct Cell{int len,a[4];};
struct Board{ Cell cells[36]; int high[36],h; };
struct Query{int id,rank[D],order[D];};
struct Row{int q[66];int linear[12];int r[128];};
int loc[14][6];
void init(){
 for(int i=0;i<6;i++){
   for(int j=0;j<6;j++)loc[i][j]=loc[j+6][i]=6*i+j;
   loc[12][i]=7*i;loc[13][i]=5*i+5;
 }
}
constexpr int seq[12]={1,2,3,4,5,6,7,8,9,10,12,13};
void readboard(istream &f,Board &g){
    int d;assert(f>>d);assert(d==11);
    g.h=0;
    for(int p=0;p<36;p++){
        string t;assert(f>>t);
        if(t=="_")t.clear();
        Cell&c=g.cells[p];c.len=t.size();assert(c.len<=4);
        for(int i=0;i<c.len;i++){c.a[i]=(t[i]=='A'?10:t[i]-'0');assert(c.a[i]>=0&&c.a[i]<11);}
        g.high[p]=c.len>2?g.h++:-1;
    }
    assert(g.h<=7);
    vector<string> names;
    for(auto&c:g.cells){
        string t;for(int i=0;i<c.len;i++)t+=(c.a[i]==10?'A':char('0'+c.a[i]));sort(t.begin(),t.end());names.push_back(t);
    }
    sort(names.begin(),names.end());assert(adjacent_find(names.begin(),names.end())==names.end());
    for(auto&l:loc){
        string t;
        for(int p:l){
            auto&c=g.cells[p];for(int i=0;i<c.len;i++)t+=(c.a[i]==10?'A':char('0'+c.a[i]));
        }
        sort(t.begin(),t.end());assert(t=="0123456789A");
    }
}
