"""Check of the remaining certificates, including nonnegative shifted gaps."""
import json,gzip,sys
from itertools import zip_longest
from collections import Counter
from pathlib import Path
if not __debug__:raise RuntimeError('No python -O')
sys.path.insert(0,str(Path(__file__).resolve().parents[1]/'proofs'))
from model import parse
from verify import lower,mixed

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
    C=Counter()
    with gzip.open(tag+'.gz','rt') as f:
        for s,l in zip_longest(open(tag+'.orders'),f):
            j,*o=map(int,s.split())
            assert 1<=j<=len(data) and sorted(o)==list(range(11))
            p=json.loads(l)
            spec=data[j-1]
            if p[0]==0:
                assert len(p)==2
                lower(spec,o,p[1])
                C[len(p[1])]+=1
            elif p[0]=='mixed':
                assert len(p)==3
                mixed(spec,o,p[1],p[2])
                C['mixed']+=1
            elif p[0]=='more':
                assert len(p)==3 and type(p[1])==list and p[1] in ([11],[11,10])
                assert all(type(j)==int for j in p[1])
                shifted(spec,o,p[2],'common',p[1])
                C['more']+=1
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
