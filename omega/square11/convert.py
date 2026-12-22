from pathlib import Path
import re
for name in ['saturate.cpp','saturate.hpp','tangent2.hpp']:
    s=(Path('../e22')/name).read_text()
    s=s.replace('free[11]','free[16]').replace('[9]','[N]').replace('[10]','[N+1]').replace('<U,10>','<U,N+1>').replace('<10;','<=N;').replace('+10,63','+N+1,127').replace('1u<<9','1u<<N').replace('s<<9','s<<N').replace('low<512','low<=MASK')
    s=s.replace('using V=uint64_t;','''using V=__uint128_t;
#ifndef DIM
#define DIM 11
#endif
constexpr int N=DIM;
static inline int ctz(V x){return uint64_t(x)?countr_zero(uint64_t(x)):64+countr_zero(uint64_t(x>>64));}''')
    s=s.replace('1ull<<54','V(1)<<(7*N)').replace('v>>54','v>>(7*N)').replace('1ull<<(6*','V(1)<<(7*').replace('<<(6*','<<(7*').replace('>>(6*k)&63','>>(7*k)&127').replace('countr_zero(code)/6','ctz(code)/7').replace('r.n>=64','r.n>=128').replace('factors[70]','factors[128]').replace('a[N+1][11]','a[N+1][N+2]')
    s=s.replace('ab1234567','0123456789A').replace('c=="-"','c=="_"')
    s=s.replace('auto&r=t[n++];','assert(n<2400);auto&r=t[n++];').replace('r.factors[r.n++]=i;', 'assert(i<=N && r.n<128);r.factors[r.n++]=i;')
    s=s.replace('Input&t=terms[nr++];','assert(nr<180);Input&t=terms[nr++];')
    Path(name).write_text(s)
