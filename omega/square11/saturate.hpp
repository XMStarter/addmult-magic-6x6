struct Saturation{
 struct Column{
   V mon;
   int weight;
   int coeff[14];
 };
 Column a[180];
 int n=0;
 void make(const Poly&P,U fixed,Poly&Q){
   n=0;
   for(int i=0;i<P.n;i++){
      const auto&r=P.t[i];
      V v=0;
      for(int j=0;j<r.n;j++)if(!(fixed>>r.factors[j]&1))
         v+=V(1)<<(7*r.factors[j]);
      int k=0;
      while(k<n&&a[k].mon!=v)k++;
      if(k==n){
        auto&c=a[n++];c.mon=v;
        fill(c.coeff,c.coeff+14,0);
        c.weight=int(v>>(7*N));
      }
      for(int j=1;j<=13;j++)a[k].coeff[j]+=r.coeff*(int(r.m>>j&1)-int(r.m&1));
   }
   for(int k=0;k<n;k++){
      U g=0;for(int j=1;j<=13;j++)g|=U(a[k].coeff[j]);
      a[k].weight=a[k].weight*40+countr_zero(g);
   }
   sort(a,a+n,[](const auto&u,const auto&v){return u.weight<v.weight;});
   // Remove the columns with small powers of the scale variable.
   int row=1;
   for(int k=0;k<n&&row<14;k++){
     int p=row;
     while(p<14&&abs(a[k].coeff[p])!=1)p++;
     if(p==14)continue;
     if(p!=row)for(int z=0;z<n;z++)swap(a[z].coeff[p],a[z].coeff[row]);
     for(int j=row+1;j<14;j++){
       int c=a[k].coeff[j]*a[k].coeff[row];
       if(!c)continue;
       for(int z=0;z<n;z++){
         long long t=a[z].coeff[j]-1ll*c*a[z].coeff[row];
         if(abs(t)>1000000){Q.n=-1;return;}
         a[z].coeff[j]=int(t);
       }
     }
     row++;
   }
   Q.n=0;
   for(int j=1;j<=13;j++){
     int zero=32,mins[N+1];fill(mins,mins+N+1,127);
     for(int i=0;i<n;i++)if(a[i].coeff[j]){
       zero=min(zero,countr_zero(U(a[i].coeff[j])));
       V m=a[i].mon;
       for(int k=0;k<=N;k++)mins[k]=min(mins[k],int(m>>(7*k)&127));
     }
     if(zero==32)continue;
     V common=0;
     for(int k=0;k<=N;k++)common|=V(mins[k])<<(7*k);
     for(int i=0;i<n;i++)if(a[i].coeff[j])
       Q.add(1u<<j,a[i].mon-common,a[i].coeff[j]/(1<<zero));
   }
 }
};
