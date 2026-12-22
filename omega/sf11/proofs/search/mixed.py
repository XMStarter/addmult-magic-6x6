from lower import *
from itertools import combinations_with_replacement,product
from functools import lru_cache

TR=list(combinations_with_replacement(range(11),3))
def split(spec,o):
    lines=[]
    big=set()
    for line in spec[1]:
        out=[tuple(sorted(o.index(w) for w in m)) for h in line for k in range(2,len(h)+1)for m in combinations(h,k)]
        lines.append(out)
        for t in out:
            if len(t)>=3:
                for i in range(11):big.add(tuple(sorted(t+(i,))))
    return lines,sorted(big,key=lambda v:(len(v),v))
def dominates(a,b):
    if len(a)<len(b):return 0
    rem=list(a)
    for x in reversed(b):
        for j in range(len(rem)-1,-1,-1):
            if rem[j]<=x:
                rem.pop(j)
                break
        else:return 0
    return prod(PRIMES[10-x]-1 for x in rem)

def edges(big):
    # Edges from a to smaller elements, economical subset
    for i,a in enumerate(big):
        free=set()
        for b in big[i+1:]:
            if len(b)>len(a):break
            if all(x<=y for x,y in zip(a,b)) and not any(all(x<=y for x,y in zip(c,b))for c in free):
                free.add(b)
                yield a,b,1
        for b in sorted(set(combinations(a,len(a)-1))):
            if len(b)==3 or b in big:
                yield a,b,dominates(a,b)
