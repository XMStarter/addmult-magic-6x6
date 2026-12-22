"""Check of the certificates by subtracting lower bounds for the higher terms."""
from math import prod
from collections import Counter
from itertools import combinations
PRIMES=[2,3,5,7,11,13,17,19,23,29,31]
def facts(record,o,mode):
    n,lines,high=record
    assert n==11 and sorted(o)==list(range(11))
    items=[(g,) for g in high]if not mode else [tuple(t for k in range(3,len(g)+1)for t in combinations(g,k)) for g in high]
    terms=sorted(set(t for v in items for t in v))
    by={g:tuple(terms.index(t) for t in u)for g,u in zip(high,items)}
    order=[tuple(sorted(o.index(x)for x in t))for t in terms]
    bounds=[]
    for i,r in enumerate(order):
        for u,v in combinations(r,2):
            c=prod(PRIMES[10-w]-mode for w in r if w not in (u,v))-(1-mode)
            bounds.append((i,u,v,c))
    for i,r in enumerate(order):
        for j,s in enumerate(order):
            if i!=j and len(r)>=len(s) and all(x<=y for x,y in zip(r,s)):
                bounds.append((i,j,None,1))
    return terms,by,bounds

def verify(record,o,proof):
    mode,rows=proof
    assert mode in (0,1) and len(rows) in (1,11)
    terms,by,bounds=facts(record,o,mode)
    f=Counter()
    for rank,row in enumerate(rows):
        assert len(row)==14+len(bounds) and all(type(x)==int for x in row)
        assert sum(row[:14])==0 and min(row[14:])>=0
        mult=() if len(rows)==1 else (rank,)
        def add(m,c):
            f[tuple(sorted(mult+m))]+=c
        def pair(u,v,c):
            for x in range(u,11):
                for y in range(v,11):
                    add((x,y),c)
        for c,line in zip(row,record[1]):
            if c:
                for word in line:
                    for u,v in combinations(word,2):pair(o.index(u),o.index(v),c)
                    if len(word)>=3:
                        for i in by[word]:add((11+i,),c)
        for z,(i,u,v,c) in zip(row[14:],bounds):
            if not z:continue
            add((11+i,),-z)
            if v is None:add((11+u,),z)
            else:pair(u,v,z*c)
    assert min(f.values())>=0 and max(f.values())>0
