struct Shift{
    using V=array<int,368>;
    int tr[12][364];
    alignas(64) V poly[12][12][12];
    struct Effect{int src,dst,degree,mult;};
    vector<Effect> effects[12][12];
    bool haslast[364]{};
    void change(V& u,int x,int y,int k=1){
        const V v=u;
        int pow[4]={1,k,k*k,k*k*k};
        for(auto&z:effects[x][y])u[z.dst]+=z.mult*pow[z.degree]*v[z.src];
    }
    void init(){
        int idx[12][12][12][12]{};
        int pos=0;
        for(int h=0;h<12;h++)for(int k=h;k<12;k++)
          for(int j=k;j<12;j++)for(int i=j;i<12;i++)idx[i][j][k][h]=pos++;
        assert(pos==1365);
        for(int k=0;k<12;k++)for(int j=k;j<12;j++)for(int i=j;i<12;i++){
            int id=idx[i][j][k][0];
            assert(id<364);
            haslast[id]=(i==11);
            for(int t=1;t<=11;t++)for(int s=0;s<=11;s++)if(s!=t){
                int a[3]={i,j,k};
                int r=count(a,a+3,t);
                for(int d=1;d<=r;d++){
                    *find(a,a+3,t)=s;
                    sort(a,a+3,greater<int>());
                    int z=idx[a[0]][a[1]][a[2]][0];
                    int mult=d==r?1:r;
                    effects[t][s].push_back({id,z,d,mult});
                }
            }
            for(int t=0;t<12;t++){
                int a[4]={i,j,k,t};
                sort(a,a+4,greater<int>());
                tr[t][id]=idx[a[0]][a[1]][a[2]][a[3]];
            }
        }
        // Rank 0 is an absent letter. The other ranks start from one here.
        for(int a=0;a<12;a++)for(int b=0;b<12;b++)for(int c=0;c<12;c++){
            V& w=poly[a][b][c];w[0]=1;
            for(int p:{a,b,c})if(p){
                V next{};
                for(int j=0;j<78;j++)if(w[j]){
                    next[j]+=w[j]*base[p-1];
                    for(int t=p;t<=11;t++)next[tr[t][j]]+=w[j];
                }
                w=next;
            }
        }
    }
    void fill(Board&g,Query&o,int E[1365][144],int&n,int p,bool fix,int x,int y,int x2,int y2){
        alignas(64) V lines[14]{};
        const int* words[36];
        for(int p=0;p<36;p++){
            auto&x=g.cells[p];assert(x.len<=3);
            int a[3]{};for(int u=0;u<x.len;u++)a[u]=o.rank[x.a[u]]+1;
            words[p]=poly[a[0]][a[1]][a[2]].data();
        }
        for(int j=0;j<14;j++)for(int p:loc[j]){
            auto w=words[p];for(int c=0;c<368;c++)lines[j][c]+=w[c];
        }
        for(auto&v:lines){
            if(p>2){change(v,10,0);change(v,11,0,p-2);}
            if(fix)for(int c=0;c<364;c++)if(haslast[c])v[c]=0;
            if(x)change(v,x,y);
            if(x2)change(v,x2,y2);
        }
        int ids[1365]{};
        n=1;ids[0]=1;
        memset(E[0],0,sizeof(int)*144);
        for(int c=0;c<364;c++){
            int u[12],nonzero=0;
            for(int j=0;j<12;j++)nonzero|=(u[j]=lines[seq[j]][c]-lines[0][c]);
            if(!nonzero)continue;
            for(int j=0;j<12;j++){
                int &y=ids[tr[j][c]];
                if(!y){memset(E[n],0,sizeof(int)*144);y=++n;}
                memcpy(E[y-1]+12*j,u,sizeof u);
            }
        }
    }
};
Shift full;
