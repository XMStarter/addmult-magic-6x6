from lower import *
from model import parse
from scipy.optimize import linprog
from scipy.sparse import csr_matrix
from scipy.sparse import hstack,eye
import sys,time,json,warnings
import numpy as np
from functools import lru_cache
from itertools import combinations_with_replacement
warnings.filterwarnings('ignore',message='Unrecognized options')
@lru_cache(None)
def mapper(t):
    M=list(combinations_with_replacement(range(11),2))+[(11+i,)for i in range(t)]
    V=[tuple(sorted((j,)+m)) for j in range(11)for m in M]
    idx={v:i for i,v in enumerate(sorted(set(V)))}
    return np.array([idx[x]for x in V]).reshape(11,-1)
@lru_cache(None)
def pair(u,v):
    a,b=np.triu_indices(11)
    x,y=1*(a>=u)*(b>=v),1*(a>=v)*(b>=u)
    return x+(a!=b)*y

def matrix(record,o,mode):
    terms,by,bounds=facts(record,o,mode)
    t=len(terms)
    rows=np.zeros((14+len(bounds),66+t),dtype=np.int64)
    for k,line in enumerate(record[1]):
        for word in line:
            for i,j in combinations(word,2):rows[k,:66]+=pair(o.index(i),o.index(j))
            if len(word)>=3:
                for j in by[word]:rows[k,66+j]+=1
    rows[1:14]-=rows[0]
    for k,(i,u,v,c)in enumerate(bounds,14):
        rows[k,66+i]=-1
        if v is None:rows[k,66+u]=1
        else:rows[k,:66]=c*pair(u,v)
    return rows[1:].T

def find(W0,deg,strict=False,timebound=2):
    if deg==2:W=W0
    else:
        idx=mapper(len(W0)-66)
        W=np.zeros((1+idx.max(),11,W0.shape[1]),dtype=np.int64)
        W[idx,np.arange(11)[:,None]]=W0
        W=W.reshape(len(W),-1)
    W=W[np.any(W,axis=1)]
    m,n=W.shape;t=W0.shape[1]
    bounds=([(None,None)]*13+[(0,None)]*(t-13))*(n//t)
    if strict:
        r=linprog(np.zeros(n),A_ub=csr_matrix(-W.astype(float)), b_ub=-np.ones(m),bounds=bounds,method='highs',options={'threads':1,'time_limit':timebound})
    else:
        bd=([(-1,1)]*13+[(0,1)]*(t-13))*(n//t)
        r=linprog(-W.sum(axis=0).astype(float),A_ub=csr_matrix(-W.astype(float)), b_ub=np.zeros(m),bounds=bd,method='highs',options={'threads':1,'time_limit':timebound})
    if not r.success:return
    if not strict and r.fun>=-1e-6:return
    for scale in [1,2,3,4,5,6,10,12,24,60,120,360,3600,10000,1000000,100000000]:
        if max(abs(r.x))*scale>1.e10:continue
        z=np.rint(r.x*scale).astype(np.int64)
        if min(W@z)>=0 and max(W@z)>0:
            return [[-sum(map(int,z[j:j+13])),*map(int,z[j:j+t])]for j in range(0,n,t)]

def solve(record,o):
    for mode in [0,1]:
        W=matrix(record,o,mode)
        for deg in [2,3]:
            for strict in [True,False]:
                c=find(W,deg,strict)
                if c:
                    verify(record,o,[mode,c])
                    return ['extra',[mode,c]]
