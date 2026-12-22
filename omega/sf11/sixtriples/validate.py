"""Check of the remaining certificates, including nonnegative shifted gaps."""
import json,gzip,sys,lzma
from itertools import zip_longest
from collections import Counter
from pathlib import Path
if not __debug__:raise RuntimeError('No python -O')
sys.path.insert(0,str(Path(__file__).resolve().parents[1]/'proofs'))
from model import parse
from verify import lower
from itertools import combinations,combinations_with_replacement,permutations
from math import prod
from verify import primes
_two_adic=None
def two_adic_ok():
    """Rows of the schemes excluded as a whole by 2-adic certificates. The file is written by two_adic/run.sh after they are checked."""
    global _two_adic
    if _two_adic is None:
        f=Path(__file__).resolve().parent/'work'/'two_adic.ok'
        _two_adic={' '.join(l.split())for l in f.read_text().splitlines()}
        assert len(_two_adic)==6
    return _two_adic
cubic=[[121*i+11*j+l for i,j,l in set(permutations(a))]for a in combinations_with_replacement(range(11),3)]
assert len(cubic)==286 and sorted(sum(cubic,[]))==list(range(11**3))
def mixed(spec,o,rows,ineq):
    n,lines,_=spec
    assert n==11 and len(rows)==n
    rank=[o.index(j) for j in range(11)]
    # One term in one of the six possible orders of the indices.
    # The symmetrisation is done only after three passes of partial sums.
    cube=[0]*1331
    high=Counter()
    for i,r in enumerate(lines[:6]):
        for j,g in enumerate(r):
            u=tuple(sorted(rank[a]for a in g))
            if len(u)<2:continue
            pairs=[11*x+y for x,y in combinations(u,2)]
            other=[a for k in range(3,len(u)+1)for a in combinations(u,k)]
            for l,w in enumerate(rows):
                v=w[i]+w[6+j]+(w[12]if i==j else 0)+(w[13]if i+j==5 else 0)
                if v:
                    for m in pairs:cube[121*l+m]+=v
                    for a in other:high[tuple(sorted(a+(l,)))]+=v
    for w in rows:
        assert len(w)==14 and all(type(x)==int for x in w) and sum(w)==0
    for a,b,c,z in ineq:
        assert all(type(x)==int and 0<=x<11 for x in a+b)
        assert a==sorted(a) and b==sorted(b) and len(a)>=len(b)>=3
        assert type(z)==type(c)==int and z>0 and c>0
        rest=a.copy()
        for x in reversed(b):rest.remove(max(k for k in rest if k<=x))
        assert c<=prod(primes[k]-1 for k in rest)
        if len(a)==3:cube[121*a[0]+11*a[1]+a[2]]-=z
        else:high[tuple(a)]-=z
        if len(b)==3:cube[121*b[0]+11*b[1]+b[2]]+=z*c
        else:high[tuple(b)]+=z*c
    assert all(v>=0 for v in high.values())
    for i in range(0,1331,11):
        for j in range(i+1,i+11):cube[j]+=cube[j-1]
    for i in range(0,1331,121):
        for j in range(i+11,i+121):cube[j]+=cube[j-11]
    for j in range(121,1331):cube[j]+=cube[j-121]
    coeff=[sum(cube[j]for j in group)for group in cubic]
    assert min(coeff)>=0 and (any(high.values())or max(coeff)>0)


def shifted(spec,o,rows,kind,extras=()):
    # Rank zero corresponds to the largest prime.
    if kind=='common':base,L=list(range(21,2,-2))+[2],11
    elif kind=='two':base,L=list(range(21,2,-2))+[2],10
    elif kind=='three':base,L=list(range(23,2,-2)),10
    elif kind=='large':base,L=list(range(25,4,-2)),11
    else:raise ValueError(kind)
    assert len(base)==len(o)==11
    multipliers=[()]+[(i,)for i in range(11)]+[(i,j-1)for j in extras for i in range(11)]
    assert len(rows)==len(multipliers)
    cells={}
    for line in spec[1][:6]:
        for g in line:
            f=Counter({():1})
            for a in g:
                i=o.index(a)
                q=Counter()
                for m,z in f.items():
                    q[m]+=z*base[i]
                    for j in range(i,L):
                        q[tuple(sorted(m+(j,)))]+=z
                f=q
            cells[g]=f
    total=Counter()
    for mult,row in zip(multipliers,rows):
        assert len(row)==14 and all(type(z)==int for z in row) and sum(row)==0
        for z,line in zip(row,spec[1]):
            if z:
                for g in line:
                    for m,x in cells[g].items():
                        total[tuple(sorted(mult+m))]+=z*x
    assert total[()]>0 and min(total.values())>=0

def check(tag):
    data=[parse(l) for l in open(tag+'.grids')]
    text=[' '.join(l.split()) for l in open(tag+'.grids')]
    C=Counter()
    with (lzma.open(tag+'.xz','rt') if Path(tag+'.xz').is_file() else gzip.open(tag+'.gz','rt'))as f:
        for s,l in zip_longest(open(tag+'.orders'),f):
            j,*o=map(int,s.split())
            assert 1<=j<=len(data) and sorted(o)==list(range(11))
            p=json.loads(l)
            spec=data[j-1]
            if p[0]==0:
                assert len(p)==2
                lower(spec,o,p[1])
                C[len(p[1])]+=1
            elif p[0]=='dense':
                from hard import verify
                assert len(p)==2
                cells=tuple(c for row in spec[1][:6] for c in row)
                assert len(cells)==36 and max(map(len,cells))==3
                verify(cells,o,p[1])
                C['dense']+=1
            elif p[0]=='mixed':
                assert len(p)==3
                mixed(spec,o,p[1],p[2])
                C['mixed']+=1
            elif p[0]=='more':
                assert len(p)==3 and type(p[1])==list and p[1] in ([11],[11,10])
                assert all(type(j)==int for j in p[1])
                shifted(spec,o,p[2],'common',p[1])
                C['more']+=1
            elif p[0]=='two_adic':
                # The scheme is excluded for every order of the primes, see two_adic/README.md.
                assert p==['two_adic'] and text[j-1] in two_adic_ok()
                C['two_adic']+=1
            elif p[0]=='shifted':
                assert len(p)==2
                shifted(spec,o,p[1],'common')
                C['shifted']+=1
            else:
                assert p[0]=='min' and len(p)==4
                for rows,kind in zip(p[1:],('two','three','large')):
                    shifted(spec,o,rows,kind)
                C['min']+=1
    print(tag,len(data),sum(C.values()),C,'OK')

if __name__=='__main__':check(sys.argv[1])
