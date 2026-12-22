struct Entry{
   int t,first,second,off,end;
};
struct Target{
   U P;int prime,top;
   vector<int> xs;
   vector<pair<int,int>> interval;
};
constexpr int limit=15240;
struct Groups{
   Param z;
   vector<Entry> pool;
   vector<Row> lines;
   vector<Target> targets;
   vector<int> pos;
   vector<unsigned short> needed;
   int ids[limit+1]{},used[limit+1]{},epoch=0;
   struct Element{int index,next;};
   vector<Element> ref;
   Groups(Param z):z(z),pos(z.high+2),needed(z.high+1){
      string line;ifstream f("ranges.dat");assert(f.good());
      vector<int> primes;
      for(int p=2;p<=limit;p++){
         bool ok=true;
         for(int q:primes)if(p%q==0){ok=false;break;}
         if(ok)primes.push_back(p);
      }
      while(getline(f,line)){
         istringstream in(line);Target t{};in>>t.P;
         int l,h;
         while(in>>l>>h){
            assert(l>=550&&l<=h&&h<=limit);
            t.interval.emplace_back(l,h);t.top=h;
         }
         assert(t.P>4000000000ULL&&t.P<=5000000000ULL);
         U rem=t.P;
         vector<int> divisors{1};
         for(int p:primes)if(rem%p==0){
            int k=divisors.size();U a=1;
            while(rem%p==0){
               rem/=p;a*=p;
               for(int i=0;i<k;i++)if(divisors[i]*a<=t.top-15)divisors.push_back(divisors[i]*a);
            }
            t.prime=p;
            if(rem==1)break;
         }
         assert(rem==1&&!t.interval.empty());
         for(int x:divisors)if(6*x>=t.interval[0].first+15){
             int q=t.P/x;
             assert(q<=z.high);
             needed[q]=max<int>(needed[q],min(5*x-15,t.top-x));
             t.xs.push_back(x);
         }
         sort(t.xs.rbegin(),t.xs.rend());
         targets.push_back(move(t));
      }
      assert(targets.size()==254454);
   }
   void add(U q,int t,int first,int second,int mx,U*w,int len){
      int off=lines.size();
      for(int k=0;k<len;k++)lines.push_back(line(w[k]));
      pos[q+1]++;
      pool.push_back({t,first,second,off,(int)lines.size()});
   }
   template<class F> void sweep(int begin,int end,F accept){
      partial_sum(pos.begin(),pos.end(),pos.begin());
      assert(pos.back()==int(pool.size()));
      U all=0,eligible=0,invocations=0,accepted=0;
      vector<unsigned> list;
      for(int i=begin;i<end;i++){
         auto&t=targets[i];
         epoch++;
         for(auto [l,h]:t.interval){
            all+=h-l+1;
            for(int s=l;s<=h;s++)used[s]=epoch,ids[s]=-1;
         }
         ref.clear();
         for(int x:t.xs){
            int q=t.P/x;
            for(int j=pos[q];j<pos[q+1];j++){
               auto &k=pool[j];
               if(k.first>=x)continue;
               int s=x+k.t;
               if(s>t.top)break;
               if(used[s]!=epoch)continue;
               ref.push_back({j,ids[s]});
               ids[s]=int(ref.size())-1;
            }
         }
         for(auto [l,h]:t.interval)for(int s=l;s<=h;s++){
            if(ids[s]<0)continue;
            int both=0,xmax=0,peak=0;list.clear();
            for(int r=ids[s];r!=-1;r=ref[r].next){
               int j=ref[r].index;auto&k=pool[j];
               int x=s-k.t;
               if(x>k.second){both++;xmax=max(xmax,x);}
               else if(2*x+10>=s)continue;
               peak+=k.end-k.off;
               list.push_back(j);
            }
            if(list.size()<6||list.size()+both<12||peak<14||xmax<max(240,6*t.prime))continue;
            eligible++;
            if(accept(s,t.P,xmax,list))accepted++;
         }
         if((i+1)%2000==0||i+1==end){
             cerr<<"index="<<i+1<<" total="<<all<<" tested="<<eligible<<" accepted="<<accepted<<" CPU="<<clock()*1e-6<<endl;
         }
      }
   }
};
