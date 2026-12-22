#include "grid.h"
#include <bit>
// Sums after replacing prime p_i by g_i + u_i + ... + u_10.
// Proof consists of 12 integer line weights, checked by direct expansion.
using W=long long;
constexpr int K=364;
constexpr int width[4]={1,12,78,K};
constexpr W cap=100000000000LL;
static_assert(36LL*24*cap*32*32*32<9223372036854775807LL);
alignas(64) W val[2048][368];
void precompute(){
    // The index zero denotes the constant factor, 1..11 are u_0..u_10.
    int idx[12][12][12]{},t=0;
    for(int a=0;a<12;a++)for(int b=a;b<12;b++)for(int c=b;c<12;c++)idx[a][b][c]=t++;
    assert(t==K);
    constexpr int g[]={21,19,17,15,13,11,9,7,5,3,2};
    for(unsigned m=0;m<2048;m++){
        int n=popcount(m);
        if(n>3)continue;
        int rank[3]={};int k=0;
        for(int i=0;i<11;i++)if(m>>i&1)rank[k++]=i;
        auto expand=[&](auto &self,int j,int product,array<int,3> a)->void{
            if(j==n){
                sort(a.begin(),a.end());int h=idx[a[0]][a[1]][a[2]];
                assert(0<=h&&h<width[n]);val[m][h]+=product;
            }else{
                self(self,j+1,product*g[rank[j]],a);
                for(int l=rank[j]+1;l<=11;l++){
                    a[j]=l;self(self,j+1,product,a);
                }
            }
        };
        expand(expand,0,1,{});
    }
}
using Vec=array<W,12>;
void check(const Grid&g,const int*r,const Vec&v){
    W w[14]={};
    for(int i=0;i<12;i++){
        w[i+1+(i>=10)]=v[i];w[0]-=v[i];
    }
    alignas(64) W poly[368]={};
    for(int i=0;i<36;i++){
        int a=i/6,b=i%6;
        W z=w[a]+w[6+b]+(a==b?w[12]:0)+(a+b==5?w[13]:0);
        if(!z)continue;
        int m=0;
        for(int j:g.g[i])m|=1<<r[j];
        int n=width[g.g[i].size()];
        for(int j=0;j<n;j++)poly[j]+=z*val[m][j];
    }
    assert(poly[0]>0);W sign=0;for(int j=1;j<K;j++)sign|=poly[j];assert(sign>=0);
}
int main(int argc,char**argv){
    ios::sync_with_stdio(false);cin.tie(nullptr);precompute();assert(argc==3);
    ifstream raw(argv[1]),orders(argv[2]);assert(raw&&orders);
    vector<Grid> G;int k;
    while(raw>>k){assert(k==11);G.emplace_back();G.back().read(raw);}
    assert(!G.empty()&&raw.eof());
    Vec prev[12]{};int h=0,all=0,rest=0;
    while(orders>>k){
        int seen=0,r[11],o[11];
        for(int i=0;i<11;i++){
            int u;assert(orders>>u&&0<=u&&u<11);
            seen|=1<<u;r[u]=i;o[i]=u;
        }
        assert(seen==2047&&1<=k&&k<=G.size());
        int tag=cin.get();assert(tag>=0&&tag<=13);++all;
        if(!tag){cout<<k;for(int u:o)cout<<" "<<u;cout<<"\n";rest++;continue;}
        if(tag<13){assert(tag<=h);swap(prev[0],prev[tag-1]);}
        else{
            if(h<12)h++;
            for(int i=h-1;i>0;i--)prev[i]=prev[i-1];
            for(W&x:prev[0]){
                x=0;
                for(int j=0;;j+=7){
                    assert(j<42);int c=cin.get();assert(c!=EOF);
                    x|=W(c&127)<<j;if(c<128)break;
                }
                x=x&1?-(x+1)/2:x/2;assert(-cap<=x&&x<=cap);
            }
        }
        check(G[k-1],r,prev[0]);
    }
    assert(orders.eof()&&cin.get()==EOF);
    cerr<<"Front "<<all<<" verified "<<all-rest<<" remaining "<<rest<<" OK\n";
}
