struct Restricted{
 int n=0,fuel=8192;
 struct Term{V code;long long weight;U m;};
 Term terms[4096];
 int a[N+1][N+2]{},d;
 bool expand(const ::Term&r,int j,long long w,V key){
   if(!w)return true;
   if(--fuel<0||w>1ll<<40||w<-(1ll<<40)||n==4096)return false;
   if(!j){terms[n++]={key,w,r.m};return true;}
   int i=r.factors[j-1];
   for(int k=0;k<=d;k++)if(a[i][k]&&!expand(r,j-1,w*a[i][k],key+(k?V(1)<<(7*(k-1)):0)))return false;
   return true;
 }
 bool identity(const Poly&P){
   for(int j=0;j<P.n;j++){
    const auto&r=P.t[j];
    bool zero=false;
    for(int k=0;k<r.n;k++){
      int i=r.factors[k];int c=0;
      for(int l=0;l<=d;l++)c|=a[i][l];
      if(!c){zero=true;break;}
    }
    if(r.n>=128)return false;
    if(!zero&&!expand(r,r.n,r.coeff,0))return false;
   }
   sort(terms,terms+n,[](const Term&a,const Term&b){return a.code<b.code;});
   for(int i=0;i<n;){
     long long val[14]{};
     int j=i;
     while(i<n&&terms[i].code==terms[j].code){
       FOREACH(z,terms[i].m)val[z]+=terms[i].weight;
       i++;
     }
     for(int k=1;k<14;k++)if(val[k]!=val[0])return false;
   }
   return true;
 }
};
long long tangents,verified;
bool tangent(const Poly&P,const Lin&src,array<U,N+1>&v,int h){
 tangents++;
 Lin L=src;
 Restricted obj;
 int d=obj.d=L.n;
 if(d>7||h<3)return false;
 U J[N+1][14]{};
 for(int a=0;a<P.n;a++){
    const auto&r=P.t[a];
    for(int j=0;j<r.n;j++){
      U p=r.coeff;
      for(int k=0;k<r.n;k++)if(j!=k)p*=v[r.factors[k]];
      if(p)FOREACH(i,r.m)J[r.factors[j]][i]+=p;
    }
 }
 for(int z=0;z<d;z++){
   U w[N+1]{};
   FOREACH(i,L.free[z])w[i]=1;
   for(int h0=1;h0<min(h,5);h0++){
     U s[14]{};
     for(int i=0;i<=N;i++)if(w[i])
       for(int j=0;j<14;j++)s[j]+=J[i][j]*w[i];
     U b=0;
     for(int j=0;j<14;j++)b|=((s[j]>>h0)&1)<<j;
     int x=L.solve(diff(b));
     if(x<0)return false;
     FOREACH(i,x)w[i]|=1u<<h0;
   }
   int q=1<<min(h,5);
   for(int i=0;i<=N;i++)obj.a[i][z+1]=(int(w[i])+q/2)%q-q/2;
 }
 bool nonpositive=false;
 for(int i=0;i<=N;i++){
    int c=v[i],q=1<<h;
    for(int k=0;k<d;k++)c-=int(v[bit_width(L.free[k])-1])*obj.a[i][k+1];
    c=((c+q/2)%q+q)%q-q/2;
    if(abs(c)>4)return false;
    obj.a[i][0]=c;
    bool ok=c<=0;
    for(int k=1;k<=d;k++)ok&=obj.a[i][k]<=0;
    nonpositive|=ok;
 }
 if(!nonpositive||!obj.identity(P))return false;
 verified++;
 return true;
}
