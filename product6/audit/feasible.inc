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
