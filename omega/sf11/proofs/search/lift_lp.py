from lower_lp import *
from mixed import *
from scipy.sparse import hstack,csc_matrix
from scipy.optimize import linprog
from math import lcm
from fractions import Fraction
@lru_cache(None)
def triple(t):
    x=np.zeros((11,11,11),dtype=np.int16)
    x[t[0]:,t[1]:,t[2]:]=1
    r=np.zeros(286,dtype=np.int16)
    np.add.at(r,idx,x.reshape(-1))
    return r
idx=np.array([TR.index(tuple(sorted(t)))for t in product(range(11),repeat=3)])
def mat(spec,o):
    lines,big=split(spec,o)
    P={a:i+286 for i,a in enumerate(big)}
    E=list(edges(big))
    n=286+len(big)
    L=np.zeros((11,14,n),dtype=np.int16)
    for i in range(11):
      for l,line in enumerate(lines):
        for t in line:
            a=tuple(sorted(t+(i,)))
            if len(a)==3:L[i,l,:286]+=triple(a)
            else:L[i,l,P[a]]+=1
    W=(L[:,1:]-L[:,:1]).reshape(143,n)
    Q=np.zeros((len(E),n),dtype=np.int32)
    for i,(a,b,c) in enumerate(E):
        Q[i,P[a]]=-1
        if len(b)==3:Q[i,:286]=c*triple(b)
        else:Q[i,P[b]]=c
    A=np.vstack([W,Q]).T
    return A[np.any(A,axis=1)],E
def solve(spec,o):
    W,E=mat(spec,o)
    m,n=W.shape
    A=csr_matrix(-W.astype(float))
    T=np.zeros(m);t=0
    for k in range(9):
        obj=-W.sum(axis=0).astype(float) if k==0 else np.r_[np.zeros(143),np.ones(n-143)]
        bounds=([(-1,1)]*143+[(0,1)]*(n-143)) if k==0 else ([(None,None)]*143+[(0,None)]*(n-143))
        r=linprog(obj,A_ub=A, b_ub=-T,bounds=bounds,method='highs',options={'threads':1,'time_limit':2})
        if not r.success or not k and r.fun>=-1e-6:return
        t=np.einsum("ij,j->i",W,r.x)
        T=np.asarray(t>1e-6,dtype=float)
        for scale in [1,2,3,4,5,6,10,12,24,60,120,360,3600,10000,100000000]:
            if max(abs(r.x))*scale>1.e10:continue
            z=np.rint(r.x*scale).astype(np.int64)
            v=W@z
            if min(v)>=0 and max(v)>0 and min(z[143:])>=0:
                rows=[]
                for l in range(11):
                    y=list(map(int,z[13*l:13*l+13]))
                    rows.append([-sum(y)]+y)
                inequalities=[(a,b,c,int(q))for q,(a,b,c) in zip(z[143:],E)if q]
                return ['mixed',rows,inequalities]
