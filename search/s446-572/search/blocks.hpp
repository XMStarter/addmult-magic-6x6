// Check of the general overlap formula for 6 crossing lines and 2 diagonals.
// The 2x2 filter also checks groups for which only three of the four lines are fixed so far.
using W=__uint128_t;
W pack[256],target,guard;
long long windows=0,forced=0,impossible=0,twisted=0,overlap=0,overfail=0,pruned=0;
long long visits[10]{};
inline int take(Mask &m){int i=pos(m);m.m[i>>6]&=~(1ULL<<(i&63));return i;}
void weights(int sz){
    if(!currP)return;
    target=guard=0;
    int offset=0;
    fill(pack,pack+sz,0);
    for(int p=2;p<S;p++)if(lp[p]==p&&currP%p==0){
        assert(offset<=110);
        W unit=W(1)<<offset; guard|=unit<<9;
        for(U z=currP;z%p==0;z/=p)target+=unit;
        for(int i=0;i<sz;i++)for(int z=val[i];z%p==0;z/=p)pack[i]+=unit;
        offset+=10;
    }
}
inline W pw(W t,int n){W z=1;for(int k=0;k<n;k++)z*=t;return z;}
inline bool checkBlock(Mask center,Mask off){
   ++forced;
   if(!currP)return true; // test on abstract labels
   int s=0;W b=1;
   while(center){int v=val[take(center)];s+=v;b*=v;}
   b=b*b;s*=2;int m=8-pc(off);
   W v=1;
   while(off){int x=val[take(off)];s-=x;v*=x;}
   if(m<0||m>8||s<m*(m+1)/2||b%v)return false;
   if(!m)return s==0&&b==v;
   W z=b/v;
   if(m==1)return z==W(s);
   return z*pw(m,m)<=pw(s,m);
}
// Through two known rows and one column, or vice versa.
bool side(Mask *H,int h,Mask *V,int v,Mask D,Mask Hset){
    for(int i=0;i<v;i++){
        Mask corners=V[i]&D;
        if(pc(corners&Hset)!=2)continue;
        Mask block;
        for(int j=0;j<h;j++)if(H[j]&corners)block|=H[j]&D;
        assert(pc(block)==4);
        Mask off=0;
        for(int j=0;j<v;j++)if(j!=i){
            int n=pc(block&V[j]);
            if(n==1){twisted++;return false;}
            if(n==0){
                Mask known=V[j]&~D;
                for(int k=0;k<h;k++)if(H[k]&corners)known=known&~H[k];
                off|=known;
            }
        }
        if(!checkBlock(block,off)){impossible++;return false;}
    }
    return true;
}
bool window(int open,Mask d,Mask e){
    ++windows;
    Mask H[6],V[6],A=row[0],C=col[0]; H[0]=A;V[0]=C;
    int h=1,v=1;
    for(int k=0;k<5;k++){
       if(!(open>>k&1)){H[h++]=row[k+1];A|=row[k+1];}
       if(!(open>>(k+5)&1)){V[v++]=col[k+1];C|=col[k+1];}
    }
    Mask D=d|e;
    if(!side(H,h,V,v,D,A)||!side(V,v,H,h,D,C))return false;
    if(!currP)return true;
    ++overlap;
    int k=h+v-4;
    Mask a=A&C,b=(A|C)&D;
    int rem=pc(a)+pc(b)-6*k;
    int sum=-k*S;
    W q=guard;
    while(a){int i=take(a);sum+=val[i];q+=pack[i];}
    while(b){int i=take(b);sum+=val[i];q+=pack[i];}
    q-=k*target;
    if((q&guard)!=guard||rem<0||sum<rem*(rem+1)/2||(!rem&&(sum||q!=guard))){
        ++overfail;return false;
    }
    return true;
}
