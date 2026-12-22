"""Check of the certificates over the integers, without a linear programming solver."""
from collections import Counter,defaultdict
from itertools import combinations,combinations_with_replacement,zip_longest
import json,sys
from model import parse

def polys(record,order,change):
    n,lines,triples=record
    def rep(i):
        if change and change[0]==i:
            return [i,change[1]]
        return [i]
    x={u:sum((rep(i) for i in range(j,n)),[]) for j,u in enumerate(order)}
    # Check the domination of the triples independently, by the counts in the initial segments.
    prefixes=[set(order[:i]) for i in range(1,n+1)]
    h=[[sum(v in p for v in g) for p in prefixes] for g in triples]
    assert h[0]!=h[1]
    out=[]
    for r in lines:
        f=Counter()
        for g in r:
            if len(g)==3:
                u=triples.index(g)
                f[n+u,n+u]+=1
                if all(i>=j for i,j in zip(h[u],h[1-u])):
                    f[n+1-u,n+1-u]+=1
            for u,v in combinations(g,2):
                for i in x[u]:
                    for j in x[v]:
                        f[min(i,j),max(i,j)]+=1
        out.append(f)
    return out

def verify(record,o,w,change=()):
    n=record[0]
    assert w
    if len(w)==2 and w[0]=='lower':
        assert not change
        from primebounds.verify import verify as lower
        lower(record,o,w[1])
        return
    if len(w)==2 and w[0]=='full':
        assert not change
        from fullcheck import explicit
        explicit(record,o,w[1])
        return
    if len(w)==4:
        assert not change
        i,j,a,b=w
        assert 0<=i<j<n
        verify(record,o,a,(i,j))
        verify(record,o,b,(j,i))
        return
    m4=list(combinations_with_replacement(range(n),2))+[(n,n),(n+1,n+1)]
    multipliers={1:[()],n:[(i,) for i in range(n)],len(m4):m4}
    assert len(w) in multipliers
    Q=polys(record,o,change)
    f=defaultdict(int)
    for c,m in zip(w,multipliers[len(w)]):
        assert len(c)==14 and all(type(t)==int for t in c)
        assert sum(c)==0
        for q,t in zip(Q,c):
            if t:
                for p,x in q.items():f[tuple(sorted(p+m))]+=t*x
    assert min(f.values())>=0
    assert any(v>0 and (not change or change[0] not in p) for p,v in f.items())
if __name__=='__main__':
    k=int(sys.argv[1])
    schemes=[parse(l) for l in open('g%d'%k)]
    stats=Counter()
    with open('p%d'%k) as stream,open('proof%d'%k) as certificates:
        for i,(l,c) in enumerate(zip_longest(stream,certificates),1):
            t,*o=map(int,l.split());w=json.loads(c)
            assert 1<=t<=len(schemes)
            n=schemes[t-1][0]
            assert n==k and sorted(o)==list(range(n))
            verify(schemes[t-1],o,w)
            stats[len(w)]+=1
    print(k,len(schemes),i,dict(stats),'OK')
