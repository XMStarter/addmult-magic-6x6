"""Full substitution of linear forms into all pairs and triples of one scheme."""
from collections import Counter
from itertools import combinations,product
from functools import lru_cache

@lru_cache(maxsize=4096)
def terms(n,indices):
    f=Counter()
    for size in (2,3):
        for subset in combinations(indices,size):
            for word in product(*(range(i,n) for i in subset)):
                f[tuple(sorted(word))]+=1
    return tuple(f.items())

def explicit(record,o,items):
    n,lines,_=record
    assert sorted(o)==list(range(n))
    poly=Counter()
    for mon,c in items:
        assert len(c)==14 and all(type(t)==int for t in c) and sum(c)==0
        assert all(type(i)==int and 0<=i<n for i in mon)
        for t,line in zip(c,lines):
            if not t:continue
            for cell in line:
                indices=tuple(sorted(o.index(v) for v in cell))
                for term,coef in terms(n,indices):
                    poly[tuple(sorted(term+tuple(mon)))]+=t*coef
    assert poly and min(poly.values())>=0 and max(poly.values())>0
    return (len(poly),min(poly.values()),max(poly.values()))
