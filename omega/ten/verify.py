"""Purely integer check of the certificates for the selected orders."""
from itertools import combinations
from collections import Counter
import json
from math import prod
import sys
n=10
primes=[i for i in range(2,30) if all(i%d for d in range(2,i))][::-1]
assert len(primes)==n
lines=[list(range(i*6,i*6+6)) for i in range(6)]+[list(range(i,36,6))for i in range(6)]+[list(range(0,36,7)),list(range(5,31,5))]

def parse(grid):
    d,*cells=grid.split()
    assert d==str(n) and len(cells)==36 and len(set(cells))==36
    cells=[c.replace('_','')for c in cells]
    assert all(''.join(sorted(''.join(cells[i] for i in line)))=='01234567899' for line in lines)
    assert max(map(len,cells))==5 and len([1 for c in cells if len(c)>2])<=4
    return cells

def problem(grid,order):
    assert sorted(order)==list(range(n))
    cells=[sorted(order.index(int(v)) for v in x) for x in grid]
    high=[p for p,x in enumerate(cells) if len(x)>2]
    allterms=[]
    for line in lines:
        terms=[]
        for p in line:
            terms.extend((1,t)for t in combinations(cells[p],2))
            if p in high:terms.append((1,(n+high.index(p),)))
        allterms.append(terms)
    # The additional forms are always nonpositive.
    for j,p in enumerate(high):
        x=cells[p]
        for a,b in combinations(range(len(x)),2):
            c=prod(primes[x[u]] for u in range(len(x)) if u not in (a,b))-1
            allterms.append([(c,(x[a],x[b])),(-1,(n+j,))])
    for i,p in enumerate(high):
        for j,q in enumerate(high):
            if p==q:continue
            u,v=cells[p],cells[q]
            if len(u)>=len(v) and all(a<=b for a,b in zip(u,v)):
                allterms.append([(-1,(n+i,)),(1,(n+j,))])
    return allterms

def verify(data,order,cert):
    forms=problem(data,order)
    assert len(cert) in (1,n)
    P=Counter()
    for r,row in enumerate(cert):
        assert len(row)==len(forms) and all(type(z)==int for z in row)
        assert not sum(row[:14]) and min(row[14:])>=0
        e=() if len(cert)==1 else (r,)
        for weight,form in zip(row,forms):
            if not weight:continue
            for c,t in form:
                if len(t)==1:P[t+e]+=c*weight
                else:
                    for i in range(t[0],n):
                        for j in range(t[1],n):
                            P[tuple(sorted((i,j)+e))]+=c*weight
    assert min(P.values())>=0 and max(P.values())>0

if __name__=='__main__':
    grids=[parse(l) for l in open('peak')]
    orders=open('orders').readlines()
    proof=open('proof').readlines()
    assert len(orders)==len(proof)
    counts=Counter()
    for line,entry in zip(orders,proof):
        i,k,*order=map(int,line.split())
        assert k==10 and 1<=i<=len(grids)
        cert=json.loads(entry)
        verify(grids[i-1],order,cert)
        counts[len(cert)]+=1
    print(len(grids),len(orders),counts)
