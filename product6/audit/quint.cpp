#include "encoding.inc"
int main(int argc,char**argv){
   assert(argc==2);
   constexpr U B=6000000000ULL;
   constexpr int H=6*B/556;
   vector<uint16_t> need(H+1);
   U products=0,divisors=0,nonzero=0,upper=0,count=0;
   vector<U> bins(1+(H>>14));
   char text[131072];
   auto f=fopen(argv[1],"r");assert(f);
   int top=0,maximumQ=0;
   while(fgets(text,sizeof text,f)){
       char *end=nullptr;
       U p=strtoull(text,&end,10);
       int l=strtoul(end,&end,10),r=strtoul(end,&end,10);
       while(int lo=strtoul(end,&end,10)){
         assert(lo>r);
         r=strtoul(end,&end,10);
       }
       ++products;
       assert(l>=556&&l<=r&&r<=23900);
       // Explicitly scan all feasible integer maxima instead of deriving divisors from factors.
       for(int x=(l+20)/6;x<=r-15;x++)if(p%x==0){
          U q=p/x;assert(q<=H);
          int m=min(5*x-15,r-x);
          ++divisors;
          if(!need[q])nonzero++;
          need[q]=max<int>(need[q],m);
          top=max(top,m);
          maximumQ=max(maximumQ,int(q));
       }
   }
   fprintf(stderr,"targets=%lu x=%lu active_q=%lu max_q=%d max_t=%d cpu=%.3f\n",products,divisors,nonzero,maximumQ,top,double(clock())/CLOCKS_PER_SEC);
   // Enumerate a,b,c,e (the first three and largest elements) and vary d in the interior.
   int maxa=0,maxb=0,maxc=0,maxd=0,maxe=0,maxt=0;
   for(int a=1;U(a)*(a+1)*(a+2)*(a+3)*(a+4)<=U(maximumQ);a++)
   for(int b=a+1;U(a)*b*(b+1)*(b+2)*(b+3)<=U(maximumQ);b++)
   for(int c=b+1;U(a)*b*c*(c+1)*(c+2)<=U(maximumQ);c++){
      int common=a*b*c,t0=a+b+c;
      int emax=min(top-t0-c-1,maximumQ/(common*(c+1)));
      for(int e=c+2;e<=emax;e++){
         int stride=common*e;
         int stop=min({e-1,top-t0-e,maximumQ/stride});
         int t=t0+e;
         if(stop<=c)continue;
         upper+=stop-c;
         int q=c*stride;
         for(int d=c+1;d<=stop;d++){
            q+=stride;
            int s=t+d;
            if(need[q]<s)continue;
            if(s<556&&U(q)*(556-s)>B)continue;
            assert(U(q)*((s+4)/5)<=B);
            // Actual encoding and decoding routines from the solver.
            U w=code(a,b,c,d,s,q);
            assert(int(w>>50)+((q>>14)<<14)==q&&int((w>>34)&65535)==s);
            auto row=line(w);
            assert(row.a==a&&row.b==b&&row.c==c&&row.d==d&&row.e==e);
            count++;bins[q>>14]++;
            maxa=max(maxa,a);maxb=max(maxb,b);maxc=max(maxc,c);
            maxd=max(maxd,d);maxe=max(maxe,e);maxt=max(maxt,s);
         }
      }
   }
   printf("broad=%lu accepted=%lu peak_bin=%lu fields=%d,%d,%d,%d,%d,%d cpu=%.3f\n",
          upper,count,*max_element(bins.begin(),bins.end()),maxa,maxb,maxc,maxd,maxe,maxt,double(clock())/CLOCKS_PER_SEC);
   assert(count==460482511);
}
