#include "grid.h"
#include <gmpxx.h>
#include <map>
using Tup=array<int,5>;
vector<Tup> mono;
map<Tup,int> ids;
int products[12][1365];
struct Data{vector<pair<int,int>> poly;};
Data table[4][2048];
void gen(int k,int a,Tup q){
    if(k==5){int t=mono.size();ids[q]=t;mono.push_back(q);return;}
    for(int j=a;j<=11;j++){q[k]=j;gen(k+1,j,q);}
}
vector<pair<int,int>> trans[11][11][364];
void init(){
    gen(0,0,{});
    assert(mono.size()==4368);
    for(int k=0;k<12;k++)for(int t=0;t<1365;t++){
        auto q=mono[t];assert(!q[0]);q[0]=k;sort(q.begin(),q.end());products[k][t]=ids.at(q);
    }
    for(int x=0;x<11;x++)for(int y=0;y<11;y++)if(x!=y){
        for(int j=0;j<364;j++){
            auto q=mono[j];
            int h=count(q.begin(),q.end(),x+1);assert(h<=3);
            // (u_x + u_y)^h, h<=3.
            for(int k=0;k<=h;k++){
                if(k){*find(q.begin(),q.end(),x+1)=y+1;sort(q.begin(),q.end());}
                int t=ids.at(q);assert(t<364);
                int b=(k==0||k==h)?1:h;
                trans[x][y][j].push_back({t,b});
            }
        }
    }
}
const auto& expansion(int mode,int mask){
    auto&r=table[mode][mask].poly;
    if(r.empty()){
        int h=mode==0||mode==3?11:10;
        map<int,int> z={{0,1}};
        for(int i=0;i<11;i++)if(mask>>i&1){
            int p=(mode<2?(i==10?2:21-2*i):mode==2?23-2*i:25-2*i);
            map<int,int> w;
            for(auto [t,c]:z){
                w[t]+=p*c;
                for(int j=i+1;j<=h;j++)w[products[j][t]]+=c;
            }
            z=move(w);
        }
        for(auto a:z)r.push_back(a);
    }
    return r;
}
using Row=array<Z,36>;
struct Parse{
    const char*p,*end;
    const Grid&g;
    const int*rank;
    Parse(const string&s,const Grid&G,const int*r):p(s.data()),end(s.data()+s.size()),g(G),rank(r){}
    void need(char c){assert(p<end&&*p==c);++p;}
    Z number(){
        long long a;auto t=from_chars(p,end,a);
        assert(t.ec==errc()&&t.ptr>p&&-10000000000000000LL<=a&&a<=10000000000000000LL);
        p=t.ptr;return a;
    }
    Row line(){
        need('[');Row r{};Z s=0;
        for(int k=0;k<14;k++){
            if(k)need(',');
            auto c=number();s+=c;
            for(int i:g.lines[k])r[i]+=c;
        }
        need(']');assert(!s);return r;
    }
    void shifted(int mode,bool affine){
        Row a{},b{};int k=0;
        if(affine){
            need('[');Z v=number();assert(v>=1&&v<=11);k=int(v);
            need(',');a=line();need(',');b=line();need(']');
        }else a=line();
        Z poly[4368]={};
        for(int i=0;i<36;i++)if(a[i]||b[i]){
            int m=0;
            for(int t:g.g[i])m|=1<<rank[t];
            for(auto [j,c]:expansion(mode,m)){
               poly[j]+=a[i]*c;poly[products[k][j]]+=b[i]*c;
            }
        }
        assert(poly[0]>0);for(auto t:poly)assert(t>=0);
    }
    void linear(){
        Z poly[364]={};bool positive=false;
        need('[');
        for(int i=0;i<11;i++){
            if(i)need(',');
            auto a=line(); Z b[11][11]={};
            for(int h:g.h){assert(a[h]>=0);positive|=a[h]>0;}
            for(int h=0;h<36;h++)for(int u:g.g[h])for(int v:g.g[h])if(u<v)
                b[rank[u]][rank[v]]+=a[h];
            for(int j=0;j<11;j++)for(int t=1;t<11;t++)b[j][t]+=b[j][t-1];
            for(int j=1;j<11;j++)for(int t=0;t<11;t++)b[j][t]+=b[j-1][t];
            for(int j=0;j<11;j++)for(int t=0;t<11;t++)if(b[j][t]){
                int m=products[1+i][products[1+j][products[1+t][0]]];
                assert(m<364);poly[m]+=b[j][t];
            }
        }
        need(']');
        for(auto t:poly){assert(t>=0);positive|=t>0;}
        assert(positive);
    }
    template<typename Integer>
    array<Integer,36> smallrow(){
        need('[');array<Integer,36> v{};Integer h[14]{};
        for(int i=1;i<=13;i++)if(i!=11){
            if(i!=1)need(',');
            bool neg=p<end&&*p=='-';
            if(neg)p++;
            assert(p<end&&'0'<=*p&&*p<='9');
            while(p<end&&'0'<=*p&&*p<='9'){
                h[i]*=10;h[i]+=int(*p++-'0');
            }
            if(neg)h[i]=-h[i];
            h[0]-=h[i];
        }
        need(']');
        for(int i=0;i<14;i++)for(int k:g.lines[i])v[k]+=h[i];
        return v;
    }
    template<typename Integer>
    void full(){
        int m[36]={};
        for(int i=0;i<36;i++)for(int u:g.g[i])m[i]|=1<<rank[u];
        Integer poly[1365]{};
        need('[');
        for(int k=0;k<12;k++){
            if(k)need(',');
            auto a=smallrow<Integer>();
            for(int i=0;i<36;i++)if(a[i]!=0){
                for(auto [j,c]:expansion(0,m[i])){
                    int dest=products[k][j];assert(dest<1365);
                    poly[dest]+=a[i]*c;
                }
            }
        }
        need(']');
        assert(poly[0]>0);for(auto&t:poly)assert(t>=0);
    }
    template<typename Integer>
    void cut(){
        need('[');Z x=number(),y;
        need(',');y=number();
        assert(x>=0&&x<=10&&y>=0&&y<=10&&x!=y);
        for(int part=0;part<2;part++){
            need(',');
            auto a=smallrow<Integer>();
            Integer poly[364]{};
            for(int i=0;i<36;i++)if(a[i]!=0){
                int m=0;for(int u:g.g[i])m|=1<<rank[u];
                for(auto [j,c]:expansion(0,m))
                    for(auto [dest,b]:trans[x][y][j])poly[dest]+=a[i]*(b*c);
            }
            assert(poly[0]>0);for(auto&t:poly)assert(t>=0);
            swap(x,y);
        }
        need(']');
    }
    int check(){
        need('[');Z mode=number();need(',');assert(mode>=1&&mode<=7);
        if(mode>=6){
            int span=0;bool small=true;
            for(const char*s=p;s!=end;s++){
                if(*s>='0'&&*s<='9'){if(++span>25)small=false;}else span=0;
            }
            if(mode==6){if(small)cut<Z>();else cut<mpz_class>();}
            if(mode==7){if(small)full<Z>();else full<mpz_class>();}
        }
        else if(mode==3)linear();
        else if(mode==1)shifted(0,false);
        else if(mode==2)for(int t=1;t<=3;t++){if(t>1)need(',');shifted(t,false);}
        else assert(false);
        need(']');assert(p==end);return int(mode);
    }
};
int main(int argc,char**argv){
    ios::sync_with_stdio(false);cin.tie(nullptr);init();
    ifstream input(argv[1]),ords(argv[2]);
    int j,r=0,n=0,a[8]={};
    vector<Grid> G;
    while(input>>j){assert(j==11);G.emplace_back();G.back().read(input);}
    string s;
    while(ords>>j){
        n++;
        int rank[11],o[11],seen=0;
        for(int i=0;i<11;i++){
            int x;assert(ords>>x&&0<=x&&x<11);
            o[i]=x;rank[x]=i;seen|=1<<x;
        }
        assert(seen==2047&&cin>>s);
        if(s=="null"){
            cout<<j;for(int x:o)cout<<" "<<x;cout<<"\n";r++;
        }else a[Parse(s,G.at(j-1),rank).check()]++;
    }
    assert(!(cin>>s));
    cerr<<n<<" checked "<<n-r<<" solved ";
    for(int i=1;i<=7;i++)cerr<<a[i]<<" ";
    cerr<<"remaining "<<r<<" OK\n";
}
