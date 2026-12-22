"""Check of the exact sign of all coefficients for a given order."""
from itertools import combinations
from collections import Counter
import json
from math import prod
from pathlib import Path
import sys
n=11
B=[i for i in range(2,32) if all(i%d for d in range(2,i))][::-1]
assert len(B)==n
lineids=[]
for i in range(36):
    L=[i//6,6+i%6]
    if i%7==0:L.append(12)
    if i//6+i%6==5:L.append(13)
    lineids.append(L)

def parse(row,idx):
    k,*cells=row.split()
    assert k=='11' and len(cells)==36 and len({''.join(sorted(c)) for c in cells})==36
    cells=[tuple(int(v,11) for v in c.replace('_',''))for c in cells]
    assert sorted(len(c) for c in cells if len(c)>2)==[3,3,4]
    for i in range(14):
        assert sorted(b for c,J in zip(cells,lineids)if i in J for b in c)==list(range(n))
    return cells

def prepare(data,order):
    assert sorted(order)==list(range(n))
    ix=[order.index(i)for i in range(n)]
    W=[]
    high=[]
    for c,J in zip(data,lineids):
        if len(c)<2:continue
        s=sorted(ix[v]for v in c)
        W.append((J,list(combinations(s,2))))
        if len(c)>2:
            high.append((J,s))
    ctype=[]
    for j,(_,s) in enumerate(high):
        for a,b in combinations(range(len(s)),2):
            c=prod(B[v]for p,v in enumerate(s)if p!=a and p!=b)-1
            ctype.append((j,s[a],s[b],c))
    move=[]
    for i,(_,a)in enumerate(high):
        for j,(_,b)in enumerate(high):
            if i!=j and len(a)>=len(b) and all(x<=y for x,y in zip(a,b)):
                move.append((i,j,prod(B[x]for x in a[len(b):])))
    return W,high,ctype,move

def test(problem,entry,changes=()):
    W,high,ctype,move=problem
    assert len(entry) in (1,11)
    coefficients=Counter()
    for r,v in enumerate(entry):
        assert len(v)==14+len(ctype)+len(move) and all(type(z)==int for z in v)
        assert not sum(v[:14]) and min(v[14:])>=0
        Q=[[0]*11 for _ in range(11)]
        for J,pairs in W:
            x=sum(v[i] for i in J)
            if x:
                for a,b in pairs:Q[a][b]+=x
        H=[sum(v[i]for i in J)for J,_ in high]
        p=14
        for j,a,b,c in ctype:
            z=v[p];p+=1
            Q[a][b]+=z*c
            H[j]-=z
        for a,b,c in move:
            z=v[p];p+=1
            H[a]-=z
            H[b]+=z*c
        assert min(H)>=0
        for a in range(11):
            for b in range(1,11):Q[a][b]+=Q[a][b-1]
        for a in range(1,11):
            for b in range(11):Q[a][b]+=Q[a-1][b]
        free=set()
        for weak,other in changes:
            free.add(weak)
            # Substitute d_weak=e_weak+d_other, a row and a column of the matrix.
            assert len(entry)==1
            for b in range(11):Q[other][b]+=Q[weak][b]
            for a in range(11):Q[a][other]+=Q[a][weak]
        if len(entry)==1:
            strict=max(H)>0
            for a in range(11):
                for b in range(a+1):
                    q=Q[a][b]+(Q[b][a]if b!=a else 0)
                    assert q>=0
                    strict|=q>0 and a not in free and b not in free
            assert strict
            return
        for a in range(11):
            for b in range(11):
                if Q[a][b]:coefficients[tuple(sorted((a,b,r)))]+=Q[a][b]
        for j,t in enumerate(H):coefficients[(r,11+j)]+=t
    assert min(coefficients.values())>=0 and max(coefficients.values())>0

def check(problem,entry,changes=()):
    if len(entry)==4:
        i,j,a,b=entry
        assert 0<=i<j<11
        check(problem,a,changes+((i,j),))
        check(problem,b,changes+((j,i),))
        return 'split'
    test(problem,entry,changes)
    return 'quadratic' if len(entry)==1 else 'cubic'

def test_shift(cells,order,cert):
    from itertools import product
    base=(20,18,16,14,12,10,8,6,4,2,1)
    if cert[0]=='s':
        cases=[(11,base)]
    elif cert[0]=='min':
        cases=[(10,base),(10,tuple(range(22,0,-2))),(11,tuple(range(24,2,-2)))]
    else:raise ValueError(cert[0])
    assert len(cert)==1+len(cases)
    for (L,B),C in zip(cases,cert[1:]):
        assert len(C)==L+1
        for row in C:
            assert len(row)==14 and all(type(x)==int for x in row) and sum(row)==0
        total=Counter()
        for cell,ids in zip(cells,lineids):
            forms=[sum(row[i]for i in ids)for row in C]
            if not any(forms):continue
            ranks=[order.index(x)for x in cell]
            # In this check the cells are expanded in the q themselves, including the constant and linear terms.
            P=Counter({():1})
            for i in ranks:
                Q=Counter()
                for m,w in P.items():
                    Q[m]+=w*(1+B[i])
                    for j in range(i,L):
                        Q[tuple(sorted(m+(j,)))]+=w
                P=Q
            for k,c in enumerate(forms):
                if not c:continue
                suffix=(k-1,) if k else ()
                for m,v in P.items():
                    total[tuple(sorted(m+suffix))]+=c*v
        assert min(total.values())>=0 and total[()]>0

def run():
    import gzip
    grids=[parse(l,i)for i,l in enumerate(open('input'))]
    assert len(grids)==368
    counts=Counter()
    with gzip.open('proof.gz','rt') as proof:
        for i,(l,s) in enumerate(zip(open('orders'),proof,strict=True),1):
            g,k,*order=map(int,l.split())
            assert k==11 and 1<=g<=len(grids)
            entry=json.loads(s)
            assert entry,(i,g)
            try:
                spec=prepare(grids[g-1],order)
                if isinstance(entry[0],str):
                    test_shift(grids[g-1],order,entry)
                    method=entry[0]
                else:method=check(spec,entry)
            except Exception:
                print(i,g)
                raise
            counts[method]+=1
    assert sum(counts.values())==57300
    print(len(grids),sum(counts.values()),counts,'OK')
if __name__=='__main__':run()
