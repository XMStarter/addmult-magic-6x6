from itertools import combinations, combinations_with_replacement, product
from collections import Counter
import json
from functools import lru_cache
import sys
a='ab1234567'
def grid():
    G=[None]
    for line in open('both'):
        k,s=line.split(maxsplit=1);n=int(k)
        X=[q.strip('-') for q in s.split()]
        assert len(set(X))==len(X)==36
        L=[X[j:j+6] for j in range(0,36,6)]+[X[j::6]for j in range(6)]+[X[::7],X[5:31:5]]
        assert all(sorted(''.join(row))==sorted('aabb1234567')for row in L)
        G.append((n,L))
    assert len(G)==17010
    return G
def variants(file='survive'):
    G=grid()
    for line in open(file):
        k,src,*o=map(int,line.split())
        n,g=G[k]
        assert n==src and sorted(o)==list(range(9))
        yield k,g,o
@lru_cache(None)
def expand(s):
    d=Counter()
    for r in range(2,len(s)+1):
        for ls in combinations(s,r):
            for m in product(*(range(0,i+1) for i in ls)):
                d[tuple(sorted(m))]+=1
    return d
def build(g,o):
    W={}
    order={a[n]:8-k for k,n in enumerate(o)}
    for j,L in enumerate(g):
        for c in L:
            if len(c)<2:continue
            for m,w in expand(tuple(sorted(order[x]for x in c))).items():
                if m not in W: W[m]=[0]*14
                W[m][j]+=w
    return W
def check(g,o,proof):
    W=build(g,o)
    Z=Counter()
    for e,x in proof:
        assert all(type(u)==int and 0<=u<9 for u in e)
        assert len(x)==14 and sum(x)==0 and all(type(y)==int for y in x)
        for m,w in W.items():
            v=sum(u*t for u,t in zip(x,w))
            if v: Z[tuple(sorted(m+tuple(e)))]+=v
    assert min(Z.values())>=0 and max(Z.values())>0
if __name__=='__main__':
    if not __debug__:raise RuntimeError('Assertions required')
    hist=Counter()
    for i,((k,g,o),s) in enumerate(zip(variants(),open('proof'),strict=True),1):
        p=json.loads(s)
        assert p is not None
        check(g,o,p);hist[max(len(t) for t,x in p)]+=1
    print(i,hist)
