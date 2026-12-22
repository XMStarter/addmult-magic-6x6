// Check of the general overlap formula for 6 crossing lines and 2 diagonals.
// The 2x2 filter also checks groups for which only three of the four lines are fixed so far.
using W=__uint128_t;
long long windows=0,forced=0,impossible=0,twisted=0,overlap=0,overfail=0,pruned=0;
long long visits[10]{};
inline int take(Mask &m){int i=pos(m);m.m[i>>6]&=~(1ULL<<(i&63));return i;}
inline W pw(W t,int n){W z=1;for(int k=0;k<n;k++)z*=t;return z;}
inline bool feasible(int m,int s,W z){
   if(m<0||m>9||s<m*(m+1)/2||z==0)return false;
   if(!m)return s==0&&z==1;
   if(m==1)return W(s)==z;
   if((z&1) && (m-s)%2!=0)return false;
   W L=0,R=1;
   if(__builtin_mul_overflow(z,pw(m,m),&L))return m!=2;
   for(int i=0;i<m;i++)if(__builtin_mul_overflow(R,W(s),&R))return true;
   if(L>R)return false;
   if(m==2){
      int64_t d=int64_t(R-L);int64_t t=sqrt(d);
      return t>0&&t*t==d;
   }
   return true;
}
inline bool checkBlock(Mask center,Mask off){
   ++forced;
   if(!currP)return true; // test on abstract labels
   int s=0;W b=1;
   while(center){int v=val[take(center)];s+=v;b*=v;}
   b=b*b;s*=2;int m=8-pc(off);
   W v=1;
   while(off){int x=val[take(off)];s-=x;v*=x;}
   return b%v==0&&feasible(m,s,b/v);
}
// Through two known rows and one column, or vice versa.
bool side(Mask *H,int h,Mask *V,int v,Mask D,Mask Hset){
    for(int i=0;i<v;i++){
        Mask corners=V[i]&D;
        if(pc(corners&Hset)!=2)continue;
        Mask block;
        for(int j=0;j<h;j++)if(H[j]&corners)block|=H[j]&D;
        assert(pc(block)==4);
        Mask off=0;int mate=-1;
        for(int j=0;j<v;j++)if(j!=i){
            int n=pc(block&V[j]);
            if(n==2)mate=j;
            if(n==1){twisted++;return false;}
            if(n==0){
                Mask known=V[j]&~D;
                for(int k=0;k<h;k++)if(H[k]&corners)known=known&~H[k];
                off|=known;
            }
        }
        if(mate>=0){
            for(int j=0;j<h;j++)if(!(H[j]&corners))
                off|=H[j]&~D&~V[i]&~V[mate];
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
    assert(h+v==6);
    Mask a=A&C,b=D&~(A|C);
    int m=pc(a)-pc(b),s=0;
    W z=1,w=1;
    while(a){int x=val[take(a)];s+=x;z*=x;}
    while(b){int x=val[take(b)];s-=x;w*=x;}
    if(z%w||!feasible(m,s,z/w)){++overfail;return false;}
    return true;
}
