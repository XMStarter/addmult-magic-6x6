from whole import *
from verify import parse
from fractions import Fraction
from math import lcm
import numpy as np
from scipy.optimize import linprog
from scipy.sparse import csr_matrix
import warnings,time
warnings.filterwarnings('ignore',message='Unrecognized options')
from pathlib import Path
def matrix0(W):
    a=np.asarray(list(W.values()),dtype=np.int32)
    return a
def cached(W0,old):
    if not old:return None
    cols=np.asarray([h[0][1] for h in old],dtype=np.int64)
    if np.max(np.abs(cols))>10**12:return None
    q=W0@cols.T
    z=np.flatnonzero((q.min(axis=0)>=0)&(q.max(axis=0)>0))
    return old[z[0]] if len(z) else None
def quick(W,t):
    e=list(combinations_with_replacement(range(10),t))
    xx=matrix0(W)
    v=(xx[:,1:]-xx[:,:1])
    if t:
        V={}
        a=[]
        for i,k in enumerate(e):
            a.append([V.setdefault(tuple(sorted(m+k)),len(V)) for m in W])
        z=np.zeros((len(V),len(e),13),dtype=np.int32)
        z[np.asarray(a),np.arange(len(e))[:,None]]=v
        v=z.reshape(len(V),-1)
    v=v[np.any(v,axis=1)]
    T=v.sum(axis=0)
    r=linprog(-T,A_ub=csr_matrix(-v.astype(float)),b_ub=np.zeros(len(v)),bounds=(-1,1),method='highs',options={'threads':1,'time_limit':4})
    if not r.success or r.fun>=-1.e-6:return
    q=[Fraction(float(x)).limit_denominator(100000) for x in r.x]
    d=lcm(*(x.denominator for x in q))
    if d>10**12:return
    z=[int(x*d) for x in q]
    return [[m,[-sum(c)]+c] for j,m in enumerate(e) if any(c:=z[13*j:13*j+13])]

p=Path('full')
seen={int(l.split()[0]) for l in p.read_text().splitlines()}if p.exists()else set()
grids=[parse(l)for l in open('input')]
lines=Path('orders').read_text().splitlines()
with open('full','a') as out:
    for s in open('progress.log'):
        if not s.startswith('open '):continue
        pos,i=map(int,s.split()[1:])
        if pos in seen:continue
        j,n,*o=map(int,lines[pos-1].split())
        assert i==j and n==10
        g=convert(grids[i-1])
        W=build(g,o)
        for t in (0,1,2):
            cert=quick(W,t)
            if cert:
                try:check(g,o,cert)
                except AssertionError:continue
                print(pos,json.dumps(cert,separators=(',',':')),file=out,flush=True)
                print(pos,'checked',t,time.process_time(),flush=True)
                break
        else:print(pos,'miss',time.process_time(),flush=True)
