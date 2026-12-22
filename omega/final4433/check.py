"""Full integer check of the certificates for g4433 and l4433."""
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
    assert sorted(len(c)for c in cells if len(c)>2)==[3,3,4,4]
    for j in range(14):
        assert sorted(u for c,ls in zip(cells,inc)if j in ls for u in c)==[0,1,2,3,4,5,6,7,8,9,9]
    return cells

@lru_cache(maxsize=1024)
def expand(ranks,L,b):
    # The exponents of u_0,...,u_9 are digits in base 8. The total
    # degree is ≤ 5, so adding the codes produces no carries.
    a={0:1}
    for r in ranks:
        t=defaultdict(int)
        for u,w in a.items():
            t[u]+=w*b[r]
            for i in range(r,L):t[u+8**i]+=w
        a=t
    return tuple(a.items())

def verify(cells,order,cert,L=10,b=base):
    assert sorted(order)==list(range(10))
    assert type(cert) is list and cert
    weights={}
    for row in cert:
        assert type(row) is list and len(row)==13 and all(type(z)is int for z in row)
        i,*v=row
        assert 0<=i<=L and i not in weights
        weights[i]=[-sum(v),*v[:10],0,*v[10:]]
    total=defaultdict(int)
    for c,ls in zip(cells,inc):
        ranks=tuple(sorted(order.index(x)for x in c))
        word=expand(ranks,L,b)
        for i,v in weights.items():
            coeff=sum(v[j]for j in ls)
            if not coeff:continue
            add=8**(i-1)if i else 0
            for u,w in word:
                total[u+add]+=w*coeff
    assert total[0]>0 and min(total.values())>=0

def main():
    directory=Path('../unit10')
    grids=[parse(row)for row in (directory/'g4433').open()]
    assert len(grids)==2504
    orders=(directory/'l4433').read_text().splitlines()
    assert len(orders)==527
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
