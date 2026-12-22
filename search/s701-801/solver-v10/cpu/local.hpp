// Local search engine (21.12.2026).
// After row 0 and column 0 are fixed, the candidate rows (A), candidate columns (C)
// and diagonals (D) are re-indexed into compact sets of at most 512*LW lines each,
// in increasing order of their global indices. The relations cross/sep are
// recomputed from the incidence of the six values of a line, so the compact sets
// equal the global ones and the search order is the same as in Engine<K>::dfs().
//
// Additional pruning at depth >= 2 (four or more lines placed): in a solution both
// diagonals cross every row and every column exactly once. A diagonal u is kept
// only if every open cell still has a candidate line that crosses u; a pair (u,w)
// of disjoint kept diagonals is kept only if every open cell still has a candidate
// line that crosses both. Rows and columns that cross no kept pair are dropped.
// If no pair is left, the node has no completion.
//
// Diagonal cells (22.12.2026): for a pair (u,w) every value of u and of w must lie in a row and in a column,
// each placed or a candidate crossing both u and w once (in a solution these are its own row and column).
// The single stage applies the same test with u alone. With this test the filter pays off already at
// depth 1 (three placed lines), so it runs from FILTER_DEPTH=1 on. Both are necessary conditions:
// no completion is lost, only nodes without one are cut. -DDIAGCELLS=0 -DFILTER_DEPTH=2 restores round2.
template<int LW> struct LBits{
  __m512i b[LW];
  static LBits zero(){LBits r;for(int j=0;j<LW;j++)r.b[j]=_mm512_setzero_si512();return r;}
  static LBits first(int n){
    LBits r=zero();
    for(int i=0;i<n;i++)((U*)r.b)[i>>6]|=1ULL<<(i&63);
    return r;
  }
  static LBits load(const U*w){LBits r;for(int j=0;j<LW;j++)r.b[j]=_mm512_load_si512((const __m512i*)(w+8*j));return r;}
  void set(int i){((U*)b)[i>>6]|=1ULL<<(i&63);}
  LBits operator&(const LBits&z)const{LBits r;for(int j=0;j<LW;j++)r.b[j]=b[j]&z.b[j];return r;}
  LBits operator|(const LBits&z)const{LBits r;for(int j=0;j<LW;j++)r.b[j]=b[j]|z.b[j];return r;}
  LBits operator~()const{LBits r;for(int j=0;j<LW;j++)r.b[j]=~b[j];return r;}
  // (*this)&~z
  LBits minus(const LBits&z)const{LBits r;for(int j=0;j<LW;j++)r.b[j]=_mm512_andnot_si512(z.b[j],b[j]);return r;}
  bool any()const{__m512i x=b[0];for(int j=1;j<LW;j++)x=x|b[j];return _mm512_test_epi64_mask(x,x);}
  int size()const{
    __m512i x=_mm512_popcnt_epi64(b[0]);
    for(int j=1;j<LW;j++)x=_mm512_add_epi64(x,_mm512_popcnt_epi64(b[j]));
    return _mm512_reduce_add_epi64(x);
  }
};
// Set bits in increasing order, without writing back into vector registers.
template<int LW> struct LIt{
  static constexpr int NK=(8*LW+63)/64;
  alignas(64) U w[8*LW];U k[NK];int h;
  LIt(const LBits<LW>&x){
    for(int j=0;j<NK;j++)k[j]=0;
    for(int i=0;i<LW;i++){_mm512_store_si512((__m512i*)(w+8*i),x.b[i]);k[i>>3]|=U(_mm512_test_epi64_mask(x.b[i],x.b[i]))<<(8*(i&7));}
    h=0;
  }
  inline int next(){
    while(!k[h]){if(++h==NK)return h=NK-1,-1;}
    int j=64*h+countr_zero(k[h]);U u=w[j];int i=countr_zero(u);u&=u-1;w[j]=u;if(!u)k[h]&=k[h]-1;
    return 64*j+i;
  }
};
long long dpruned=0;
#ifndef DIAGCELLS
#define DIAGCELLS 1
#endif
#ifndef FILTER_DEPTH
#define FILTER_DEPTH 1
#endif
template<int LW> struct Local{
  using L=LBits<LW>;
  static constexpr int CAP=512*LW;
  L inc[3][NV];          // 0: rows (A), 1: columns (C), 2: diagonals (D)
  L sepD[CAP],above[CAP],crD[2][CAP];
  int gmap[3][CAP];
  // Cached relations of rows (0) and columns (1): cross to diagonals, sep in own set, cross to the other set.
  L rD[2][CAP],rS[2][CAP],rO[2][CAP];
  unsigned stamp[3][CAP]{},gen=0;
  Local(){
    for(int u=0;u<CAP;u++){
      L a=L::zero();for(int i=u+1;i<CAP;i++)a.set(i);
      above[u]=a;
    }
  }
  inline L lcross(int X,int g)const{
    const int*v=codes[g].i;
    L any=inc[X][v[0]],two=L::zero();
    for(int k=1;k<6;k++){const L&u=inc[X][v[k]];two=two|(any&u);any=any|u;}
    return any.minus(two);
  }
  inline L lany6(int X,int g)const{
    const int*v=codes[g].i;
    return inc[X][v[0]]|inc[X][v[1]]|inc[X][v[2]]|inc[X][v[3]]|inc[X][v[4]]|inc[X][v[5]];
  }
  inline void rel(int X,int idx){
    if(stamp[X][idx]==gen)return;
    stamp[X][idx]=gen;int g=gmap[X][idx];
    rD[X][idx]=lcross(2,g);rS[X][idx]=~lany6(X,g);rO[X][idx]=lcross(1-X,g);
  }
  // Relations of diagonal i, computed on first use in this start.
  inline void drel(int i){
    if(stamp[2][i]==gen)return;
    stamp[2][i]=gen;int g=gmap[2][i];
    sepD[i]=~lany6(2,g);crD[0][i]=lcross(0,g);crD[1][i]=lcross(1,g);
  }
  void build(int X,const int*list,int n,int sz){
    L*I=inc[X];
    for(int i=0;i<sz;i++)I[i]=L::zero();
    for(int k=0;k<n;k++){
      int g=list[k];gmap[X][k]=g;
      for(int t=0;t<6;t++)I[codes[g].i[t]].set(k);
    }
  }
  inline bool lmatch(const L&v){
    LIt<LW> it(v);
    for(int i;(i=it.next())>=0;){drel(i);if((v&sepD[i]).any())return true;}
    return false;
  }
  bool lpossible(const L&d,int open){
    LIt<LW> iu(d);
    for(int u;(u=iu.next())>=0;){
       L t=d&sepD[u]&above[u];
       LIt<LW> iw(t);
       for(int w;(w=iw.next())>=0;){
           if(window(open,codes[gmap[2][u]].mask,codes[gmap[2][w]].mask))return true;
       }
    }
    ++pruned; return false;
  }
  void run(const int*la,int na,const int*lc,int nc,const int*ld,int nd,int sz,int sel,int vr,int vc){
    build(0,la,na,sz);build(1,lc,nc,sz);build(2,ld,nd,sz);
    ++gen;if(!gen){for(auto&s:stamp)for(auto&x:s)x=0;gen=1;}
    L q=sel<5?inc[0][vc]:inc[1][vr];
    dfs<0>(1,1,row[0],col[0],L::first(na),L::first(nc),L::first(nd),q,sel<5);
  }
  // Diagonal filter, see the header. Returns false if the node has no completion.
  __attribute__((always_inline)) inline bool filter(Mask rows,Mask cols,L&A,L&C,L&diags,L&cand,bool isRow){
    int cc[NV],ca[NV],ncc=0,nca=0;
    {Mask needC=rows&~cols,needA=cols&~rows;
     for(int j=0;j<MASKW;j++)for(U b=needC.m[j];b;b&=b-1)cc[ncc++]=countr_zero(b)+64*j;
     for(int j=0;j<MASKW;j++)for(U b=needA.m[j];b;b&=b-1)ca[nca++]=countr_zero(b)+64*j;}
    const int m=max(ncc,nca);
    // Cells needing a column and cells needing a row, interleaved, rarest values first.
    auto covered=[&](const L&gA,const L&gC){
      for(int i=0;i<m;i++){
        if(i<ncc&&!(gC&inc[1][cc[i]]).any())return false;
        if(i<nca&&!(gA&inc[0][ca[i]]).any())return false;
      }
      return true;
    };
    // Every value of diagonal dl lies in a placed row or in a row of gA, and in a placed column or in a column of gC.
    auto dcells=[&](int dl,const L&gA,const L&gC){
#if DIAGCELLS
      const int*v=codes[gmap[2][dl]].i;
      for(int k=0;k<6;k++){
        int y=v[k];
        if(!(rows.m[y>>6]>>(y&63)&1)&&!(gA&inc[0][y]).any())return false;
        if(!(cols.m[y>>6]>>(y&63)&1)&&!(gC&inc[1][y]).any())return false;
      }
#endif
      return true;
    };
    alignas(64) U svw[8*LW]{};
    {LIt<LW> it(diags);for(int u;(u=it.next())>=0;){drel(u);L ga=A&crD[0][u],gc=C&crD[1][u];if(covered(ga,gc)&&dcells(u,ga,gc))svw[u>>6]|=1ULL<<(u&63);}}
    L sv=L::load(svw);
    alignas(64) U kw[8*LW]{};
    L gA=L::zero(),gC=gA;
    LIt<LW> iu(sv);
    for(int u;(u=iu.next())>=0;){
      L t=sv&sepD[u]&above[u];
      if(!t.any())continue;
      L au=A&crD[0][u],cu=C&crD[1][u];
      LIt<LW> iw(t);
      for(int w;(w=iw.next())>=0;){
        L pa=au&crD[0][w],pc=cu&crD[1][w];
        if(covered(pa,pc)&&dcells(u,pa,pc)&&dcells(w,pa,pc)){kw[u>>6]|=1ULL<<(u&63);kw[w>>6]|=1ULL<<(w&63);gA=gA|pa;gC=gC|pc;}
      }
    }
    L kD=L::load(kw);
    if(!kD.any())return false;
    diags=kD;A=gA;C=gC;cand=cand&(isRow?gA:gC);
    return true;
  }
  template<int stage> void dfs(int h,int v,Mask rows,Mask cols,L A,L C,L diags,L cand,bool isRow){
   int depth=stage<3?stage:h+v-2;
   ++nodes;visits[depth]++;
   int y=h+isRow,x=v+!isRow;
   int open=(31&~((1<<(y-1))-1))|((31&~((1<<(x-1))-1))<<5);
   if(depth>=FILTER_DEPTH&&!filter(rows,cols,A,C,diags,cand,isRow)){++dpruned;return;}
   const int own=isRow?0:1;
   LIt<LW> ic(cand);
   for(int idx;(idx=ic.next())>=0;){
      int g=gmap[own][idx];
      rel(own,idx);
      L d=diags&rD[own][idx];
      if(!d.any())continue;
      if(depth<2){
        L so=rS[own][idx]&(isRow?A:C);
        L cr=(isRow?C:A)&rO[own][idx];
        const L&a=isRow?so:cr,&c=isRow?cr:so;
        if(!lmatch(d))continue;
        Mask m=codes[g].mask;
        Mask R=isRow?rows|m:rows,T=isRow?cols:cols|m;
        int cell[8];
        auto pull=[&](Mask need,int start,int top){
           for(int part=0;part<MASKW;part++){
             U cells=need.m[part];
             while(cells){
               cell[start++]=countr_zero(cells)+64*part;
               if(start==top)return;
               cells&=cells-1;
             }
           }
           assert(false);
        };
        if(depth){
            pull(R&~T,0,4);pull(T&~R,4,8);
        }else pull(isRow?(R&~T):(T&~R),0,8);
        // Sets (and their universes) counted for cells 0..3 and 4..7.
        const int uf=depth||isRow?1:0,us=depth||!isRow?0:1;
        const L&first=uf?c:a,&second=us?c:a;
        alignas(16) uint16_t cs[8];
        for(int i=0;i<4;i++)cs[i]=(inc[uf][cell[i]]&first).size();
        for(int i=4;i<8;i++)cs[i]=(inc[us][cell[i]]&second).size();
        __m128i test=_mm_minpos_epu16(_mm_load_si128((const __m128i*)cs));
        int score=_mm_cvtsi128_si32(test);
        if(!(score&65535))continue;
        int k=score>>16;
        bool which=depth?k>=4:!isRow;
        L choice=inc[which?0:1][cell[k]]&(which?a:c);
        (isRow?row[h]:col[v])=m;
        dfs<(stage<3?stage+1:3)>(y,x,R,T,a,c,d,choice,which);
        continue;
      }
      int count=d.size();
      if(count<2)continue;
      Mask m=codes[g].mask;
      Mask R=isRow?rows|m:rows,T=isRow?cols:cols|m;
      auto ok=[&](Mask need,const L&can,int X){
        const L*I=inc[X];
        for(int j=0;j<MASKW;j++){
          U bits=need.m[j];while(bits){
             int l=countr_zero(bits)+64*j;
             if(!(can&I[l]).any())return false;
             bits&=bits-1;
          }
        }
        return true;
      };
      L a,c;
      int du=-1,dw=-1,dz=-1;
      if(count<=3){
         LIt<LW> t(d);du=t.next();dw=t.next();
         if(count==3)dz=t.next();
      }
      auto good=[&](int X){
         const L&cu=crD[X][du],&cw=crD[X][dw];
         L gd=cu&cw;
         if(dz>=0)gd=gd|((cu|cw)&crD[X][dz]);
         return gd;
      };
      if(isRow){
         c=C&rO[0][idx];
         if(count<=3)c=c&good(1);
         if(!ok(R&~T,c,1))continue;
         a=rS[0][idx]&A;
         if(count<=3)a=a&good(0);
         if(!ok(T&~R,a,0))continue;
      }else{
         a=A&rO[1][idx];
         if(count<=3)a=a&good(0);
         if(!ok(T&~R,a,0))continue;
         c=rS[1][idx]&C;
         if(count<=3)c=c&good(1);
         if(!ok(R&~T,c,1))continue;
      }
      int best=INT_MAX;
      L choice;bool which;
      // Same choice as the scan in Engine<K>::dfs: first cell with the smallest count.
      auto cover=[&](Mask need,const L&can,bool direction,int X){
         const L*I=inc[X];
         for(int l=0;l<MASKW;l++){
           U part=need.m[l];
           while(part){
              int i=countr_zero(part)+l*64;part&=part-1;
              if(best>1){
                L q=can&I[i];
                int n=q.size();
                if(n<best)best=n,choice=q,which=direction;
              }else return;
           }
         }
      };
      if(isRow){
         cover(R&~T,c,false,1);cover(T&~R,a,true,0);
      }else{cover(T&~R,a,true,0);cover(R&~T,c,false,1);}
      if(!lmatch(d))continue;
      (isRow?row[h]:col[v])=m;
      if(depth==3&&!lpossible(d,open))continue;
      if(open){
        assert(best!=INT_MAX);
        dfs<(stage<3?stage+1:3)>(y,x,R,T,a,c,d,choice,which);
      }else{
        vector<Mask>D;
        LIt<LW> it(d);for(int j;(j=it.next())>=0;)D.push_back(codes[gmap[2][j]].mask);
        verify(D);
      }
   }
  }
};
template<int LW> void runLocal(const int*la,int na,const int*lc,int nc,const int*ld,int nd,int sz,int sel,int vr,int vc){
  static Local<LW>*eng=new Local<LW>;
  eng->run(la,na,lc,nc,ld,nd,sz,sel,vr,vc);
}
