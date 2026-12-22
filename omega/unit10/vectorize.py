from pathlib import Path
src=Path('../ten2/order.cpp').read_text().replace('#include "base.h"','#include "../ten2/base.h"')
src=src.replace('#include "double.hpp"',Path('../ten2/double.hpp').read_text())
src=src.replace('cmp[1024][1024],fut[1024][1024],fast;', 'cmp[59049],fut[59049],fast,excludeSelf;\nint key[1024];\nalignas(64) unsigned char orderMask[4][64];')
src=src.replace('numer[1024][1024]','numer[59049]')
src=src.replace('numer[cut[b]][cut[a]]','numer[key[cut[b]]+key[cut[a]]]')
src=src.replace('cmp[cut[a]][t]','cmp[key[cut[a]]+key[t]]').replace('fut[cut[a]][t]','fut[key[cut[a]]+key[t]]')
a=src.index('B comparisons(');b=src.index('int order[',a)
src=src[:a]+'''inline B comparisons(D x){
 __m512i u=_mm512_broadcast_i32x4(x);
 auto bits=[&](int i)->uint64_t{
    return _mm512_cmple_epi8_mask(u,_mm512_shuffle_epi8(u,_mm512_load_si512(orderMask[i])));
 };
 return _mm256_set_epi64x(bits(3),bits(2),bits(1),bits(0))&excludeSelf;
}
'''+src[b:]
src=src.replace('int Q[36];iota','''for(int i=0;i<16;i++){
   for(int j=0;j<16;j++)orderMask[i/4][16*(i%4)+j]=i;
   if(i<14)((uint16_t*)&excludeSelf)[i]=0x3fff&~(1u<<i);
 }
 for(int i=1,j=1;i<1024;i*=2,j*=3)key[i]=j;
 for(int i=1;i<1024;i++)key[i]=key[i&(i-1)]+key[i&-i];
 int Q[36];iota''')
a=src.index('   B diagonals')
b=src.index(' fast=B{};',a)
src=src[:a]+'''   B diagonals=_mm256_set1_epi8(-1);
   int high[10],n=0;
   for(unsigned q=1023^t;q;q&=q-1){
      unsigned r=t|(q&-q);diagonals=diagonals&fut[2*key[r]];high[n++]=key[r];
   }
   D tmp[1024];tmp[0]=D{};
   for(unsigned s=t&-t;s;s=(s-t)&t){
      D z=tmp[s]=_mm_add_epi8(tmp[s&(s-1)],Z[countr_zero(s)][t]);
      int k=key[s],q=k+key[t];
      B f=cmp[q]=comparisons(z);numer[q]=z;
      for(int j=0;j<n;j++)f=f&fut[k+high[j]];
      if(t==s)f=f&diagonals;
      fut[q]=f;
   }
 }
'''+src[b:]
Path('vector.cpp').write_text(src)
