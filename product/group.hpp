struct Key{
   U q;
   int t,lo,hi,mid,mx,off,end;
};
struct Groups{
   Param z;
   vector<int> lp;
   vector<Key> pool;
   vector<unsigned> ids;
   vector<Row> lines;
   vector<vector<unsigned>> starts;
   vector<unsigned char> cap;
   U n=0,all=0,test=0,known=0,out=0,maxl=0;
   Groups(Param z):z(z),lp(z.n+1),starts(z.n+1){
      for(int i=2;i<=z.n;i++)if(!lp[i])for(int j=i;j<=z.n;j+=i)lp[j]=i;
   }
   void add(U q,int t,int first,int second,int mx,U*w,int len){
      int lo=max({first+1,z.s0-t,6*mx-t+15});
      int hi=min<U>(z.n-t,z.B/q);
      if(hi<lo)return;
      if(q<253000)hi=min(hi,int(253000LL*max(0,140-t)/(253000-q)));
      if(t>140&&q<=253000)return;
      if(q>253000&&t>140)lo=max<U>(lo,(253000ULL*(t-140)+(q-253001))/(q-253000));
      if(hi<lo)return;
      int off=lines.size();
      for(int k=0;k<len;k++)lines.push_back(line(w[k]));
      starts[lo+t].push_back(pool.size());
      pool.push_back({q,t,lo+t,hi+t,second,mx,off,(int)lines.size()});
   }
   template<class F> void sweep(F accept){
      vector<pair<U,int>> shortlist;
      struct Event{U p;unsigned id,b;};
      vector<Event> tmp;vector<unsigned> pick;
      for(int S=z.s0;S<=z.n;S++){
         for(auto i:starts[S])ids.push_back(i);
         int top=0;
         unsigned size=bit_ceil(unsigned(ids.size()*3+1));
         cap.assign(size,0);
         tmp.clear();
         for(auto i:ids){
            auto&k=pool[i];
            if(S>k.hi)continue;
            ids[top++]=i;
            int x=S-k.t;
            if(6*lp[x]>S-15)continue;
            U p=k.q*x;
            unsigned h=unsigned((p*0x9E3779B97F4A7C15ULL)>>32)&(size-1);
            if(cap[h]<6)++cap[h];
            tmp.push_back({p,i,h});
         }
         ids.resize(top);
         n+=tmp.size();
         shortlist.clear();
         for(auto k:tmp)if(cap[k.b]>=6)shortlist.emplace_back(k.p,k.id);
         all+=shortlist.size();
         sort(shortlist.begin(),shortlist.end());
         for(int i=0,j;i<int(shortlist.size());i=j){
             U p=shortlist[i].first;
             for(j=i+1;j<int(shortlist.size())&&shortlist[j].first==p;j++);
             if(j-i<6)continue;
             test++;
             int both=0,xmax=0,peak=0;
             pick.clear();
             for(int t=i;t<j;t++){
                int id=shortlist[t].second;
                auto&k=pool[id];int x=S-k.t;
                if(x>k.mid){
                    both++;
                    if(6*lp[x]<=x&&6*k.mx<=x)xmax=max(xmax,x);
                }
                peak+=k.end-k.off;
                pick.push_back(id);
             }
             if(xmax<240||both+j-i<12||peak<14)continue;
             known++;
             maxl=max(maxl,U(peak));
             if(accept(S,p,xmax,pick))out++;
         }
         if(S%500==0)cerr<<"S="<<S<<" active="<<top<<" calls="<<known<<" survivors="<<out<<" CPU="<<clock()*1e-6<<endl;
      }
      cerr<<"events="<<n<<" hashed="<<all<<" mult="<<test<<" calls="<<known<<" maxl="<<maxl<<" survivors="<<out<<" CPU="<<clock()*1e-6<<endl;
   }
};
