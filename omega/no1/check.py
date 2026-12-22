"""Check of the exact sign of all coefficients for a given order."""
from itertools import combinations
from collections import Counter
import json
from math import prod
from pathlib import Path
import sys
n=10
B=[i for i in range(2,30) if all(i%d for d in range(2,i))][::-1]
assert len(B)==n
lineids=[]
for i in range(36):
    L=[i//6,6+i%6]
    if i%7==0:L.append(12)
    if i//6+i%6==5:L.append(13)
    lineids.append(L)

def parse(row,idx):
    k,*cells=row.split()
    assert k=='10' and len(cells)==36 and len({''.join(sorted(c)) for c in cells})==36
    cells=[tuple(map(int,c.replace('_','')))for c in cells]
    assert sorted(len(c) for c in cells if len(c)>2)==[3,3,3,3] and all(cells)
    for i in range(14):
        assert sorted(b for c,J in zip(cells,lineids)if i in J for b in c)==[0,1,2,3,4,5,6,7,8,9,9]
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
    assert len(entry) in (1,10)
    coefficients=Counter()
    for r,v in enumerate(entry):
        assert len(v)==14+len(ctype)+len(move) and all(type(z)==int for z in v)
        assert not sum(v[:14]) and min(v[14:])>=0
        Q=[[0]*10 for _ in range(10)]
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
        for a in range(10):
            for b in range(1,10):Q[a][b]+=Q[a][b-1]
        for a in range(1,10):
            for b in range(10):Q[a][b]+=Q[a-1][b]
        free=set()
        for weak,other in changes:
            free.add(weak)
            # Substitute d_weak=e_weak+d_other, a row and a column of the matrix.
            assert len(entry)==1
            for b in range(10):Q[other][b]+=Q[weak][b]
            for a in range(10):Q[a][other]+=Q[a][weak]
        if len(entry)==1:
            strict=max(H)>0
            for a in range(10):
                for b in range(a+1):
                    q=Q[a][b]+(Q[b][a]if b!=a else 0)
                    assert q>=0
                    strict|=q>0 and a not in free and b not in free
            assert strict
            return
        for a in range(10):
            for b in range(10):
                if Q[a][b]:coefficients[tuple(sorted((a,b,r)))]+=Q[a][b]
        for j,t in enumerate(H):coefficients[(r,10+j)]+=t
    assert min(coefficients.values())>=0 and max(coefficients.values())>0

def check(problem,entry,changes=()):
    if len(entry)==4:
        i,j,a,b=entry
        assert 0<=i<j<10
        check(problem,a,changes+((i,j),))
        check(problem,b,changes+((j,i),))
        return 'split'
    test(problem,entry,changes)
    return 'quadratic' if len(entry)==1 else 'cubic'


def test_shift(cells,order,cert):
    from itertools import product
    base=(18,16,14,12,10,8,6,4,2,1)
    if cert[0]=='s':
        cases=[(10,base)]
    elif cert[0]=='min':
        cases=[(9,base),(9,tuple(range(20,0,-2))),(10,tuple(range(22,2,-2)))]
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

if __name__=='__main__':
    grids=[parse(l,i)for i,l in enumerate(open('input'))]
    nline=0
    assert len(grids)==1870
    counts=Counter()
    more={int(l.split()[0]):json.loads(l.split()[1]) for l in open('more')} if Path('more').exists()else {}
    with open('proof')as proof:
        for index,l in enumerate(open('orders'),1):
            nline+=1
            i,k,*order=map(int,l.split())
            assert k==10 and 1<=i<=len(grids)
            entry=json.loads(next(proof))
            if index in more:
                test_shift(grids[i-1],order,more[index])
                counts[more[index][0]]+=1
                continue
            assert entry,(index,i)
            try:
                method=check(prepare(grids[i-1],order),entry)
            except Exception:
                print(index,i,entry)
                raise
            counts[method]+=1
        assert next(proof,None) is None
    assert nline==184174
    print(nline,counts,'OK')
