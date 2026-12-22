// Fast sufficient check for the immediately previous integer weights.
// The independent verifier cert.cpp still checks every accepted leaf.
struct Reuse {
    int id=-1;
    Vec last{};
    long long value[36]{};
    bool usable=false;
    string code;
    void update(const Board& g,const Query& q,const Vec& v,const Engine& e){
        id=q.id;last=v;usable=false;
        long long w[14]={};
        for(int i=0;i<12;i++){
            if(v[i]>1000000||v[i]<-1000000)return;
            w[seq[i]]=v[i];
            w[0]-=v[i];
        }
        for(int p=0;p<36;p++){
            int i=p/6,j=p%6;
            value[p]=w[i]+w[6+j]+(i==j?w[12]:0)+(i+j==5?w[13]:0);
            if(g.cells[p].len>3)return;
        }
        code=e.encode(v);usable=true;
    }
    bool check(const Board& g,const Query& q,const Vec& v,const Engine& e){
        if(id!=q.id||last!=v)update(g,q,v,e);
        if(!usable)return false;
        using I=long long;
        I linear[11]{},Q[11][11]{},c=0;
        struct Triple{int a,b,c;I w;};
        Triple pos[7],neg[7];
        int np=0,nn=0;
        for(int p=0;p<36;p++){
            I w=value[p];if(!w)continue;
            auto& t=g.cells[p];
            if(t.len==0){c+=w;continue;}
            int i=q.rank[t.a[0]];
            if(t.len==1){c+=w*base[i];linear[i]+=w;continue;}
            int j=q.rank[t.a[1]];
            if(t.len==2){
                c+=w*base[i]*base[j];
                linear[i]+=w*base[j];linear[j]+=w*base[i];
                Q[i][j]+=w;Q[j][i]+=w;
                continue;
            }
            int k=q.rank[t.a[2]];
            c+=w*base[i]*base[j]*base[k];
            linear[i]+=w*base[j]*base[k];linear[j]+=w*base[i]*base[k];linear[k]+=w*base[i]*base[j];
            Q[i][j]+=w*base[k];Q[j][i]+=w*base[k];
            Q[i][k]+=w*base[j];Q[k][i]+=w*base[j];
            Q[j][k]+=w*base[i];Q[k][j]+=w*base[i];
            if(i>j)swap(i,j);if(j>k)swap(j,k);if(i>j)swap(i,j);
            if(w>0)pos[np++]={i,j,k,w};
            else neg[nn++]={i,j,k,-w};
        }
        if(c<=0)return false;
        I sum=0;
        for(auto z:linear)if((sum+=z)<0)return false;
        // Match every negative residual weight to dominating positive weights.
        for(int i=0;i<nn;i++){
            auto &a=neg[i];
            for(int j=0;j<np&&a.w;j++){
                auto &b=pos[j];
                if(b.a<=a.a&&b.b<=a.b&&b.c<=a.c){
                    I x=min(a.w,b.w);a.w-=x;b.w-=x;
                }
            }
            if(a.w)return false;
        }
        I prefix[11]={};
        for(int i=0;i<11;i++){
            I row=0;
            for(int j=0;j<11;j++){
                row+=Q[i][j];prefix[j]+=row;
                if(prefix[j]<0)return false;
            }
        }
        return true;
    }
};
