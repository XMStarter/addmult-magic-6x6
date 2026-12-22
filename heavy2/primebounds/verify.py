"""Check of the three remaining orders using lower bounds on the primes."""
from collections import Counter
from itertools import combinations
from pathlib import Path
import json
import sys
HERE = Path(__file__).resolve().parent
BASE = Path(sys.argv[1]) if len(sys.argv)>1 and Path(sys.argv[1]).is_dir() else HERE.parent
sys.path.insert(0,str(BASE))
from model import parse

PRIMES = [n for n in range(2,32) if all(n%d for d in range(2,n))]
assert len(PRIMES)==11

def verify(data,order,cert):
    n,lines,triples=data
    assert n==11 and sorted(order)==list(range(n)) and len(cert) in (1,11)
    assert len(triples)==2
    # For T_0 and T_1 the separate positive variables 11 and 12 are used.
    poly=Counter()
    for h,row in enumerate(cert):
        assert len(row)==20 and all(type(z)==int for z in row)
        assert sum(row[:14])==0 and min(row[14:])>=0
        mult=() if len(cert)==1 else (h,)
        def term(indices,c):
            poly[tuple(sorted(mult+indices))]+=c
        def pair(i,j,c):
            # X at position i in decreasing order is d_i+...+d_10.
            for a in range(i,n):
                for b in range(j,n):
                    term((a,b),c)
        for line,c in zip(lines,row):
            for word in line:
                for u,v in combinations(word,2):
                    pair(order.index(u),order.index(v),c)
                if len(word)==3:
                    term((11+triples.index(word),),c)
        for t,word in enumerate(triples):
            i,j,k=sorted(order.index(u) for u in word)
            for s,(u,v,w) in enumerate([(i,j,k),(j,k,i),(i,k,j)]):
                c=row[14+3*t+s]
                # Subtract c*(T_t-(p_min-1) X_u X_v) >= 0.
                pair(u,v,c*(PRIMES[10-w]-1))
                term((11+t,),-c)
    assert poly and min(poly.values())>=0 and max(poly.values())>0
    return sum(c>0 for c in poly.values())

if __name__=='__main__':
    grids=(BASE/'g11').read_text().splitlines()
    orders=(BASE/'p11').read_text().splitlines()
    for pos in [83949,104999,112749]:
        i,*order=map(int,orders[pos-1].split())
        cert=json.loads((HERE/(str(pos)+'.json')).read_text())
        count=verify(parse(grids[i-1]),order,cert)
        print(f'{pos} grid {i} degree {2 if len(cert)==1 else 3} positive {count} OK')
