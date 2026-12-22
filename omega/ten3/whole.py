from itertools import combinations, combinations_with_replacement, product
from collections import Counter
import json
from functools import lru_cache
a='0123456789'
def convert(X):
    L=[X[j:j+6] for j in range(0,36,6)]+[X[j::6]for j in range(6)]+[X[::7],X[5:31:5]]
    assert all(sorted(''.join(row))==sorted('01234567899')for row in L)
    return L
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
    order={a[n]:9-k for k,n in enumerate(o)}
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
        assert all(type(u)==int and 0<=u<10 for u in e)
        assert len(x)==14 and sum(x)==0 and all(type(y)==int for y in x)
        for m,w in W.items():
            v=sum(u*t for u,t in zip(x,w))
            if v: Z[tuple(sorted(m+tuple(e)))]+=v
    assert min(Z.values())>=0 and max(Z.values())>0
