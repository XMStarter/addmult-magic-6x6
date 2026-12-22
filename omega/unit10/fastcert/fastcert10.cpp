/*
 * Independent checker for the four streams consumed by checkfilter.py.
 * Uses only integer arithmetic. The short-integer path has a proved bound,
 * with GMP for all other leaf weights or long paths. No LP machinery.
 */
#include <gmpxx.h>
#include <algorithm>
#include <array>
#include <bit>
#include <charconv>
#include <climits>
#include <cstdint>
#include <cstdio>
#include <fstream>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

using std::array;
using std::string;
using std::string_view;
using std::vector;
using U=uint64_t;
static_assert(sizeof(long)>=8);
static U boardIndex=0, orderIndex=0;
[[noreturn]] static void bad(const char *msg){throw std::runtime_error(msg);}
static inline void require(bool test,const char *msg){if(!test)bad(msg);}

struct Stream {
    std::ifstream file;
    string raw;
    explicit Stream(const char *path):file(path){
        if(!file)throw std::runtime_error(string("cannot open ")+path);
    }
    bool next(){
        if(std::getline(file,raw))return true;
        require(file.eof()&&!file.bad(),"input stream failed");
        return false;
    }
};
static inline bool white(char c){return c==' '||c=='\t'||c=='\r'||c=='\n';}
static inline bool digit(char c){return '0'<=c&&c<='9';}
struct Scan {
    const char *p,*end;
    explicit Scan(const string& s):p(s.data()),end(p+s.size()){}
    void spaces(){while(p!=end&&white(*p))++p;}
    bool done(){spaces();return p==end;}
    string_view word(){
        spaces();const char *start=p;
        while(p!=end&&!white(*p))++p;
        require(p!=start,"missing field");
        return {start,size_t(p-start)};
    }
    U natural(){
        spaces();
        if(p!=end&&*p=='+')++p;
        U result=0;
        auto cv=std::from_chars(p,end,result);
        require(cv.ec==std::errc{}&&(cv.ptr==end||white(*cv.ptr)),"invalid order number");
        p=cv.ptr;
        return result;
    }
    void expect(char c){
        spaces();require(p!=end&&*p==c,"invalid JSON structure");++p;
    }
    string_view integer(){
        spaces();const char *start=p;
        if(p!=end&&*p=='-')++p;
        require(p!=end&&digit(*p),"expected JSON integer");
        if(*p=='0')++p;
        else do{++p;}while(p!=end&&digit(*p));
        return {start,size_t(p-start)};
    }
};

struct Monomial {
    int length=0;
    int x[4]{};
};
struct Order {
    U index;
    array<int,10> rank; // inverse order, indexed by symbol
    explicit Order(const string &raw){
        Scan s(raw);index=s.natural();
        require(s.natural()==10,"expected ten symbols");
        rank.fill(-1);
        for(int i=0;i<10;i++){
            U v=s.natural();
            require(v<10&&rank[v]==-1,"expected a permutation");
            rank[v]=i;
        }
        require(s.done(),"trailing order fields");
    }
};
struct Board {
    Monomial cells[36];
    int top[6],n=0;
    void read(const string &raw){
        Scan in(raw);
        require(in.word()=="10","bad board header");
        // Each letter occupies five bits, sufficient for 24 occurrences on a line.
        U tally[14]{},expected=U(1)<<45;
        for(int i=0;i<10;i++)expected+=U(1)<<(5*i);
        int keys[36];n=0;
        for(int k=0;k<36;k++){
            string_view t=in.word();
            if(t=="_")t={};
            require(t.size()<=4,"cell longer than four");
            auto &a=cells[k];a.length=int(t.size());
            if(a.length>=3){require(n<6,"too many higher monomials");top[n++]=k;}
            U f=0;int key=0;
            for(int j=0;j<a.length;j++){
                require(digit(t[j]),"invalid board symbol");
                int d=t[j]-'0';
                f+=U(1)<<(5*d);
                int pos=j;
                while(pos&&a.x[pos-1]>d){a.x[pos]=a.x[pos-1];--pos;}
                a.x[pos]=d;
            }
            for(int j=0;j<a.length;j++)key=key*11+a.x[j]+1;
            keys[k]=key;
            int r=k/6,c=k%6;
            tally[r]+=f;tally[6+c]+=f;
            if(r==c)tally[12]+=f;
            if(r+c==5)tally[13]+=f;
        }
        require(in.done(),"trailing board fields");
        std::sort(keys,keys+36);
        require(std::adjacent_find(keys,keys+36)==keys+36,"duplicate monomial");
        for(U x:tally)require(x==expected,"incorrect line profile");
    }
};

struct PathEdge {int from,to;bool right;};
constexpr int base[10]={19,17,15,13,11,9,7,5,3,2};
// Absolute coefficient bounds after ordinary substitution, with max weight T:
// constant 36*14*19^4*T; linear 36*14*4*19^3*T; quadratic 36*14*12*19^2*T.
// Each extra split can multiply those latter two bounds by 2 and 4 respectively.
constexpr int limit=1000000, depthLimit=10;
static_assert(36LL*14*19*19*19*19*limit<LONG_MAX);
static_assert(36LL*14*4*19*19*19*limit*(1LL<<depthLimit)<LONG_MAX);
static_assert(36LL*14*12*19*19*limit*(1LL<<(2*depthLimit))<LONG_MAX);
struct Certificate {
    const Board &board;
    Monomial ranked[36];
    unsigned upper[6]{}; // bits forced by one selected monomial
    explicit Certificate(const Board& b,const Order& o):board(b){
        for(int k=0;k<36;k++){
            auto &v=ranked[k];const auto &a=b.cells[k];v.length=a.length;
            for(int j=0;j<v.length;j++){
                int x=o.rank[a.x[j]],p=j;
                while(p&&v.x[p-1]>x){v.x[p]=v.x[p-1];--p;}
                v.x[p]=x;
            }
        }
        for(int i=0;i<b.n;i++)for(int j=0;j<b.n;j++){
            auto &a=ranked[b.top[i]],&v=ranked[b.top[j]];
            if(v.length<a.length)continue;
            int k=0;while(k<a.length&&v.x[k]<=a.x[k])++k;
            if(k==a.length)upper[i]|=1u<<j;
        }
    }

    template<class Z>
    void leaf(const array<Z,12> &coef,const vector<PathEdge>& path)const{
        Z w[14]{},weight[36]{};
        // Lines 0 and 11 are respectively the negative sum and the zero reference.
        for(int i=0;i<12;i++){
            w[i+1+(i>=10)]=coef[i];
            w[0]-=coef[i];
        }
        for(int k=0;k<36;k++){
            int r=k/6,c=k%6;
            weight[k]=w[r]+w[6+c];
            if(r==c)weight[k]+=w[12];
            if(r+c==5)weight[k]+=w[13];
        }
        // Every upper set is among these at most 64 masks. Compute the unions
        // incrementally and check precisely the masks which are closed.
        unsigned closure[64]{};
        for(unsigned bits=1;bits<(1u<<board.n);bits++){
            unsigned lower=bits&(bits-1);
            closure[bits]=closure[lower]|upper[std::countr_zero(bits)];
            if(closure[bits]!=bits)continue;
            Z sum{};
            for(unsigned u=bits;u;u&=u-1)
                sum+=weight[board.top[std::countr_zero(u)]];
            require(sum>=0,"negative upper set");
        }
        Z constant{},linear[10]{},matrix[10][10]{};
        for(int k=0;k<36;k++){
            const Z &z=weight[k];
            if(z==0)continue;
            const auto &m=ranked[k];
            int value=1;
            for(int i=0;i<m.length;i++)value*=base[m.x[i]];
            constant+=z*value;
            for(int i=0;i<m.length;i++){
                int r=m.x[i];
                int once=value/base[r];
                linear[r]+=z*once;
                for(int j=0;j<i;j++){
                    int s=m.x[j],twice=once/base[s];
                    matrix[r][s]+=z*twice;
                    matrix[s][r]+=z*twice;
                }
            }
        }
        require(constant>0,"constant is not positive");
        // The quadratic part is y^T M y / 2.
        // Both repeated occurrences and unequal ranks are handled by symmetry.
        // The ordinary substitution produces the two-dimensional prefix sums of M.
        for(int j=1;j<10;j++)linear[j]+=linear[j-1];
        for(auto &r:matrix)for(int j=1;j<10;j++)r[j]+=r[j-1];
        for(int i=1;i<10;i++)for(int j=0;j<10;j++)matrix[i][j]+=matrix[i-1][j];
        for(auto e:path){
            int i=e.from,j=e.to;
            linear[j]+=linear[i];
            matrix[j][j]+=matrix[i][i];
            matrix[j][j]+=matrix[i][j];
            matrix[j][j]+=matrix[i][j];
            for(int k=0;k<10;k++)if(k!=j){
                matrix[j][k]+=matrix[i][k];
                matrix[k][j]=matrix[j][k];
            }
        }
        for(auto &x:linear)require(x>=0,"negative linear term");
        for(int i=0;i<10;i++)for(int j=0;j<=i;j++)
            require(matrix[i][j]>=0,"negative quadratic term");
    }

    // Only signed integer tokens reach this point. Avoid fixed-width parsing of
    // large numbers until we know the short path is safe.
    static bool small(string_view s,long& value){
        if(s.size()>8)return false;
        auto out=std::from_chars(s.data(),s.data()+s.size(),value);
        return out.ec==std::errc{}&&out.ptr==s.data()+s.size()&&value>=-limit&&value<=limit;
    }
    static int index(string_view token){
        long x;
        require(small(token,x)&&0<=x&&x<10,"invalid split index");
        return int(x);
    }
    bool tree(Scan &s)const{
        vector<PathEdge> path;
        bool split=false;
        for(;;){
            s.expect('[');
            array<string_view,12> t;
            t[0]=s.integer();s.expect(',');t[1]=s.integer();s.expect(',');
            s.spaces();
            if(s.p!=s.end&&*s.p=='['){
                int i=index(t[0]),j=index(t[1]);
                require(i!=j,"identical split axes");
                path.push_back({i,j,false});
                split=true;
                continue;
            }
            for(int i=2;i<12;i++){
                if(i!=2)s.expect(',');
                t[i]=s.integer();
            }
            s.expect(']');
            array<long,12> a;
#ifdef FASTCERT_GMP_ONLY
            bool fits=false;
#else
            bool fits=path.size()<=depthLimit;
#endif
            for(int i=0;fits&&i<12;i++)fits=small(t[i],a[i]);
            if(fits)leaf(a,path);
            else{
                array<mpz_class,12> big;
                for(int i=0;i<12;i++)require(big[i].set_str(string(t[i]),10)==0,"big integer failed");
                leaf(big,path);
            }
            while(!path.empty()&&path.back().right){
                s.expect(']');path.pop_back();
            }
            if(path.empty())break;
            s.expect(',');
            auto &last=path.back();std::swap(last.from,last.to);last.right=true;
        }
        require(s.done(),"trailing JSON data");
        return split;
    }
};

int main(int argc,char**argv){
    if(argc!=5){std::fprintf(stderr,"usage: %s boards orders certificates left\n",argv[0]);return 2;}
    try{
        Stream g(argv[1]),o(argv[2]),p(argv[3]),l(argv[4]);
        Board board;
        U left=0,split=0;
        while(o.next()){
            ++orderIndex;
            Order item(o.raw);
            require(item.index>=1&&item.index>=boardIndex,"decreasing board index");
            while(boardIndex<item.index){
                ++boardIndex;
                require(g.next(),"missing board");board.read(g.raw);
            }
            require(p.next(),"missing certificate");
            Scan s(p.raw);s.spaces();
            if(s.end-s.p>=4&&string_view(s.p,4)=="null"){
                s.p+=4;require(s.done(),"trailing JSON after null");
                require(l.next(),"missing unresolved order");
                Order row(l.raw);
                require(row.index==item.index&&row.rank==item.rank,"unresolved order mismatch");
                ++left;
            }else if(Certificate(board,item).tree(s))++split;
        }
        require(!p.next(),"extra certificate");
        require(!l.next(),"extra unresolved order");
        while(g.next()){++boardIndex;board.read(g.raw);}
        std::printf("boards=%lu orders=%lu direct=%lu split=%lu left=%lu OK\n",
            boardIndex,orderIndex,orderIndex-left-split,split,left);
        return 0;
    }catch(const std::exception& e){
        std::fprintf(stderr,"ERROR board=%lu order=%lu: %s\n",boardIndex,orderIndex,e.what());
        return 1;
    }
}
