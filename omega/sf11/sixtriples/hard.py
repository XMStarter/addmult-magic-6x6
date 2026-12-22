"""Exact certificates for the remaining orders. The model is that of sf11/seven."""
import gzip,json
from functools import lru_cache
from collections import defaultdict
from pathlib import Path
if not __debug__:
    raise RuntimeError("assert checks must be enabled")

base=(21,19,17,15,13,11,9,7,5,3,2)
inc=[]
for i in range(6):
    for j in range(6):
        lines=[i,6+j]
        if i==j:lines.append(12)
        if i+j==5:lines.append(13)
        inc.append(lines)

from itertools import combinations_with_replacement
lines=[tuple(p for p,ls in enumerate(inc)if j in ls)for j in range(14)]
touch=[tuple(ls+[14]*(3-len(ls))) for ls in inc]
assert all(len(j)==6 for j in lines) and all(len(t)==3 for t in touch)
# Table of the monomials of degree up to 4, common to all substitutions.
suffix=[0]+[8**i for i in range(11)]
slots={sum(suffix[j]for j in t):i for i,t in enumerate(combinations_with_replacement(range(12),4))}
assert len(slots)==1365 and slots[0]==0
@lru_cache(maxsize=384)
def expand(ranks,L,b,changes):
    # The exponents of u_0,...,u_10 are digits in base 8. The total
    # degree is ≤ 4, so adding the codes produces no carries.
    a={0:1}
    for r in ranks:
        coeff=[int(i>=r)for i in range(L)]
        for x,y in changes:coeff[y]+=coeff[x]
        t=defaultdict(int)
        for u,w in a.items():
            t[u]+=w*b[r]
            for i,c in enumerate(coeff):
                if c:t[u+8**i]+=c*w
        a=t
    return tuple(tuple((slots[u+add],w)for u,w in a.items())for add in suffix)

def verify(cells,order,cert,L=11,b=base,changes=()):
    assert sorted(order)==list(range(11))
    assert type(cert) is list and cert
    if cert[0] in ('quad','fall'):
        assert not changes
        vals=defaultdict(int)
        for rec in cert[1:]:
            assert type(rec) is list and len(rec)==14 and all(type(x)is int for x in rec)
            a,d,*v=rec
            assert 0<=a<=L and 0<=d<=L
            v=[-sum(v),*v[:10],0,*v[10:]]
            extra=tuple(h for h in (a,d)if h)
            for cell,ids in zip(cells,inc):
                coeff=sum(v[x]for x in ids)
                if coeff==0:continue
                cur={():coeff}
                # Multiply by both gap variables, then by the primes.
                for h in extra:
                    new=defaultdict(int)
                    for e,z in cur.items():
                        new[tuple(sorted(e+(h,)))]+=z
                        if cert[0]=='fall':new[e]+=e.count(h)*(2 if h<=9 else 1)*z
                    cur=new
                for p in cell:
                    r=order.index(p)
                    new=defaultdict(int)
                    for e,z in cur.items():
                        new[e]+=z*b[r]
                        for h in range(r+1,L+1):
                            new[tuple(sorted(e+(h,)))]+=z
                            if cert[0]=='fall':new[e]+=e.count(h)*(2 if h<=9 else 1)*z
                    cur=new
                for e,z in cur.items():vals[tuple(sorted(e))]+=z
        assert vals[()]>0 and min(vals.values())>=0
        return
    if cert[0]=='cut':
        _,a,c,x,y=cert
        assert type(a)is type(c)is int and 0<=a<c<L
        verify(cells,order,x,L,b,changes+((a,c),))
        verify(cells,order,y,L,b,changes+((c,a),))
        return
    if cert[0]=='min':
        assert not changes
        assert len(cert)==3 and L>0
        # q_{L-1} either equals the current lower bound
        # or is at least the next prime. In the first case
        # the number of free variables is reduced by one.
        verify(cells,order,cert[1],L-1,b)
        p=b[L-1]+1
        while any(p%d==0 for d in range(2,p)):p+=1
        upper=tuple(p+2*(L-1-j)for j in range(L))+b[L:]
        verify(cells,order,cert[2],L,upper)
        return
    weights={}
    for row in cert:
        assert type(row) is list and len(row)==13 and all(type(z)is int for z in row)
        i,*v=row
        assert 0<=i<=L and i not in weights
        weights[i]=[-sum(v),*v[:10],0,*v[10:],0]
    total=[0]*len(slots)
    ranks=[order.index(i)for i in range(11)]
    for c,(row,col,diag) in zip(cells,touch):
        word=expand(tuple(sorted(ranks[x]for x in c)),L,b,changes)
        for i,v in weights.items():
            coeff=v[row]+v[col]+v[diag]
            if coeff:
                for pos,w in word[i]:
                    total[pos]+=w*coeff
    assert total[0]>0 and min(total)>=0

