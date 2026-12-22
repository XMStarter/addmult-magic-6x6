from itertools import combinations,combinations_with_replacement
from collections import Counter
import json

def parse(l):
    n,*s=l.split()
    n=int(n)
    assert n in (9,10,11)
    y=[tuple(int(a,11) for a in t if a!='_')for t in s]
    assert len(set(y))==36 and all(tuple(sorted(t))==t for t in y)
    assert sorted(len(g) for g in y if len(g)>=3)==[3,3]
    rows=[y[6*i:6*i+6] for i in range(6)]
    cols=[y[i::6] for i in range(6)]
    lines=rows+cols+[y[::7],y[5:31:5]]
    for r in lines:
        assert sorted(sum((list(g) for g in r),[]))==sorted(list(range(n))+list(range(2*n-11,n)))
    t,u=[g for g in y if len(g)==3]
    return n,lines,(t,u)

def dom(order,triples):
    a,b=(sorted(order.index(i) for i in t) for t in triples)
    if all(i<=j for i,j in zip(a,b)):return 0
    if all(i>=j for i,j in zip(a,b)):return 1
    return -1
