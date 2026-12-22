"""All coefficients are checked exactly, without linear programming packages."""
import sys,json,gzip
from collections import Counter
from itertools import combinations,product,zip_longest
from math import prod
from model import parse
if not __debug__:raise RuntimeError('No python -O')

# The primes and X = p-1 are listed from the largest to the smallest.
primes=(31,29,23,19,17,13,11,7,5,3,2)
def lower_terms(high,o):
    terms=sorted(high)
    ranks=[tuple(sorted(o.index(x)for x in t))for t in terms]
    bounds=[]
    for i,r in enumerate(ranks):
        for u,v in combinations(r,2):
            c=prod(primes[w] for w in r if w not in (u,v))-1
            bounds.append((i,u,v,c))
    for i,r in enumerate(ranks):
        for j,s in enumerate(ranks):
            if i!=j and len(r)>=len(s) and all(x<=y for x,y in zip(r,s)):
                bounds.append((i,j,None,1))
    return terms,bounds

# For every i, X_i is expanded as d_i + ... + d_10.
def lower(record,o,rows):
    n,lines,high=record
    assert n==11 and len(rows) in (1,11)
    terms,bounds=lower_terms(high,o)
    f=Counter()
    for rank,row in enumerate(rows):
        assert len(row)==14+len(bounds) and all(type(x)==int for x in row)
        assert sum(row[:14])==0 and min(row[14:])>=0
        mult=() if len(rows)==1 else (rank,)
        quadr=[[0]*11 for i in range(11)]
        for c,line in zip(row,lines):
            if c:
                for word in line:
                    for u,v in combinations(word,2):
                        quadr[o.index(u)][o.index(v)]+=c
                    if len(word)>=3:f[(11+terms.index(word),)+mult]+=c
        for z,(i,u,v,c) in zip(row[14:],bounds):
            if not z:continue
            f[(11+i,)+mult]-=z
            if v is None:f[(11+u,)+mult]+=z
            else:quadr[u][v]+=z*c
        # Two-dimensional partial sums give the coefficients of d_i d_j.
        for i in range(11):
            a=0
            for j in range(11):
                a+=quadr[i][j]
                c=quadr[i][j]=a+(quadr[i-1][j] if i else 0)
                if c:f[tuple(sorted(mult+(i,j)))]+=c
    assert min(f.values())>=0 and max(f.values())>0

# Check of a stronger certificate with exact monomials of degrees 3–6.
def mixed(record,o,rows,inequalities):
    n,lines,_=record
    assert n==11 and len(rows)==n
    f=Counter()
    for i,row in enumerate(rows):
        assert len(row)==14 and all(type(x)==int for x in row) and sum(row)==0
        for c,line in zip(row,lines):
            if c:
                for word in line:
                    for k in range(2,len(word)+1):
                        for t in combinations(word,k):
                            p=tuple(sorted([i]+[o.index(x)for x in t]))
                            f[p]+=c
    for a,b,c,z in inequalities:
        assert all(type(x)==int and 0<=x<11 for x in a+b)
        assert a==sorted(a) and b==sorted(b) and len(a)>=len(b)>=3
        assert type(z)==type(c)==int and z>0 and c>0
        # Find an injection of the positions of b into a that preserves domination in X.
        rest=a.copy()
        for x in reversed(b):
            rest.remove(max(k for k in rest if k<=x))
        assert c<=prod(primes[k]-1 for k in rest)
        f[tuple(a)]-=z
        f[tuple(b)]+=z*c
    d=Counter()
    for m,c in f.items():
        assert len(m)>=3
        if not c:continue
        if len(m)>3:
            assert c>0
            d[m]=c
        else:
            for t in product(*(range(i,n)for i in m)):
                d[tuple(sorted(t))]+=c
    assert min(d.values())>=0 and max(d.values())>0

def check(tag):
    data=[parse(l) for l in open(tag+'.grids')]
    C=Counter()
    with gzip.open(tag+'.gz','rt') as f:
        for s,l in zip_longest(open(tag+'.orders'),f):
            j,*o=map(int,s.split())
            assert 1<=j<=len(data) and sorted(o)==list(range(11))
            p=json.loads(l)
            if p[0]==0:
                assert len(p)==2
                lower(data[j-1],o,p[1])
                C[len(p[1])]+=1
            else:
                assert p[0]=='mixed' and len(p)==3
                mixed(data[j-1],o,p[1],p[2])
                C['mixed']+=1
    print(tag,len(data),sum(C.values()),C,'OK')

if __name__=='__main__':check(sys.argv[1])
