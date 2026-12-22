#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <sstream>
#include <array>
#include <bitset>
#include <vector>
#include <numeric>
#include <algorithm>
#include <map>
#include <set>
#include <cstdint>
#include <string>
using namespace std;
using Long=int64_t;
using Mask=uint64_t;
using Bits=__uint128_t;
using I128=__int128_t;
struct Unknown{int reason;};
constexpr int N=11,C=11,MAXD=12;
constexpr int MAXR=320;
constexpr int RMAX=(1<<24);
constexpr Long AMAX=Long(1)<<56;
using Vec=array<int,MAXD>;
using WVec=array<Long,MAXD>;
struct Ray{Vec v;Bits m;};
using Cone=vector<Ray>;

Long dot(const Vec &a,const Vec &b){
    Long s=0;for(int i=0;i<MAXD;i++)s+=Long(a[i])*b[i];return s;
}
Long dot(const Vec &a,const WVec &b){
    Long s=0;for(int i=0;i<MAXD;i++)s+=Long(a[i])*b[i];return s;
}
Vec diff(const Vec &a,const Vec &b,int extra=0){
    Vec r;for(int i=0;i<MAXD;i++)r[i]=a[i]-b[i];r[C]+=extra;return r;
}

Cone cut(const Cone& src,const Vec& a,bool eq=false){
    if(src.empty())return {};
    int np=0,nn=0;
    int pos[MAXR],neg[MAXR];
    Long s[MAXR];
    Bits live=0;
    bool fin=false;
    for(int j=0;j<(int)src.size();j++){
        live|=src[j].m;
        s[j]=dot(a,src[j].v);
        if(s[j]>0)pos[np++]=j;
        if(s[j]<0)neg[nn++]=j;
        if(s[j]==0 && src[j].v[C])fin=true;
    }
    if(!eq&&!nn)return src;
    if(!np&&!fin)return {};
    Bits bit=(live+1)&~live;
    if(!bit)throw Unknown{4};
    Cone out;out.reserve(src.size()+8);
    for(int j=0;j<(int)src.size();j++){
        if(s[j]==0)out.push_back({src[j].v,src[j].m|bit});
        if(s[j]>0&&!eq){out.push_back(src[j]);fin|=src[j].v[C]!=0;}
    }
    for(int ip=0;ip<np;ip++)for(int in=0;in<nn;in++){
        int p=pos[ip],n=neg[in];
        auto &a=src[p],&b=src[n];
        auto common=a.m&b.m;
        bool skip=false;
        for(int j=0;j<(int)src.size();j++){
            if(j!=p && j!=n && (src[j].m&common)==common){skip=true;break;}
        }
        if(skip)continue;
        WVec v;Long g=0;
        for(int i=0;i<MAXD;i++){
            // 2^24 * (2^24 * (56+2*6+3)) * 2 < 2^56
            v[i]=s[p]*b.v[i]-s[n]*a.v[i];
            if(g!=1&&v[i])g=gcd(g,v[i]);
        }
        Vec w;
        if(!g)throw Unknown{8};
        for(int i=0;i<MAXD;i++){
            Long y=v[i]/g;
            if(y>RMAX||y<0)throw Unknown{3};
            w[i]=int(y);
        }
        fin|=w[C]!=0;
        if(out.size()>=MAXR)throw Unknown{2};
        out.push_back({w,common|bit});
    }
    return fin?move(out):Cone{};
}

bool possible(const Cone& q,const Vec& h){
    for(auto &r:q){Long d=dot(r.v,h);if(d>0||(!d&&r.v[C]))return true;}
    return false;
}
int ctz(Mask bits){return __builtin_ctzll(bits);}

struct Graph{
    int n;
    int u[64],v[64],nb[N],e[N][N];
    int m=0,mask;
    Mask ex[1<<N];
    int cx[1<<N],coef[64];
    set<Mask> ans;
    Mask bag[N];
    unsigned long long efforts=0;
    void rec(int left,int high,int mid,int num){
        if(!high||!left){
            Mask es[1<<N];int cs[1<<N];
            es[0]=0;cs[0]=0;
            for(int i=0;i<num;i++){
                Mask w=0;int t=0;
                for(Mask b=bag[i];b;b&=b-1){
                    int j=ctz(b);
                    w|=Mask(1)<<j;
                    t^=coef[j];
                }
                for(int x=0;x<(1<<i);x++)es[x|(1<<i)]=es[x]|w,cs[x|(1<<i)]=cs[x]^t;
            }
            int cap=1<<num;
            for(int y=mid;;y=(y-1)&mid){
                for(int x=0;x<cap;x++)if(cs[x]==cx[y]){
                    Mask z=es[x]|ex[y];if(z)ans.insert(z);
                }
                efforts+=cap;
                if(efforts>20000000)throw Unknown{7};
                if(!y)break;
            }
            return;
        }
        for(int layer=left;layer;layer=(layer-1)&left){
            int k=num,h=high;
            for(int b=high;b;b&=b-1){
                int j=ctz(b),near=layer&nb[j];
                if(near){
                    h^=1<<j;
                    Mask z=0;
                    for(int t=near;t;t&=t-1)z|=Mask(1)<<e[j][ctz(t)];
                    bag[k++]=z;
                }
            }
            rec(left^layer,h,mid,k);
        }
    }
    void build(){
        mask=(1<<n)-1;
        ex[0]=0;cx[0]=0;
        for(int t=1;t<=mask;t++){
            int b=t&(t-1),i=ctz(t);
            ex[t]=ex[b];cx[t]=cx[b];
            for(int f=t&nb[i];f;f&=f-1){
                int j=ctz(f),k=e[i][j];
                ex[t]|=Mask(1)<<k;
                cx[t]^=coef[k];
            }
            if(ex[t]&&!cx[t])ans.insert(ex[t]);
        }
        for(int t=1;t<=mask;t++)if(!ex[t]){
            int high=0;
            for(int b=t;b;b&=b-1)high|=nb[ctz(b)];
            rec(t,high,mask&~(t|high),0);
        }
    }
};
using Mono=vector<int>;
using Row=map<Mono,int>;
int val(Long v){return ctz(Mask(v));}

struct Mat{
    int n=0,m=0,active=0;
    vector<Vec> vec;
    vector<Long> initial,a,w;
    vector<int> p,idx,ns;
    vector<int> algebra(const WVec& x){
        for(int j=0;j<m;j++)w[j]=dot(vec[j],x);
        a=initial;
        int len=0;
        for(int i=0;i<n;i++){
            auto row=&a[i*m];
            for(int j=0;j<len;j++)if(row[p[j]])cancel(row,&a[idx[j]*m],p[j]);
            int k=-1;Long best=INT64_MAX;
            for(int j=0;j<m;j++)if(row[j]){
                auto r=w[j]+x[C]*val(row[j]);
                if(r<best)best=r,k=j;
            }
            if(k>=0)p[len]=k,idx[len++]=i;
        }
        for(int i=len-1;i>=0;i--){
            for(int j=0;j<i;j++){
                auto row=&a[idx[j]*m];
                if(row[p[i]])cancel(row,&a[idx[i]*m],p[i]);
            }
        }
        active=len;
        vector<int> bad;
        for(int i=0;i<len;i++){
            auto row=&a[idx[i]*m];
            Long low=w[p[i]]+x[C]*val(row[p[i]]);
            int count=0,z=0;
            for(int j=0;j<m;j++)if(row[j]){
                Long cur=w[j]+x[C]*val(row[j]);
                if(cur<low)throw Unknown{8};
                count+=cur==low;
                ++z;
            }
            if(count&1){bad.push_back(i);ns[i]=z;}
        }
        sort(bad.begin(),bad.end(),[&](int i,int j){return ns[i]!=ns[j]?ns[i]<ns[j]:i<j;});
        return bad;
    }
    // Return a necessary disjunction at the next binary digit, or false if
    // this digit produced no contradiction. For both raw and extended equations.
    bool next4(const Cone &q,const WVec &x,vector<Vec> &best){
        int basis[MAXD]={};bitset<160> used[MAXD];
        vector<bitset<160>> witnesses;
        for(int i=0;i<active;i++){
            Long *row=&a[idx[i]*m];
            Long low=w[p[i]]+x[C]*val(row[p[i]]);
            int b=0,y=0;
            for(int j=0;j<m;j++)if(row[j]){
                auto d=w[j]+x[C]*val(row[j])-low;
                if(d==0){
                    b+=int(Mask(row[j]/(Long(1)<<val(row[j])))&3);
                    for(int k=0;k<N;k++)if(vec[j][k]&1)y^=2<<k;
                }else if(d<2*x[C])b+=2;
            }
            if(b&1)throw Unknown{8};
            y|=(b>>1)&1;
            bitset<160> dep; dep.set(i);
            while(y>1){
                int j=31-__builtin_clz(y);
                if(!basis[j]){basis[j]=y;used[j]=dep;break;}
                y^=basis[j];dep^=used[j];
            }
            if(y==1)witnesses.push_back(dep);
        }
        if(witnesses.empty())return false;
        int cap=16;
        for(auto dep:witnesses){
            vector<Vec> opt;
            auto add=[&](const Vec& h){if(possible(q,h)&&find(opt.begin(),opt.end(),h)==opt.end())opt.push_back(h);};
            for(int i=0;i<active&&int(opt.size())<cap;i++)if(dep[i]){
                int k=p[i];
                auto row=&a[idx[i]*m];
                for(int j=0;j<m&&int(opt.size())<cap;j++)if(row[j]&&j!=k){
                    Vec h=diff(vec[j],vec[k],val(row[j])-val(row[k]));
                    Long d=dot(h,x);
                    if(d==0){add(diff(h,Vec{},-1));add(diff(Vec{},h,-1));}
                    else if(d<2*x[C]){add(diff(h,Vec{},-2));add(diff(Vec{},h));}
                    else add(diff(Vec{},h,1));
                }
            }
            if(int(opt.size())<cap){
                cap=opt.size();best=move(opt);
                if(!cap)return true;
            }
        }
        return !best.empty();
    }
    void cancel(Long *r,const Long *s,int k){
        Long g=gcd(r[k],s[k]);
        Long u=s[k]/g,v=r[k]/g;
        g=0;
        for(int j=0;j<m;j++)if(r[j]||s[j]){
            I128 t=I128(r[j])*u-I128(s[j])*v;
            if(t>AMAX||t< -AMAX)throw Unknown{5};
            r[j]=Long(t);
            if(g!=1&&r[j])g=gcd(g,r[j]);
        }
        if(g>1)for(int j=0;j<m;j++)r[j]/=g;
    }
    void build(const vector<Row>& A,int d){
        map<Mono,int> ids;
        for(int i=-1;i<d;i++)for(auto &eq:A){
            for(auto &[mon,c]:eq)if(c){
                Mono k=mon;
                if(i>=0)k.push_back(i);
                sort(k.begin(),k.end());ids[k]=0;
            }
        }
        n=(d+1)*int(A.size());m=int(ids.size());
        for(auto &[k,j]:ids){
            j=vec.size();Vec h{};
            for(int b:k)h[b]++;
            vec.push_back(h);
        }
        initial.resize(n*m);w.resize(m);ns.resize(n);p.resize(n);idx.resize(n);
        int l=0;
        for(int i=-1;i<d;i++)for(auto &eq:A){
            for(auto &[mon,c]:eq)if(c){
                Mono k=mon;
                if(i>=0)k.push_back(i);
                sort(k.begin(),k.end());initial[l*m+ids[k]]+=c;
            }
            l++;
        }
    }
};
struct Deep{
    static constexpr int Prec=5,Mod=1<<Prec;
    using Point=array<int,N>;
    Mat m;
    int n;
    vector<int> degree,support;
    vector<Mono> mon;
    int budget=320;
    bool excludes(int k,bool primitive){
        struct Term{int j,a;};
        vector<Term> rows[12];
        int table[1<<N]={};
        for(int i=0;i<m.active;i++){
            auto row=&m.a[m.idx[i]*m.m];
            int low=10000;
            for(int j=0;j<m.m;j++)if(row[j])low=min(low,k*degree[j]+val(row[j]));
            for(int j=0;j<m.m;j++)if(row[j]){
                int b=val(row[j]),d=k*degree[j]+b-low;
                if(d>=Prec)continue;
                int a=(int(Mask(row[j]/(Long(1)<<b))&(Mod-1))<<d)&(Mod-1);
                rows[i].push_back({j,a});
                if(a&1)table[support[j]]^=1<<i;
            }
        }
        int count=1<<n;
        for(int j=0;j<n;j++)for(int t=0;t<count;t++)if(t>>j&1)table[t]^=table[t^(1<<j)];
        vector<Long> power(m.m);
        for(int t=primitive?1:0;t<count;t++)if(!table[t]){
            int cols[N]={};
            for(int i=0;i<m.active;i++)for(auto [j,a]:rows[i])if(a&1){
                for(int l=0;l<int(mon[j].size());l++){
                    int mask=0;
                    for(int e=0;e<int(mon[j].size());e++)if(e!=l)mask|=1<<mon[j][e];
                    if((t&mask)==mask)cols[mon[j][l]]^=1<<i;
                }
            }
            int head[1<<12]={},next[1<<N],image[1<<N]={};
            for(int v=0;v<count;v++){
                if(v)image[v]=image[v&(v-1)]^cols[ctz(v)];
                next[v]=head[image[v]];head[image[v]]=v+1;
            }
            Point u{};
            for(int j=0;j<n;j++)u[j]=t>>j&1;
            vector<Point> now{u},later;
            for(int bit=1;bit<Prec&&!now.empty();bit++){
                later.clear();
                for(auto &r:now){
                    if(--budget<0)return false;
                    for(int j=0;j<m.m;j++){
                        Long a=1;for(int e:mon[j])a*=r[e];
                        power[j]=a;
                    }
                    int rhs=0;
                    for(int i=0;i<m.active;i++){
                        Long a=0;
                        for(auto [j,b]:rows[i])a+=b*power[j];
                        if(a&((1<<bit)-1))throw Unknown{8};
                        if(a>>bit&1)rhs|=1<<i;
                    }
                    for(int h=head[rhs];h;h=next[h-1]){
                        Point s=r;
                        for(int v=h-1;v;v&=v-1)s[ctz(v)]|=1<<bit;
                        later.push_back(s);
                        if(later.size()>96)return false;
                    }
                }
                now.swap(later);
            }
            if(!now.empty())return false;
        }
        return true;
    }
    bool check(int D,const vector<Row> &A,int nv,bool exact){
        n=nv;
        vector<Row> shifted;
        for(auto &row:A){
            Row r;
            for(auto &[mon,c]:row)if(c){
                for(int s=0;s<(1<<mon.size());s++){
                    int t=c;Mono w;
                    for(int j=0;j<(int)mon.size();j++){
                        int k=mon[j];
                        if(s>>j&1)w.push_back(k);
                        else t*=((D>>k)&1)?-2:0;
                    }
                    if(t)r[w]+=t;
                }
            }
            if(exact&&r[{}])throw Unknown{8};
            shifted.push_back(move(r));
        }
        m.build(shifted,0);
        WVec x{};x[C]=1;
        for(int i=0;i<n;i++)x[i]=64;
        m.algebra(x);
        for(auto &v:m.vec){
            Mono term;int mask=0;
            for(int i=0;i<n;i++)if(v[i]){
                mask|=1<<i;
                for(int j=0;j<v[i];j++)term.push_back(i);
            }
            mon.push_back(term);degree.push_back(term.size());support.push_back(mask);
        }
        if(!exact)return excludes(2,false);
        int threshold=2;
        for(int i=0;i<m.active;i++){
            auto row=&m.a[m.idx[i]*m.m];
            int p=m.p[i];
            for(int j=0;j<m.m;j++)if(row[j]&&degree[j]!=degree[p]){
                int d=degree[j]-degree[p],a=Prec+val(row[p])-val(row[j]);
                if(d<=0)throw Unknown{8};
                if(a>0)threshold=max(threshold,(a+d-1)/d);
            }
        }
        if(!excludes(threshold,true))return false;
        for(int k=2;k<threshold;k++)if(!excludes(k,true))return false;
        return true;
    }
};
int maxbase=2000,maxlift=4;
long long visits=0,lifts=0;
struct Solver{
    Mat M[2];Graph g{};
    int n,base,lift;
    Vec edge[64];
    vector<Row> A;
    void init(const string& s){
        istringstream is(s);string token;
        vector<string> tokens;
        while(is>>token)tokens.push_back(token);
        if(tokens.size()==37)tokens.erase(tokens.begin());
        if(tokens.size()!=36)throw Unknown{8};
        vector<Mono> cell;
        n=0;
        for(int i=0;i<36;i++){
            token=tokens[i];
            Mono m;
            if(token!="_")for(char c:token){
                int j=c=='A'?10:c-'0';
                if(j<0||j>=N)throw Unknown{8};
                m.push_back(j);n=max(n,j+1);
            }
            sort(m.begin(),m.end());
            if(m.size()>5)throw Unknown{6};
            cell.push_back(m);
        }
        if(n<10||n>11||set<Mono>(cell.begin(),cell.end()).size()!=36)throw Unknown{8};
        g.n=n;
        vector<Row> R(14);
        map<Mono,int> E;
        for(int l=0;l<14;l++){
            vector<int> freq(n);
            for(int t=0;t<6;t++){
                int k=l<6?l*6+t:l<12?6*t+l-6:l==12?7*t:5+5*t;
                auto m=cell[k];
                for(int i:m)freq[i]++;
                for(int z=1;z<(1<<m.size());z++)if(z&(z-1)){
                    Mono b;
                    for(int i=0;i<(int)m.size();i++)if(z>>i&1)b.push_back(m[i]);
                    R[l][b]++;
                    if(b.size()==2)E[b]^=1<<l;
                }
            }
            for(int i=0;i<n;i++)if(freq[i]!=1+(i==9&&n==10))throw Unknown{8};
        }
        for(int l=1;l<14;l++)if(l!=11){
            for(auto &[k,t]:R[0])R[l][k]-=t;
            A.push_back(R[l]);
        }
        for(auto &[k,b]:E){
            int j=g.m++,a=k[0],c=k[1];
            if(j>=64)throw Unknown{8};
            edge[j]={};edge[j][a]++;edge[j][c]++;
            g.u[j]=a;g.v[j]=c;
            g.nb[a]|=1<<c;g.nb[c]|=1<<a;
            g.e[a][c]=g.e[c][a]=j;
            g.coef[j]=b^((b&1)?16383:0);
        }
        g.build();
        M[0].build(A,0);
    }
    int signs[1<<N]={};
    bool blocked(int D){
        if(signs[D])return signs[D]>0;
        auto classify=[&](bool v){signs[D]=v?1:-1;return v;};
        int f[12]={},B[12][N]={},Q[12][N][N]={};
        bool exact=true;
        for(int i=0;i<12;i++){
            for(auto &[mon,c]:A[i])if(c){
                for(int s=0;s<(1<<mon.size());s++){
                    if(__builtin_popcount(s)>2)continue;
                    int t=c,p=-1,q=-1;
                    for(int j=0;j<(int)mon.size();j++){
                        int k=mon[j];
                        if(s>>j&1){if(p<0)p=k;else q=k;}
                        else t*=((D>>k)&1)?-2:0;
                    }
                    if(p<0)f[i]+=t;
                    else if(q<0)B[i][p]+=t;
                    else Q[i][p][q]+=t;
                }
            }
            if(f[i]%8)return classify(true);
            exact&=f[i]==0;
            f[i]/=8;
            for(int j=0;j<n;j++){
                if(B[i][j]%2)throw Unknown{8};
                B[i][j]/=2;
            }
        }
        int col[N]={},image[1<<N]={},target=0;
        bool hit[1<<12]={true};
        for(int i=0;i<12;i++){
            if(f[i]%2)target|=1<<i;
            for(int j=0;j<n;j++)if(B[i][j]%2)col[j]|=1<<i;
        }
        for(int z=1;z<(1<<n);z++){
            image[z]=image[z&(z-1)]^col[ctz(z)];
            hit[image[z]]=true;
        }
        for(int z=exact?1:0;z<(1<<n);z++)if(image[z]==target){
            int h=0,u=0;
            for(int i=0;i<12;i++){
                int a=f[i],b=0;
                for(int r=z;r;r&=r-1){
                    int j=ctz(r);a+=B[i][j];
                    for(int s=z;s;s&=s-1)b+=Q[i][j][ctz(s)];
                }
                if(a%2)throw Unknown{8};
                if(a/2%2)h|=1<<i;
                if(b%2)u|=1<<i;
            }
            if(hit[h^u]||(exact&&hit[h]))return classify(Deep{}.check(D,A,n,exact));
        }
        return classify(true);
    }
    bool signcut(const Cone &q,const WVec &x,vector<Vec> &opt){
        int D=0;
        for(int i=0;i<n;i++){
            if(x[i]<x[C])return false;
            if(x[i]==x[C])D|=1<<i;
        }
        if(!D||!blocked(D))return false;
        for(int i=0;i<n;i++){
            Vec h{};h[i]=-1;h[C]=1;
            if(D>>i&1){
                h[C]=0;
                if(possible(q,h))opt.push_back(h);
                h[i]=1;h[C]=-2;
            }
            if(possible(q,h))opt.push_back(h);
        }
        return true;
    }
    void go(Cone q,int depth=0){
        if(q.empty())return;
        if(depth>100||++base>maxbase)throw Unknown{1};
        ++visits;
        WVec x{};
        for(auto &r:q)for(int i=0;i<MAXD;i++)x[i]+=r.v[i];
        vector<Vec> best;
        bool found=false;
        for(int k=0;k<2;k++){
            if(k){
                if(++lift>maxlift)throw Unknown{1};
                lifts++;
                if(!M[k].n)M[k].build(A,n);
            }
            Mat& m=M[k];
            auto bad=m.algebra(x);
            if(bad.empty()){
                if(m.next4(q,x,best)||(k==0&&signcut(q,x,best))){
                    if(best.empty())return;
                    found=true;
                    break;
                }
                continue;
            }
            found=true;
            for(auto id:bad){
                vector<Vec> opt;
                auto row=&m.a[m.idx[id]*m.m];
                int p=m.p[id];
                auto add=[&](const Vec& h){
                    if(possible(q,h)&&find(opt.begin(),opt.end(),h)==opt.end())opt.push_back(h);
                };
                for(int j=0;j<m.m;j++)if(row[j]&&j!=p){
                    Vec h=diff(m.vec[p],m.vec[j],val(row[p])-val(row[j]));
                    if(dot(h,x)<0)add(h);
                    else{add(diff(Vec{},h,-1));h[C]--;add(h);}
                    if(!best.empty()&&opt.size()>=best.size())break;
                }
                if(opt.empty())return;
                if(best.empty()||opt.size()<best.size())best=move(opt);
            }
            break;
        }
        if(!found)throw Unknown{0};
#ifdef TRACE
        cerr<<"x ";for(auto y:x)cerr<<y<<" ";cerr<<" b "<<best.size()<<"\n";
#endif
        sort(best.begin(),best.end());
        for(auto &h:best){
            go(cut(q,h),depth+1);
            q=cut(q,diff(Vec{},h,-1));
            if(q.empty())break;
        }
    }
    void run(Mask T){
        base=lift=0;
        Cone q;
        for(int i=0;i<MAXD;i++)if(i<n||i==C){
            Vec v{};v[i]=1;
            q.push_back({v,Bits((1<<MAXD)-1)^(1<<i)});
        }
        Vec m=edge[ctz(T)];
        bool positive=false;
        for(Mask z=T;z;z&=z-1){
            auto j=ctz(z);positive|=g.u[j]!=g.v[j];
            if(j!=ctz(T))q=cut(q,diff(edge[j],m),true);
        }
        if(positive)q=cut(q,diff(m,Vec{},-1));
        for(int i=0;i<g.m;i++)if(!(T>>i&1))q=cut(q,diff(edge[i],m,-1));
#ifdef TRACE
        cerr<<"T ";for(Mask z=T;z;z&=z-1)cerr<<g.u[ctz(z)]<<g.v[ctz(z)]<<" ";cerr<<"\n";
#endif
        go(move(q));
    }
};
int main(int argc,char **argv){
    int limit=argc>1?atoi(argv[1]):100;
    if(argc>2)maxbase=atoi(argv[2]);
    if(argc>3)maxlift=atoi(argv[3]);
    string line;int j=0,ok=0,total=0;
    while(j<limit&&getline(cin,line)){
        j++;
        Solver sol;
        int reason=-1,remain=0;
        try{
            sol.init(line);
            for(auto T:sol.g.ans){
                try{sol.run(T);
#ifdef TRACE
                cerr<<"nodes "<<sol.base<<"\n";
#endif
                }
                catch(Unknown e){reason=e.reason;remain++;if(argc<=4)break;}
            }
        }catch(Unknown e){reason=e.reason;remain++;}
        if(!remain)ok++;
        total+=sol.g.ans.size();
        cout<<j<<" "<<reason<<" "<<remain<<" "<<sol.g.ans.size()<<" "<<visits<<" "<<lifts<<" "<<double(clock())/CLOCKS_PER_SEC<<"\n";
    }
    cerr<<"ok "<<ok<<"/"<<j<<" masks "<<total<<" nodes "<<visits<<" lifts "<<lifts<<" cpu "<<double(clock())/CLOCKS_PER_SEC<<"\n";
}
