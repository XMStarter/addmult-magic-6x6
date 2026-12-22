from whole import *
from pathlib import Path
from verify import parse
from repair import find,recover
import numpy as np
from itertools import product,combinations,combinations_with_replacement
i,k,*o=map(int,Path('orders').read_text().splitlines()[96763].split())
g=convert(parse(Path('input').read_text().splitlines()[i-1]))
def get(i,j,h):
    W=build(g,o);Z=Counter()
    for m,w in W.items():
        w=np.array(w);v=w[1:]-w[0]
        if np.any(v):
           for ms in product(*[([k]+([-1]if h else [])+([j]if i==k else []))for k in m]):
              Z[tuple(sorted(t for t in ms if t>=0))]+=v
    return Z
def test(i,j,h,deg):
    Z=get(i,j,h)
    M=[()] if deg==0 else list(combinations_with_replacement(range(-1 if h else 0,10),deg))
    if h:M=[tuple(k for k in m if k>=0)for m in M]
    L={};I=[]
    for a in M:
       I.append([L.setdefault(tuple(sorted(u+a)),len(L))for u in Z])
    V=np.zeros((len(L),len(M),13),dtype=np.int64)
    V[I,np.arange(len(M))[:,None]]=np.array(list(Z.values()))
    V=V.reshape(len(L),-1)
    for f in [find] + ([recover]if deg<2 else []):
        result=f(V,13,len(M))
        if result:
            C=V@np.array([t for a in result for t in a[1:]],dtype=object)
            if any(x>0 and i not in s for s,x in zip(L,C)):
                return [[m,a]for m,a in zip(M,result)if any(a)]
def solve(i,j,h,r):
    for d in range(r+1):
       z=test(i,j,h,d)
       if z:return z
if __name__=='__main__':
    z=solve(-2,-2,1,2)
    assert z
    with open('offset','w') as stream:
        print(96764,json.dumps(z,separators=(',',':')),file=stream)
