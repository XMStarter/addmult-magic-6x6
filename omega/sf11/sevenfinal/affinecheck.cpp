// Additional fast check of the ordinary affine certificates.
// Unusual forms and very large weights are passed on to extra.py unchanged.
#define main filter_check
#include "cert.cpp"
#undef main
#include <iostream>
#include <map>
#include <tuple>

namespace fullcheck {
using I=__int128;
using Term=std::array<int,4>;
std::map<Term,int> index;
int product[12][364];
using Poly=std::vector<std::pair<int,int>>;
Poly expansion[2048];
void init(){
    int n=0;
    for(int a=0;a<12;a++)for(int b=a;b<12;b++)for(int c=b;c<12;c++)for(int d=c;d<12;d++)
        index[{a,b,c,d}]=n++;
    require(n==1365,"term count");
    for(auto [term,id]:index)if(!term[0]){
        for(int j=0;j<12;j++){
            Term v=term;v[0]=j;
            std::sort(v.begin(),v.end());
            product[j][id]=index.at(v);
        }
    }
    expansion[0].push_back({0,1});
    for(int m=1;m<2048;m++){
        if(std::popcount(unsigned(m))>3)continue;
        int x=std::countr_zero(unsigned(m));
        int a[364]{};
        for(auto [i,z]:expansion[m&(m-1)]){
            require(i<78,"previous degree > 2");
            a[i]+=base[x]*z;
            for(int j=x+1;j<12;j++)a[product[j][i]]+=z;
        }
        for(int i=0;i<364;i++)if(a[i]){
            require(a[i]>0&&a[i]<=9261,"polynomial size");
            expansion[m].push_back({i,a[i]});
        }
    }
}
// 30 decimal digits in every weight. The absolute value of the weight of a cell is < 14·10^30.
// Up to 36·12 contributions to any coefficient, each ≤ 9261·14·10^30.
// The absolute value of their sum is < 5.61·10^37 < 2^127.
bool parse(string_view t,I&n){
    bool neg=t[0]=='-';t.remove_prefix(neg);
    if(t.size()>30)return false;
    n=0;for(char c:t)n=n*10+(c-'0');
    if(neg)n=-n;
    return true;
}
bool verify(const Board&grid,const Order&order,Scan&s){
    I total[1365]{};
    unsigned touched=0;
    int mask[36]{};
    for(int i=0;i<36;i++){
        auto &c=grid.cells[i];require(c.length<=3,"cell of degree>3");
        for(int j=0;j<c.length;j++)mask[i]|=1<<order.rank[c.x[j]];
        require(int(std::popcount(unsigned(mask[i])))==c.length,"powers in cell");
    }
    s.expect('[');s.spaces();
    if(s.p<s.end&&*s.p=='"')return false;
    for(;;){
        s.expect('[');
        I h;
        require(parse(s.integer(),h)&&0<=h&&h<12,"multiplier index");
        int a=int(h);
        require(!(touched>>a&1),"repeated index");
        touched|=1u<<a;
        I v[14]{};
        for(int j=1;j<14;j++)if(j!=11){
            s.expect(',');
            if(!parse(s.integer(),v[j]))return false;
            v[0]-=v[j];
        }
        s.expect(']');
        for(int i=0;i<36;i++){
            int r=i/6,c=i%6;
            I z=v[r]+v[6+c];
            if(r==c)z+=v[12];
            if(r+c==5)z+=v[13];
            if(z)for(auto [j,k]:expansion[mask[i]])total[product[a][j]]+=z*k;
        }
        s.spaces();
        if(s.p<s.end&&*s.p==']')break;
        s.expect(',');
    }
    s.expect(']');
    require(s.done(),"trailing data");
    require(total[0]>0,"constant not positive");
    for(auto &z:total)require(z>=0,"negative coefficient");
    return true;
}
int run(int argc,char**argv){
    require(argc==5,"affinecheck grids left trial extra");
    init();
    Stream g(argv[1]),o(argv[2]),p(argv[3]);
    std::ofstream extra(argv[4]);extra.exceptions(std::ios::badbit|std::ios::failbit);
    Board grid;
    U other=0;
    while(o.next()){
        ++orderIndex;
        Order item(o.raw);
        require(item.index>=1&&item.index>=boardIndex,"decreasing board index");
        while(boardIndex<item.index){
            ++boardIndex;
            require(g.next(),"missing board");grid.read(g.raw);
        }
        require(p.next(),"missing certificate");
        Scan s(p.raw);
        require(s.natural()==orderIndex,"bad proof index");
        if(!verify(grid,item,s)){
            ++other;
            extra<<p.raw<<'\n';
        }
    }
    extra.close();
    require(!p.next(),"extra certificate");
    while(g.next()){++boardIndex;grid.read(g.raw);}
    std::cout<<"grids="<<boardIndex<<" orders="<<orderIndex<<" direct="<<orderIndex-other<<" extra="<<other<<"\n";
    return 0;
}
}
int main(int argc,char**argv){
    try{return fullcheck::run(argc,argv);}
    catch(const std::exception&e){
        std::cerr<<"ERROR board="<<boardIndex<<" order="<<orderIndex<<" "<<e.what()<<"\n";
        return 2;
    }
}
