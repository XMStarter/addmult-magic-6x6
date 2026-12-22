#include <set>
#include <map>
struct Shift{
    int tr[11][1001];
    using Word=array<int,5>;
    void init(){
        map<Word,int> terms;
        // Traversing the positions in reverse order guarantees that all words
        // with leading zero places come first.
        for(int h=0;h<11;h++)for(int l=h;l<11;l++)for(int k=l;k<11;k++)
          for(int j=k;j<11;j++)for(int i=j;i<11;i++){
             int p=terms.size();
             terms.emplace(Word{i,j,k,l,h},p);
          }
        assert(terms.size()==3003);
        for(auto&[m,x]:terms)if(x<1001){
            assert(!m[4]);
            for(int j=0;j<11;j++){
                Word v=m;v[4]=j;sort(v.begin(),v.end(),greater<int>());
                tr[j][x]=terms.at(v);
            }
        }
    }
    void fill(Board&g,Query&o,int E[3003][132]){
        using V=array<int,1001>;
        V lines[14]{};
        constexpr int count[5]={1,11,66,286,1001};
        for(int i=0;i<14;i++)for(int p:loc[i]){
            auto&x=g.cells[p];
            V w{};w[0]=1;
            for(int b=0;b<x.len;b++){
               int r=o.rank[x.a[b]];
               V t{};
               for(int e=0;e<count[b];e++)if(w[e]){
                    t[e]+=w[e]*base[r];
                    for(int j=r+1;j<=10;j++)t[tr[j][e]]+=w[e];
               }
               w=t;
            }
            for(int e=0;e<count[x.len];e++)lines[i][e]+=w[e];
        }
        memset(E,0,3003*132*sizeof(int));
        for(int a=0;a<12;a++)for(int c=0;c<1001;c++)
           for(int j=0;j<11;j++)E[tr[j][c]][12*j+a]=lines[seq[a]][c]-lines[0][c];
    }
};
Shift full;
