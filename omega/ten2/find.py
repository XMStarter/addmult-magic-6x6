from verify import *
from fractions import Fraction
from math import lcm
import numpy as np
from scipy.optimize import linprog
from scipy.sparse import csr_matrix
from itertools import combinations_with_replacement
from functools import lru_cache
import warnings,time
warnings.filterwarnings('ignore',message='Unrecognized options')

@lru_cache(None)
def mapper(nhi):
    pairs=list(combinations_with_replacement(range(n),2))+[(n+i,) for i in range(nhi)]
    sums=[tuple(sorted(t+(v,)))for v in range(n)for t in pairs]
    ix={t:i for i,t in enumerate(sorted(set(sums)))}
    return pairs,len(ix),np.array([ix[t]for t in sums]).reshape(n,-1)

@lru_cache(None)
def expanded(t):
    if len(t)==1:return [t]
    return [tuple(sorted((i,j))) for i in range(t[0],n) for j in range(t[1],n)]

def matrix(forms,data):
    nhi=sum(len(w)>2 for w in data)
    labels,h,ix=mapper(nhi)
    X=np.zeros((len(forms),len(labels)),dtype=np.int64)
    for i,form in enumerate(forms):
        row=Counter()
        for c,t in form:
            for mon in expanded(t):row[mon]+=c
        X[i]=[row[t] for t in labels]
    X[1:14]-=X[0]
    return X[1:].T,h,ix

def find(W,b,mode):
    W=W[np.any(W,axis=1)]
    f,m=W.shape
    B=csr_matrix(-W.astype(float))
    group=[(None,None)]*13+[(0,None)]*(b-13)
    for interior in (True,False):
        bounds=group if interior else [(-1,1)]*13+[(0,1)]*(b-13)
        r=linprog(np.zeros(m) if interior else -W.sum(axis=0), A_ub=B,b_ub=-np.ones(f) if interior else np.zeros(f),bounds=bounds*mode,method='highs',options={'threads':1})
        if not r.success or (not interior and r.fun>-1e-6):continue
        if interior:
           for scale in [1,2,3,4,8,16,32,128,1000,10000,100000,1000000,10000000]:
               if max(abs(r.x))*scale>10**10:break
               z=np.rint(r.x*scale).astype(np.int64)
               y=W@z
               if min(y)>=0 and max(y)>0:
                   return [[-sum(map(int,z[j:j+13])),*map(int,z[j:j+b])] for j in range(0,m,b)]
        for cap in [100,10000,1000000]:
            q=[Fraction(float(x)).limit_denominator(cap) for x in r.x]
            d=lcm(*(x.denominator for x in q))
            z=np.array([int(x*d) for x in q],dtype=object)
            y=W@z
            if min(y)>=0 and max(y)>0:
                return [[-sum(z[j:j+13]),*z[j:j+b]] for j in range(0,m,b)]

def solve(data,order):
    forms=problem(data,order)
    W,h,ix=matrix(forms,data)
    b=W.shape[1]
    cert=find(W,b,1)
    if cert:return cert
    Z=np.zeros((h,n,b),dtype=np.int64)
    Z[ix,np.arange(n)[:,None]]=W
    return find(Z.reshape(h,-1),b,n)

if __name__=='__main__':
    grids=[parse(l) for l in open('input')]
    orders=open('orders').readlines()
    counts=Counter()
    with open('proof','w') as stream:
      for p,line in enumerate(orders,1):
        i,k,*order=map(int,line.split())
        current=grids[i-1]
        cert=solve(current,order)
        if cert:verify(current,order,cert)
        else:print('open',p,i,flush=True)
        counts[len(cert or [])]+=1
        print(json.dumps(cert,separators=(',',':')),file=stream)
        if p%100==0:print(p,counts,time.process_time(),flush=True)
    print(len(grids),len(orders),counts,time.process_time())
