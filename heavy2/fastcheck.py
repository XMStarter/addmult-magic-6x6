"""Integer check of linear combinations by prefix summation."""
import json,sys
from itertools import combinations,combinations_with_replacement,zip_longest
from collections import Counter,defaultdict
from model import parse
from check import verify

def prepare(data):
    n,lines,triples=data
    rows=[]
    for line in lines:
        quadratic=[pair for cell in line for pair in combinations(cell,2)]
        top=[triples.index(cell) for cell in line if len(cell)==3]
        rows.append((quadratic,top))
    return n,rows,triples

def fast(data,order,w):
    n,rows,triples=data
    assert len(w) in (1,n)
    idx=[order.index(i) for i in range(n)]
    p,q=([idx[t] for t in r] for r in triples)
    comp=[sum(x<=i for x in p)-sum(x<=i for x in q) for i in range(n)]
    lo,hi=min(comp),max(comp)
    assert lo<0 or hi>0
    G=defaultdict(int)
    for k,c in enumerate(w):
        assert len(c)==14 and all(type(t)==int for t in c) and sum(c)==0
        if not any(c):
            continue
        Q=[[0]*n for _ in range(n)]
        U=[0,0]
        for t,(pairs,extra) in zip(c,rows):
            if t:
                for a,b in pairs:
                    Q[idx[a]][idx[b]]+=t
                for a in extra:
                    U[a]+=t
        if lo>=0:
            U[1]+=U[0]
        elif hi<=0:
            U[0]+=U[1]
        assert min(U)>=0
        for i,v in enumerate(U):
            G[n+i,n+i,k]+=v
        # y_u*y_v contributes at (a,b) iff idx[u] <= a and idx[v] <= b.
        for i,r in enumerate(Q):
            for j in range(1,n):r[j]+=r[j-1]
            if i:
                prev=Q[i-1]
                for j in range(n):r[j]+=prev[j]
        if len(w)==1:
            # No multiplier. The upper and lower triangles represent the same
            # indeterminates, so combine them before testing signs.
            for i,r in enumerate(Q):
                G[i,i]=r[i]
                for j in range(i):
                    G[i,j]=r[j]+Q[j][i]
        else:
            for i,r in enumerate(Q):
                G[tuple(sorted((i,i,k)))]+=r[i]
                for j in range(i):
                    v=r[j]+Q[j][i]
                    if v:G[tuple(sorted((j,i,k)))]+=v
    assert G and min(G.values())>=0 and max(G.values())>0

def run(k):
    record=[parse(l) for l in open('g%d'%k)]
    info=[prepare(x) for x in record]
    C=Counter()
    for i,(l,c) in enumerate(zip_longest(open('p%d'%k),open('proof%d'%k)),1):
        a,*o=map(int,l.split())
        assert 1<=a<=len(record)
        assert sorted(o)==list(range(k)) and record[a-1][0]==k
        w=json.loads(c)
        assert w
        if len(w) in (1,k):fast(info[a-1],o,w)
        else:verify(record[a-1],o,w)
        C[len(w)]+=1
    print(k,len(record),i,dict(C),'OK')
if __name__=='__main__':run(int(sys.argv[1]))
