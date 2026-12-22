"""Check of the certificates on formal products, without floating point."""
from collections import Counter,defaultdict
from itertools import combinations,combinations_with_replacement,zip_longest
import json


def base(lines,o,change):
    assert sorted(o)==list(range(11))
    def rep(i):
        # d_i=e_i+e_j when d_i >= d_j. All other d's unchanged.
        if change and change[0]==i:
            return [i,change[1]]
        return [i]
    x={u:sum((rep(i) for i in range(j,11)),[]) for j,u in enumerate(o)}
    # Polynomial Q= sum over all pairs, plus Z^2 for the unique cell of degree >2.
    # Z^2 is the additional sum of terms of degree >=3.
    out=[]
    for r in lines:
        f=Counter()
        for g in r:
            if len(g)>=3:f[11,11]+=1
            for u,v in combinations(g,2):
                for i in x[u]:
                    for j in x[v]:
                        f[min(i,j),max(i,j)]+=1
        out.append(f)
    return out

multipliers={1:[()],11:[(i,) for i in range(11)],
 67:list(combinations_with_replacement(range(11),2))+[(11,11)]}
def verify(lines,o,w,change=()):
    if len(w)==4:
        assert not change
        i,j,a,b=w
        assert 0<=i<j<11
        verify(lines,o,a,(i,j))
        verify(lines,o,b,(j,i))
        return
    assert len(w) in multipliers
    Q=base(lines,o,change)
    f=defaultdict(int)
    for c,m in zip(w,multipliers[len(w)]):
        assert len(c)==14 and all(type(t)==int for t in c)
        assert sum(c)==0
        for q,t in zip(Q,c):
            if t:
                for p,x in q.items():f[tuple(sorted(p+m))]+=t*x
    assert min(f.values())>=0
    assert any(v>0 and (not change or change[0] not in p) for p,v in f.items())
def parse(l):
    n,*s=l.split()
    n=int(n)
    assert n in (9,10,11)
    y=[tuple(int(a,11) for a in t)for t in s]
    assert len(set(y))==36 and all(tuple(sorted(t))==t for t in y)
    m=max(map(len,y));assert m in (3,4)
    assert sorted(map(len,y))==[1]*(m+4)+[2]*(31-m)+[m]
    rows=[y[6*i:6*i+6] for i in range(6)]
    cols=[y[i::6] for i in range(6)]
    lines=rows+cols+[y[::7],y[5:31:5]]
    for r in lines:
        assert sorted(sum((list(g) for g in r),[]))==sorted(list(range(n))+list(range(2*n-11,n)))
    return n,lines

if __name__=='__main__':
    schemes=[parse(l) for l in open('grids')]
    assert len(schemes)==73
    stats=Counter()
    with open('perms') as stream,open('proof.txt') as certificates:
        for i,(l,c) in enumerate(zip_longest(stream,certificates),1):
            k,*o=map(int,l.split());w=json.loads(c)
            assert 1<=k<=73
            n,lines=schemes[k-1]
            assert sorted(o)==list(range(n))
            # Split the smallest p-1 into 12-n strictly positive components.
            o+=list(range(n,11))
            verify(lines,o,w)
            stats[n,len(w)]+=1
    assert i==7663
    print(i,dict(stats),'OK')
