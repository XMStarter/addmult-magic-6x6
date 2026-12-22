import os
for label in 'OPENBLAS_NUM_THREADS','MKL_NUM_THREADS','OMP_NUM_THREADS','NUMEXPR_NUM_THREADS':
    os.environ[label]='1'
import sys,json,time,warnings
import numpy as np
from scipy.optimize import linprog,OptimizeWarning
from scipy.sparse import hstack,eye,csr_matrix
from math import gcd,lcm,prod
from itertools import combinations_with_replacement as comb, combinations, product
from functools import lru_cache,reduce
from pathlib import Path
sys.path.insert(0,str(Path(__file__).resolve().parents[1]))
from hard import verify
import quick
warnings.simplefilter('ignore',OptimizeWarning)
orders={}
g={}
R=list(range(1,11))+[12,13]
lines=[[6*i+j for j in range(6)]for i in range(6)]+[[6*i+j for i in range(6)]for j in range(6)]+[[7*i for i in range(6)],[5*i+5 for i in range(6)]]
B=(21,19,17,15,13,11,9,7,5,3,2)
@lru_cache(None)
def power(d):
    return {t:i for i,t in enumerate(comb(range(12),d))}
@lru_cache(None)
def shift(d):
    T=power(d)
    return np.array([[T[tuple(sorted(t+(j,)))]for t in power(d-1)]for j in range(12)])
@lru_cache(1400)
def expand(t,L,b):
    if not t:return np.array([1],dtype=np.int32)
    d=len(t); e=t[0]; prev=expand(t[1:],L,b)
    out=np.zeros(len(power(d)),dtype=np.int32)
    ix=shift(d)
    out[ix[0]]=b[e]*prev
    for j in range(e+1,L+1):out[ix[j]]+=prev
    return out

from scipy.sparse import vstack
@lru_cache(80)
def shift2(pair):
    return np.array([power(5)[tuple(sorted(t+pair))]for t in power(3)],dtype=np.int32)

from scipy.sparse import coo_matrix
@lru_cache(1)
def falling():
    ix=power(5)
    row=[]; col=[]; data=[]
    for mon,k in ix.items():
        terms={():1}
        for j in mon:
            if not j:continue
            add={}
            for part,n in terms.items():
                m=part.count(j)
                if m:add[part]=add.get(part,0)+n*m*(2 if j<=9 else 1)
                new=part+(j,)
                add[new]=add.get(new,0)+n
            terms=add
        for part,n in terms.items():
            row.append(ix[(0,)*(5-len(part))+part]);col.append(k);data.append(n)
    return coo_matrix((np.array(data,dtype=np.int32),(row,col)),shape=(len(ix),len(ix))).tocsr()
def get(i,L=11,b=B,fall=False):
    j,*o=orders[i]
    terms=len(power(3))
    curr=np.zeros((36,terms),dtype=np.int32)
    for pos,c in enumerate(g[j-1]):
        t=expand(tuple(sorted(o.index(w)for w in c)),L,b)
        curr[pos,:len(t)]=t
    grid=curr[lines].sum(axis=1,dtype=np.int32)
    forms=(grid[R]-grid[0]).T
    pairs=[p for p in power(2) if p[-1]<=L]
    raw=np.zeros((len(power(5)),len(pairs),12),dtype=np.int32)
    for a,pair in enumerate(pairs):raw[shift2(pair),a]=forms
    w=raw.reshape(len(raw),-1)
    if fall:w=falling()@w
    mask=np.any(w,axis=1)
    w=w[mask]
    global norm,rowpower
    a=9
    norm=np.array([a**(2-sum(q!=0 for q in t)) for t in pairs for _ in range(12)])
    rowpower=np.array([a**sum(q!=0 for q in t) for t in power(5)])[mask]
    return w,pairs
from scipy.optimize._highspy._core import _Highs
import resource,dixon
def solveopt(i,w,pairs,n=144,fall=False):
    A=csr_matrix(w,dtype=np.float64)
    A.data*=norm[A.indices]
    A.data*=np.repeat(rowpower,np.diff(A.indptr))
    A.data/=65536.
    m,h=A.shape
    C=A.T.tocsr()
    q=_Highs()
    for k,v in (('output_flag',False),('threads',1),('presolve','off'),('solver','simplex'),('simplex_strategy',1),('time_limit',90.),('primal_feasibility_tolerance',1.e-8),('dual_feasibility_tolerance',1.e-8)):
        q.setOptionValue(k,v)
    ub=np.full(m,q.getInfinity());ub[0]=1.
    q.addVars(m,np.zeros(m),ub)
    ids=np.arange(m,dtype=np.int32)
    q.changeColsCost(m,ids,np.ones(m))
    q.changeColCost(0,-1.e10)
    S=np.arange(n)
    start=0
    for repeat in range(24):
        D=C[S[start:]]
        z=np.zeros(D.shape[0])
        q.addRows(len(z),z,z,D.nnz,D.indptr,D.indices,D.data)
        start=len(S)
        q.run()
        stat=q.getModelStatus()
        info=q.getInfo()
        sol=q.getSolution()
        print('warm',i+1,len(S),stat,q.getObjectiveValue(),info.simplex_iteration_count,time.process_time(),resource.getrusage(resource.RUSAGE_SELF).ru_maxrss,flush=True)
        if int(stat)!=7:return
        if q.getObjectiveValue()<-.5:
            cost=np.abs(C@np.array(sol.col_value));cost[S]=0
            selected=[j for j in np.argsort(-cost)[:80]if cost[j]>1.e-7]
            if not selected:return
            S=np.r_[S,selected];continue
        x=-np.array(sol.row_dual)/1.e10
        # solution can be reconstructed from the LP vector below
        prod=A[:,S]@x
        print(i+1,len(S),sum(abs(x)>1e-8),min(prod),prod[0],max(abs(x)),time.process_time(),flush=True)
        if prod[0]>.9 and min(prod)>-1e-4:
            # Remove the perturbation used for pricing before lifting.
            q.changeColsCost(m,ids,np.zeros(m))
            q.changeColCost(0,-1.e4)
            q.run()
            if int(q.getModelStatus())!=7 or q.getObjectiveValue()<-.5:return
            allz=dixon.exact_active(w,S,q)
            print('rational',bool(allz),time.process_time(),flush=True)
            if allz:
                return ['fall' if fall else 'quad',*[[a,b,*allz[12*j:12*j+12]]for j,(a,b) in enumerate(pairs) if any(allz[12*j:12*j+12])]]
        return


def test(i,L=11,b=B,fall=False):
    print("test",i+1,L,b,fall,time.process_time(),flush=True)
    w,pairs=get(i,L,b,fall)
    cert=solveopt(i,w,pairs,12*(L+1),fall)
    if cert:
        j,*o=orders[i]
        try:verify(g[j-1],o,cert,L,b)
        except AssertionError:
            print("invalid",i+1,L,flush=True)
            return
        return cert
def branch(i,L,b,depth=0):
    # Initially try unshifted certificates, at deeper levels with integer basis.
    if depth==0:
        z=test(i,L,b)
        if z:return z
    z=test(i,L,b,True)
    if z:return z
    if depth==3:return
    lo=branch(i,L-1,b,depth+1)
    if not lo:return
    p=b[L-1]+1
    while any(p%v==0 for v in range(2,p)):p+=1
    hi=branch(i,L,tuple(range(p+2*L-2,p-1,-2))+b[L:],depth+1)
    if hi:return ['min',lo,hi]
