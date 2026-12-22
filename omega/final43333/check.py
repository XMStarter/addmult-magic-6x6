"""Full integer check of the certificates for g43333 and l43333."""
import gzip,json
from functools import lru_cache
from collections import defaultdict
from pathlib import Path
if not __debug__:
    raise RuntimeError("assert checks must be enabled")

base=(19,17,15,13,11,9,7,5,3,2)
inc=[]
for i in range(6):
    for j in range(6):
        lines=[i,6+j]
        if i==j:lines.append(12)
        if i+j==5:lines.append(13)
        inc.append(lines)

def parse(row):
    d,*fields=row.split()
    assert d=='10' and len(fields)==36 and '_' in fields
    cells=[tuple(sorted(map(int,w)))if w!='_'else () for w in fields]
    assert len(set(cells))==36
    assert sorted(len(c)for c in cells if len(c)>2)==[3,3,3,3,4]
    for j in range(14):
        assert sorted(u for c,ls in zip(cells,inc)if j in ls for u in c)==[0,1,2,3,4,5,6,7,8,9,9]
    return cells

@lru_cache(maxsize=512)
def expand(ranks,L,b,changes):
    # The exponents of u_0,...,u_9 are digits in base 8. The total
    # degree is ≤ 5, so adding the codes produces no carries.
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
    return tuple(a.items())

def verify(cells,order,cert,L=10,b=base,changes=()):
    assert sorted(order)==list(range(10))
    assert type(cert) is list and cert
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
    if cert[0]=='parity':
        assert len(cert)==1 and L<10 and b[-1]==2 and order[-1]==9
        parity={sum(9 in c for c,ls in zip(cells,inc)if j in ls)%2 for j in range(14)}
        assert parity=={0,1}
        return
    weights={}
    for row in cert:
        assert type(row) is list and len(row)==13 and all(type(z)is int for z in row)
        i,*v=row
        assert 0<=i<=L and i not in weights
        weights[i]=[-sum(v),*v[:10],0,*v[10:]]
    total=defaultdict(int)
    for c,ls in zip(cells,inc):
        ranks=tuple(sorted(order.index(x)for x in c))
        word=expand(ranks,L,b,changes)
        for i,v in weights.items():
            coeff=sum(v[j]for j in ls)
            if not coeff:continue
            add=8**(i-1)if i else 0
            for u,w in word:
                total[u+add]+=w*coeff
    assert total[0]>0 and min(total.values())>=0

def main():
    directory=Path('../unit10')
    orders=(directory/'l43333').read_text().splitlines()
    needed={int(x.split()[0])-1 for x in orders}
    grids=[]
    for i,raw in enumerate((directory/'g43333').open()):
        grid=parse(raw)
        grids.append(grid if i in needed else None)
    assert len(grids)==46689
    assert len(orders)==18655
    n=0
    seen=set()
    for raw in gzip.open('proof.gz','rt'):
        i,encoded=raw.split()
        i=int(i)
        assert i not in seen and 1<=i<=len(orders)
        seen.add(i)
        index,k,*order=map(int,orders[i-1].split())
        assert k==10 and 1<=index<=len(grids)
        verify(grids[index-1],order,json.loads(encoded))
        n+=1
    print(f'grids={len(grids)} orders={len(orders)} verified={n} left={len(orders)-n}',flush=True)
    assert n==len(orders)
if __name__=='__main__':main()
