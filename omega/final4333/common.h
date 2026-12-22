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
constexpr int D=10;
constexpr int base[D]={19,17,15,13,11,9,7,5,3,2};
struct Cell{int len,a[4];};
struct Board{ Cell cells[36]; int high[36],h; };
struct Query{int id,rank[D],order[D];};
struct Row{int q[55];int linear[11];int r[64];};
int loc[14][6];
void init(){
 for(int i=0;i<6;i++){
   for(int j=0;j<6;j++)loc[i][j]=loc[j+6][i]=6*i+j;
   loc[12][i]=7*i;loc[13][i]=5*i+5;
 }
}
constexpr int idx(int i,int j){return i*(i+1)/2+j;}

using Table=array<array<int,10>,10>;
struct Search{
 const Board *g; const Query *o;
 Cell cells[36];int hx[6],nup,up[64];
 void setup(const Board&grid,const Query&query){
    g=&grid;o=&query;
    for(int p=0;p<36;p++){
       auto&c=cells[p];c.len=g->cells[p].len;
       for(int a=0;a<c.len;a++)c.a[a]=o->rank[g->cells[p].a[a]];
       sort(c.a,c.a+c.len);
       if(g->high[p]>=0)hx[g->high[p]]=p;
    }
 }
 void poset(){
   int above[6]{};
   for(int i=0;i<g->h;i++)for(int j=0;j<g->h;j++){
      auto&x=cells[hx[i]];auto&y=cells[hx[j]];
      if(y.len<x.len)continue;
      bool ok=true;for(int a=0;a<x.len;a++)if(y.a[a]>x.a[a])ok=false;
      if(ok)above[i]|=1<<j;
   }
   nup=0;
   for(int u=1;u<(1<<g->h);u++){
       int z=0;
       for(int k=u;k;k&=k-1)z|=above[countr_zero(unsigned(k))];
       if(z==u)up[nup++]=u;
   }
 }
 void make(Row *line){
   const int *ps=base;
   poset();

   for(int i=0;i<14;i++){
      auto &r=line[i];int mask=0;Table Q{};int v[D]{};
      for(int p:loc[i]){
         auto&c=cells[p];if(c.len>2)mask|=1<<g->high[p];
         int mult=1;for(int a=0;a<c.len;a++)mult*=ps[c.a[a]];
         r.linear[0]+=mult;
         for(int a=0;a<c.len;a++){
            int u=c.a[a];int t=mult/ps[u];
            v[u]+=t;
            for(int b=a+1;b<c.len;b++){
               int w=c.a[b];
               Q[u][w]+=t/ps[w];
            }
         }
      }
      int sum=0;
      for(int a=0;a<D;a++){sum+=v[a];r.linear[1+a]=sum;}
      for(int a=0;a<D;a++)for(int b=1;b<D;b++)Q[a][b]+=Q[a][b-1];
      for(int a=1;a<D;a++)for(int b=0;b<D;b++)Q[a][b]+=Q[a-1][b];
      for(int a=0;a<D;a++)for(int b=0;b<=a;b++){
         int h=Q[a][b]+(a==b?0:Q[b][a]);
         assert(h>=0&&h<30000);
         r.q[idx(a,b)]=h;
      }
      for(int a=0;a<nup;a++)r.r[a]=popcount(unsigned(mask&up[a]));
   }
 }
};
constexpr int R=12,K=131,N=144;
constexpr int seq[12]={1,2,3,4,5,6,7,8,9,10,12,13};
using Vec=array<long long,R>;
void readboard(istream &f,Board &g){
    int d;assert(f>>d);assert(d==10);
    g.h=0;
    for(int p=0;p<36;p++){
        string t;assert(f>>t);
        if(t=="_")t.clear();
        Cell&c=g.cells[p];c.len=t.size();assert(c.len<=4);
        for(int i=0;i<c.len;i++){c.a[i]=t[i]-'0';assert(c.a[i]>=0&&c.a[i]<10);}
        g.high[p]=c.len>2?g.h++:-1;
    }
    assert(g.h<=6);
    vector<string> names;
    for(auto&c:g.cells){
        string t;for(int i=0;i<c.len;i++)t+=char('0'+c.a[i]);sort(t.begin(),t.end());names.push_back(t);
    }
    sort(names.begin(),names.end());assert(adjacent_find(names.begin(),names.end())==names.end());
    for(auto&l:loc){
        string t;
        for(int p:l){
            auto&c=g.cells[p];for(int i=0;i<c.len;i++)t+=char('0'+c.a[i]);
        }
        sort(t.begin(),t.end());assert(t=="01234567899");
    }
}
