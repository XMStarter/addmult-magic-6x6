#define main search_main
#include "sum.cpp"
#undef main
int main(int argc,char**argv){
   S=632; M=240;const U P=158505984000ULL;
   for(int p=2;p<=S;p++)if(lp[p]==0)for(int j=p;j<=S;j+=p)lp[j]=p;
   vector<Line> a(14);int m[6][6];
   for(int i=0;i<6;i++)for(int j=0;j<6;j++){
      int x;cin>>x;assert(cin&&x>0);m[i][j]=x;
      a[i].a[j]=a[6+j].a[i]=x;
      if(i==j)a[12].a[i]=x;
      if(i+j==5)a[13].a[i]=x;
   }
   for(int i=0;i<14;i++){
       sort(a[i].a,a[i].a+6);
       assert(accumulate(a[i].a,a[i].a+6,0)==(i==13?488:632));
       assert(accumulate(a[i].a,a[i].a+6,1ULL,multiplies<U>())==P);
   }
   if(argc>2){
       Line extra{{30,39,42,96,105,320}};
       assert(accumulate(extra.a,extra.a+6,0)==632);
       assert(accumulate(extra.a,extra.a+6,1ULL,multiplies<U>())==P);
       a.push_back(extra);
   }
   if(argc>1){solve(P,a);return 1;}
   currP=P;int z=0;
   Mask r[6],c[6],d,e;
   for(int i=0;i<6;i++)for(int j=0;j<6;j++){
        val[z]=m[i][j];Mask u=Mask(1)<<z++;
        r[i]|=u;c[j]|=u;
        if(i==j)d|=u;
        if(i+j==5)e|=u;
   }
   weights(36);
   int n=0;
   for(int t=1;t<4095;t++)if(popcount(unsigned(t))==6&&(t&63)&&(t>>6)){
       int h=0,v=0;
       for(int i=0;i<6;i++){
           if((t>>i)&1)row[h++]=r[i];
           if((t>>(i+6))&1)col[v++]=c[i];
       }
       int open=(31&~((1<<(h-1))-1))|((31&~((1<<(v-1))-1))<<5);
       assert(window(open,d,e));assert(window(open,e,d));n++;
   }
   cout<<"source=15311 combinations="<<n<<" orders="<<windows<<" blocks="<<forced<<" overlap="<<overlap<<endl;
   assert(n==922);
}
