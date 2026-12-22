from model import *
from math import lcm
from fractions import Fraction
import numpy as np
from scipy.optimize import linprog
from scipy.sparse import csr_matrix
from functools import lru_cache
import sys,time,warnings
warnings.filterwarnings('ignore',message='Unrecognized options')

def raw(record):
    n,lines,triples=record
    Q=np.zeros((14,n,n),dtype=np.int16)
    T=np.zeros((14,2),dtype=np.int16)
    for i,r in enumerate(lines):
        for g in r:
            if len(g)==3:T[i,triples.index(g)]+=1
            for u,v in combinations(g,2):Q[i,u,v]+=1;Q[i,v,u]+=1
    return Q,T,triples

def build(pre,order):
    Q,T,triples=pre
    n=len(order)
    a,b=np.triu_indices(n)
    A=Q[:,order][:,:,order].cumsum(1).cumsum(2)[:,a,b]
    A[:,a==b]//=2
    T=T.copy()
    d=dom(order,triples)
    if d>=0:T[:,1-d]+=T[:,d]
    return np.hstack([A,T])

ix=np.array(list(combinations_with_replacement(range(14),2)))
def double(A):
    r=A[ix].sum(axis=1)
    proj=r.sum(axis=1)
    for i in np.argsort(proj):
        viable=np.flatnonzero(proj>proj[i])
        good=viable[np.all(r[viable]>=r[i],axis=1)]
        if len(good):
            c=[0]*14
            for j in ix[i]:c[j]-=1
            for j in ix[good[0]]:c[j]+=1
            return [c]

def lp(W):
    W=W[np.any(W,axis=1)]
    t=W.sum(axis=0)
    r=linprog(-t,A_ub=csr_matrix(-W.astype(float)),b_ub=np.zeros(len(W)),bounds=(-1,1),method='highs',options={'threads':1})
    if not r.success or r.fun>=-1.e-6:return
    y=[Fraction(float(x)).limit_denominator(100000) for x in r.x]
    d=lcm(*(x.denominator for x in y))
    if d.bit_length()>42:return
    z=[int(x*d) for x in y]
    v=W@z
    if min(v)>=0 and max(v)>0:return [[-sum(z[i:i+13])]+z[i:i+13] for i in range(0,len(z),13)]

@lru_cache(None)
def mapper(n,deg):
    pairs=list(combinations_with_replacement(range(n),2))+[(n,n),(n+1,n+1)]
    if deg==2:mult=[()]
    if deg==3:mult=[(u,) for u in range(n)]
    if deg==4:mult=pairs
    sums=[tuple(sorted(t+q)) for t in mult for q in pairs]
    M=sorted(set(sums));J={v:i for i,v in enumerate(M)}
    return M,np.array([J[v] for v in sums]).reshape(len(mult),len(pairs))
def matrix(A,n,deg):
    D=(A[1:]-A[0]).T
    if deg==2:return D
    M,index=mapper(n,deg)
    l=len(index)
    W=np.zeros((len(M),l,13),dtype=np.int16)
    W[index,np.arange(l)[:,None]]=D
    return W.reshape(len(M),-1)
def solve(A,n):
    c=double(A)
    if c:return c
    for degree in (2,3):
        c=lp(matrix(A,n,degree))
        if c:return c
if __name__=='__main__':
    k=int(sys.argv[1])
    pre=[raw(parse(l)) for l in open('g%d'%k)]
    C=Counter()
    with open('lp%d'%k,'w') as f:
        for i,l in enumerate(open('p%d'%k)):
            j,*order=map(int,l.split())
            c=solve(build(pre[j-1],order),k)
            C[len(c or [])]+=1
            if (i+1)%500==0:print(i+1,C,time.process_time(),flush=True)
            print(json.dumps(c,separators=(',',':')),file=f)
    print(C,time.process_time())
