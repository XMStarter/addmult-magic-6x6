#ifndef ALLPIV
#define ALLPIV 1
#endif
#ifndef SCOREDEG
#define SCOREDEG 0
#endif
// Inputs are the internal IDs sorted by increasing global multiplicity.
// Place the next pivot at slot 5. All other slots can have either order.
int arrange(const vector<Line>&a,int n,int sz){
   static int next[MAXN*6];static bool gone[MAXN];
   int first[NV]{},degree[NV]{};
   fill(gone,gone+n,false);
   int list[NV],nchoices=0,queue[NV],head=0,tail=0;
   for(int i=0;i<n;i++)for(int j=0;j<6;j++){
      int x=id[a[i].a[j]],p=i*6+j;
      next[p]=first[x];first[x]=p+1;degree[x]++;
   }
   // Try scarce low values only if many lines already contain a high one.
   // Input sextuples are sorted. This test affects only the search order.
   bool include_low=false;
   if(n>1000){
      int covered=0;
      for(const Line &t:a)covered+=t.a[5]>=M;
      include_low=20*covered>=9*n;
   }
   for(int x=0;x<sz;x++){
      pivot[x]=false;
#if ALLPIV
      list[nchoices++]=x;
#else
      if(val[x]>=M||(include_low&&degree[x]<=100))list[nchoices++]=x;
#endif
      if(degree[x]==1)queue[tail++]=x;
   }
   auto encode=[&](int dst,int i,int lead){
      auto &b=codes[dst]; b.mask=0;
      for(int k=0;k<6;k++){
         int x=id[a[i].a[k]];b.i[k]=x;b.mask|=Mask(1)<<x;
      }
      swap(b.i[5],b.i[lead]);
   };
   int end=n,keep=0;
   for(;;){
      int x;
      if(head!=tail){
         x=queue[head++];
         if(!degree[x])continue;
         assert(degree[x]==1);
      }else{
         x=-1;bool tall=false;
         long long best=LLONG_MAX;
         for(int u=0;u<nchoices;u++){
            int y=list[u];if(!degree[y])continue;
            if(val[y]>=M)tall=true;
            long long score=degree[y];
            if(n>500&&!SCOREDEG){
               score=0;
               for(int k=first[y];k;k=next[k-1]){
                  int i=(k-1)/6;
                  if(gone[i])continue;
                  int a1=INT_MAX,a2=INT_MAX;
                  for(int z:a[i].a)if(z!=val[y]){
                    int f=degree[id[z]];
                    if(f<a1)a2=a1,a1=f;
                    else if(f<a2)a2=f;
                  }
                  score+=a1*a2;
               }
            }
            if(score<best)x=y,best=score;
         }
         if(!tall)break;
         pivot[x]=true;
         assert(degree[x]>=2);
         if(!keep)keep=end;
      }
      for(int k=first[x];k;k=next[k-1]){
         int i=(k-1)/6;
         if(gone[i])continue;
         gone[i]=1;
         --end;if(keep)encode(end,i,(k-1)%6);
         for(int y:a[i].a){
            int z=id[y];
            if(--degree[z]==1)queue[tail++]=z;
         }
      }
   }
   if(!keep)return 0;
   for(int i=0;i<n;i++)if(!gone[i])encode(--end,i,5);
   assert(end==0);
   return keep;
}
