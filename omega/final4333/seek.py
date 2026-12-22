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
import quick
warnings.simplefilter('ignore',OptimizeWarning)
profile=os.environ.get('PROFILE','4333')
orders=[list(map(int,l.split())) for l in open('../unit10/l'+profile)]
needed={entry[0]-1 for entry in orders}
g={i:tuple(tuple(map(int,x.replace('_',''))) for x in l.split()[1:]) for i,l in enumerate(open('../unit10/g'+profile)) if i in needed}
R=list(range(1,11))+[12,13]
lines=[[6*i+j for j in range(6)]for i in range(6)]+[[6*i+j for i in range(6)]for j in range(6)]+[[7*i for i in range(6)],[5*i+5 for i in range(6)]]
B=(19,17,15,13,11,9,7,5,3,2)
@lru_cache(None)
def power(d):
    return {t:i for i,t in enumerate(comb(range(11),d))}
@lru_cache(None)
def shift(d):
    T=power(d)
    return np.array([[T[tuple(sorted(t+(j,)))]for t in power(d-1)]for j in range(11)])
@lru_cache(1400)
def expand(t,L,b):
    if not t:return np.array([1],dtype=np.int32)
    d=len(t); e=t[0]; prev=expand(t[1:],L,b)
    out=np.zeros(len(power(d)),dtype=np.int32)
    ix=shift(d)
    out[ix[0]]=b[e]*prev
    for j in range(e+1,L+1):out[ix[j]]+=prev
    return out

def matrix(i,L,b,degree,up):
    n,k,*o=orders[i]
    ranks=[tuple(sorted(o.index(w) for w in c))for c in g[n-1]]
    h=[v for v,t in enumerate(ranks)if len(t)>degree]
    if h and up:
        upper={frozenset()}
        for p in h:
            t=ranks[p]
            others=frozenset(v for v in h if len(ranks[v])>=len(t) and all(a<=c for a,c in zip(ranks[v],t)))
            upper|={m|others for m in upper}
        upper.remove(frozenset())
    else:upper=[(v,)for v in h]
    count=len(power(degree))
    curr=np.zeros((36,count+len(upper)),dtype=np.int32)
    for p,r in enumerate(ranks):
        t=expand(r,L,b)
        w=min(count,len(t));curr[p,:w]=t[:w]
    for j,z in enumerate(upper):
        for v in z:curr[v,count+j]=1
    grid=curr[lines].sum(axis=1,dtype=np.int32)
    forms=(grid[R]-grid[0]).T
    # Comb indices with leading zeros give all terms of degree <=degree.
    width=len(power(degree+1))
    w=np.zeros((width+(L+1)*len(upper),L+1,12),dtype=np.int32)
    for j in range(L+1):
        w[shift(degree+1)[j],j]=forms[:count]
        w[width+j*len(upper):width+(j+1)*len(upper),j]=forms[count:]
    m=w.reshape(len(w),-1)
    return m[np.any(m,axis=1)]
def exact(w,x):
    val=w@x
    if val[0]<.5:return
    # Try small common denominator.
    for scale in [1,10,100,1000,10000,100000]:
        y=np.rint(x*scale)
        if np.max(abs(y))>1.e9:break
        z=y.astype(np.int64)
        if min(w@z)>=0 and w[0]@z>0:
            return z.tolist()
    z=quick.exact(w,x,val,len(x))
    if z and sum(a*int(b)for a,b in zip(z,w[0]))>0:return z
def solve(i,L=10,b=B,degree=2,up=True,modes=(1,)):
    w=matrix(i,L,b,degree,up)
    A=csr_matrix(-w.astype(float))
    m,n=A.shape
    for mode in modes:
        opts=dict(method='highs',options={'threads':1,'time_limit':1,'presolve':True})
        if mode<2:
            rhs=-np.ones(m)if mode==0 else np.r_[-1,np.zeros(m-1)]
            r=linprog(np.zeros(n),A_ub=A,b_ub=rhs,bounds=(None,None),**opts)
        else:
            c=np.r_[np.zeros(n),-np.ones(m)]
            r=linprog(c,A_ub=hstack([A,eye(m)],format='csr'),b_ub=np.zeros(m),bounds=[(None,None)]*n+[(1,1)]+[(0,1)]*(m-1),**opts)
        if r.success:
            z=exact(w,r.x[:n])
            if z:
                return [[j,*z[12*j:12*j+12]] for j in range(L+1) if any(z[12*j:12*j+12])]
def attempt(i,d):
    t=solve(i,degree=d,modes=(1,0,2))
    if t:return t
if __name__=='__main__':
    d=int(sys.argv[1])
    out=sys.argv[2]
    known={int(l.split()[0])for l in open(out)} if os.path.exists(out) else set()
    left=solved=0
    with open(out,'a')as f:
        for i in range(len(orders)):
            if i+1 in known:continue
            t=attempt(i,d)
            if t:
                solved+=1
                print(i+1,json.dumps(t,separators=(',',':')),file=f,flush=True)
            else:
                left+=1
                print("open",i+1,orders[i][0],time.process_time(),flush=True)
            if (i+1)%25==0:print("processed",i+1,solved,left,time.process_time(),flush=True)
            if time.process_time()>float(sys.argv[3]):break
    print("solved",solved,"left",left,"cpu",time.process_time())
