struct alignas(64) Bits{ U d[232]{};};
Bits allowed[96][64];
void initacc(){
 for(int t=0;t<96;t++){
   for(int s=1;s<64;s++){
     U u=_pdep_u64(s,mono[t]);int l=popcount(u);
     for(int i=0;i<N;i++){
       R p=Duo[i];
       if(cost[l][popcount(p.p&u)][popcount(p.q&u)]==0)
         allowed[t][s].d[i>>6]|=1ull<<(i&63);
     }
   }
 }
}
template<int S,class Action>
inline void shortlist(Bits**b,int n,Action&&act){
 for(int i=0;i<232;i+=8){
    __m512i v[S+1];
    for(int j=0;j<=S;j++)v[j]=_mm512_set1_epi64(-1);
    for(int k=0;k<n;k++){
      auto x=_mm512_load_si512(b[k]->d+i);
      for(int j=S;j>=1;j--)v[j]=(x&v[j])|v[j-1];
      v[0]&=x;
    }
    if(!_mm512_test_epi64_mask(v[S],v[S]))continue;
    alignas(64) U words[8];_mm512_store_si512(words,v[S]);
    for(int k=0;k<8;k++)for(U bits=words[k];bits;bits&=bits-1){
      int j=(i+k)*64+countr_zero(bits);if(j<N)act(j);
    }
 }
}
