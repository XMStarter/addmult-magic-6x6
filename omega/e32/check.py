"""Exclusion of ten schemes by the first two binary digits of the nonlinear part."""
from sets import *

def data():
    with open('lines.dat') as f:
        tables=[]
        for i in range(16):
            n,*S=next(f).split()
            S[0]=''
            masks=list(map(int,next(f).split()))
            assert len(S)==36 and len(masks)==int(n)
            tables.append((S,masks))
    for x in open('all.out'):
        i,*idx=map(int,x.split())
        S,masks=tables[i]
        L=[[S[k] for k in range(36) if masks[j]>>k&1] for j in idx]
        assert len(L)==14 and all(len(row)==6 and Counter(''.join(row))==Counter('pppqqabcdef') for row in L)
        yield i,S,L

def supports(L):
    # Pairs may also occur inside cells of degree three.
    E=sorted({''.join(sorted(c)) for row in L for k in row for c in choose(k,2)})
    edges=[(a.index(i),a.index(j)) for i,j in E]
    V=set()
    for w in product(range(3),repeat=8):
        t=[w[i]+w[j] for i,j in edges]
        if min(t)==2:
            V.add(sum((x==2)<<i for i,x in enumerate(t)))
    W={0,(1<<len(E))-1}
    for v in V:
        W|={v&w for w in W}
    M=[[E.index(''.join(sorted(c))) for k in row for c in choose(k,2)] for row in L]
    G=[]
    for w in W-{0}:
        if len({sum(w>>e&1 for e in row)%2 for row in M})==1:
            G.append(tuple(e for i,e in enumerate(E) if w>>i&1))
    return len(V),len(W),G

def mod4(L):
    # The first binary digits of the odd parts of the six differences,
    # of two differences with an additional zero digit, and of the scale.
    assert not any(sum(i in 'bcd' for i in cell)>1 for row in L for cell in row)
    for bits in product(range(2),repeat=9):
        X=dict(zip("bcdefp",[1+2*x for x in bits[:6]]))
        X['a']=2*bits[6]
        X['q']=2*bits[7]
        def edge(u,v):
            if u not in 'bcd' and v not in 'bcd':
                return 2*bits[8]*X[u]*X[v]
            return X[u]*X[v]
        vals=[sum(edge(u,v) for k in row for u,v in choose(k,2))%4 for row in L]
        assert len(set(vals))>1

if __name__=='__main__':
    if not __debug__:
        raise RuntimeError("Run without -O")
    hist=Counter()
    for i,S,L in data():
        hist[i]+=1
        u,v,G=supports(L)
        print(i,u,v,G)
        if i==11:
            assert G==[('be','bf','bp','ce','cf','cp','de','df','dp')]
            assert {k for k in S if len(k)>=3}=={'ppp','ppq','ppa','pqb'}
            mod4(L)
        else:
            assert not G
    assert hist=={5:2,11:4,14:4}
    print('OK',hist)
