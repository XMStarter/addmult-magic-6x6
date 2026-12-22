from verify import *
from pathlib import Path
from itertools import product

def test(data,o,w,L,change=()):
    forms=problem(data,o)
    if L is None:
        assert len(w) in (1,n)
        L=[()] if len(w)==1 else [(i,)for i in range(n)]
    else:
        assert len(L)==len(w)>0
        assert all(len(t)==2 and all(type(i)==int and 0<=i<n for i in t)for t in L)
    # d_i=e_i+d_j, e_i may vanish.
    def terms(i):
        for j in range(i,n):
            yield j
            if change and j==change[0]:yield change[1]
    F=Counter()
    for c,m in zip(w,L):
        assert len(c)==len(forms) and all(type(x)==int for x in c)
        assert not sum(c[:14]) and min(c[14:])>=0
        for z,f in zip(c,forms):
            if not z:continue
            for b,t in f:
                if len(t)==1:F[tuple(sorted(t+tuple(m)))]+=z*b
                else:
                    for i,j in product(terms(t[0]),terms(t[1])):
                        F[tuple(sorted((i,j)+tuple(m)))]+=z*b
    assert min(F.values())>=0
    assert any(z>0 and (not change or change[0] not in t) for t,z in F.items())

def offset(data,o,cert):
    # The least prime, label 9, cannot equal 2. Compare parities of row sums.
    assert o[-1]==9 and {sum('9'in data[k] for k in L) for L in lines}=={1,2}
    # y[r] = p[r] - p[r-1] - 1 > 0, with p[-1]=1, in ascending order.
    # p[r] = r+2 + y[0]+...+y[r].
    d = {str(c):9-i for i,c in enumerate(o)}
    cells=[]
    for s in data:
        terms=Counter({():1})
        for letter in s:
            new=Counter()
            for u,z in terms.items():
                new[u]+=z*(d[letter]+2)
                for i in range(d[letter]+1):
                    new[tuple(sorted(u+(i,)))]+=z
            terms=new
        cells.append(terms)
    acc=Counter()
    for e,w in cert:
        assert len(w)==14 and not sum(w) and all(type(z)==int for z in w)
        assert all(type(k)==int and 0<=k<10 for k in e)
        for z,L in zip(w,lines):
            for k in L:
                for u,v in cells[k].items():
                    acc[tuple(sorted(u+tuple(e)))]+=z*v
    assert min(acc.values())>=0 and max(acc.values())>0

def check(data,o,tag,cert):
    if tag=='offset':
        offset(data,o,cert)
    elif tag=='quart':
        L,w=cert
        test(data,o,w,L)
    elif tag=='split':
        i,j,a,b=cert
        assert 0<=i<j<n
        test(data,o,a,None,(i,j))
        test(data,o,b,None,(j,i))
    elif tag=='more':
        from special import verify_special
        verify_special(data,o,cert)
    elif tag=='full':
        import whole
        whole.check(whole.convert(data),o,cert)
    else: raise ValueError(tag)

def readextra():
    result={}
    for tag in ('quart','split','more','full','offset'):
        if not Path(tag).exists():continue
        for s in open(tag):
            p,c=s.split()
            result[int(p)]=tag,json.loads(c)
    return result

if __name__=='__main__':
    G=[parse(l) for l in open('input')]
    orders=Path('orders').read_text().splitlines()
    extra=readextra()
    stats=Counter()
    allcheck='--all'in sys.argv
    if allcheck:
        rows=Path('proof').read_text().splitlines()
        assert len(orders)==len(rows)==102232
        ix=range(1,len(rows)+1)
    else:ix=sorted(extra)
    for p in ix:
        i,k,*o=map(int,orders[p-1].split())
        assert k==10 and 1<=i<=len(G) and sorted(o)==list(range(10))
        if p in extra:
            tag,w=extra[p];check(G[i-1],o,tag,w)
            stats[tag]+=1
        else:
            c=json.loads(rows[p-1])
            assert c,p
            verify(G[i-1],o,c);stats[len(c)]+=1
    print(len(G),len(ix),stats,'OK' if allcheck else 'special only')
