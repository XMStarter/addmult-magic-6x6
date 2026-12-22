"""Repeated search for certificates. Not needed for checking the attached files."""
from pathlib import Path
import sys
sys.path.insert(0,str(Path(__file__).resolve().parents[1]))
import gzip,json
import numpy as np
from collections import Counter
import lower_lp,lift_lp
from model import parse
from reconstruct import exact
from simple import unbounded

def reconstruct(spec,o):
    W,E=lift_lp.mat(spec,o)
    m,n=W.shape
    A=lift_lp.csr_matrix(-W.astype(float))
    r=lift_lp.linprog(-W.sum(axis=0).astype(float),A_ub=A,b_ub=np.zeros(m),bounds=[(-1,1)]*143+[(0,1)]*(n-143),method='highs',options={'threads':1})
    if not r.success or r.fun>=-1e-6:return
    t=np.einsum("ij,j->i",W,r.x)
    z=exact(W,r.x,t)
    if z:
        rows=[]
        for l in range(11):
            v=list(map(int,z[13*l:13*l+13]))
            rows.append([-sum(v)]+v)
        inequalities=[(a,b,c,int(q)) for q,(a,b,c) in zip(z[143:],E) if q]
        return ['mixed',rows,inequalities]

def solve(spec,o,cache):
    W=lower_lp.matrix(spec,o,0)
    t=len(W[0])
    A=cache.get(t,np.zeros((t,0),dtype=np.int64))
    v=W@A
    ok=np.flatnonzero(np.all(v>=0,axis=0)&np.any(v>0,axis=0))
    if len(ok):
        c=list(map(int,A[:,ok[-1]]))
        return [0,[[-sum(c[:13]),*c]]]
    for degree in (2,3):
        if degree==3:
            c=unbounded(W,degree)
            if c:return [0,c]
        for strict in (True,False):
            c=lower_lp.find(W,degree,strict,timebound=5)
            if c:
                if len(c)==1:cache[t]=np.hstack([A[:,-30:],np.array(c[0][1:]).reshape(-1,1)])
                return [0,c]
    return lift_lp.solve(spec,o) or reconstruct(spec,o)

if __name__=='__main__':
    tag=sys.argv[1]
    data=[parse(l) for l in open(tag+'.grids')]
    prev=0
    with gzip.open(tag+'.new.gz','wt')as f:
        for i,l in enumerate(open(tag+'.orders'),1):
            j,*o=map(int,l.split())
            if j!=prev:
                cache={}
                prev=j
            c=solve(data[j-1],o,cache)
            if not c:print('open',i,j,flush=True)
            print(json.dumps(c,separators=(',',':')),file=f)
