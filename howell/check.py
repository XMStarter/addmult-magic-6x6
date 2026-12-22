"""Check of the certificates with the Python standard library only."""
from collections import defaultdict, Counter
from itertools import zip_longest
import json
from designs import alllines

def verify(k,o,w):
    assert 0<=k<4 and sorted(o)==list(range(12))
    lines=alllines(k)
    # The neighbours of a symbol in the 36 unordered pairs.
    N=[set() for _ in o]
    for line in lines[:6]:
        for u,v in line:
            N[u].add(v)
            N[v].add(u)
    positive={i for i in range(11) if N[o[i]] & N[o[i+1]]}
    assert len(w) in (1,11)
    poly=defaultdict(int)
    # x_{o[j]} = x_{o[11]} - sum_{s>=j} d_s.
    # The terms with x_{o[11]}, which are the same for all lines, cancel.
    for j,c in enumerate(w):
        assert len(c)==14 and all(type(z)==int for z in c)
        assert sum(c)==0
        multiplier=() if len(w)==1 else (j,)
        for weight,line in zip(c,lines):
            if weight==0:
                continue
            for u,v in line:
                for s in range(o.index(u),11):
                    for t in range(o.index(v),11):
                        key=tuple(sorted(multiplier+(s,t)))
                        poly[key]+=weight
    assert min(poly.values())>=0
    assert any(q>0 and set(key)<=positive for key,q in poly.items())

def check():
    stats=Counter()
    seen=set()
    with open('perm.txt') as orders,open('proof.txt') as certs:
        for line,certificate in zip_longest(orders,certs):
            assert line and certificate and line not in seen
            seen.add(line)
            k,*o=map(int,line.split())
            w=json.loads(certificate)
            verify(k,o,w)
            stats[k,2 if len(w)==1 else 3]+=1
    assert len(seen)==847
    for k in range(4):
        print('class',k,'degree 2',stats[k,2],'degree 3',stats[k,3])
    print('all',len(seen),'OK')
if __name__=='__main__':
    check()
