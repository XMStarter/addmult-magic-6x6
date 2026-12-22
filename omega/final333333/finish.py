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
profile='333333'
from check import verify
sys.path.insert(1,str(Path(__file__).resolve().parent.parent/'final4333'))
import quick
warnings.simplefilter('ignore',OptimizeWarning)
out=Path(sys.argv[1])
known={int(raw.split(b' ',1)[0]) for raw in out.open('rb')}
orders={i:list(map(int,l.split())) for i,l in enumerate(open('../unit10/l'+profile)) if i+1 not in known}
needed={entry[0]-1 for entry in orders.values()}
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
def hunt(i,L,b,depth):
    j,k,*o=orders[i]
    if L<10 and b[-1]==2 and o[-1]==9:
        parity={sum(9 in g[j-1][pos]for pos in line)%2 for line in lines}
        if len(parity)>1:return ['parity']
    for d in [3,2]:
        z=solve(i,L,b,degree=d,modes=(1,0,2))
        if z:return z
    if depth<=0 or L==0:return
    # The first branch fixes the smallest remaining prime.
    lo=hunt(i,L-1,b,depth-1)
    if not lo:return
    p=b[L-1]+1
    while any(p%v==0 for v in range(2,p)):p+=1
    newb=tuple(range(p+2*L-2,p-1,-2))+b[L:]
    hi=hunt(i,L,newb,depth-1)
    if hi:return ['min',lo,hi]
from math import comb as binom
def splitmat(i,L,b,changes):
    n,k,*o=orders[i]
    ranks=[tuple(sorted(o.index(w) for w in c))for c in g[n-1]]
    count=len(power(3))
    curr=np.zeros((36,count),dtype=np.int32)
    for p,r in enumerate(ranks):
        t=expand(r,L,b)
        curr[p,:len(t)]=t
    grid=curr[lines].sum(axis=1,dtype=np.int32)
    forms=(grid[R]-grid[0]).T
    ix=power(3)
    for a,c in changes:
        x=a+1;y=c+1
        new=forms.copy()
        for term,r in ix.items():
            n=term.count(x)
            for k in range(1,n+1):
                u=list(term)
                for _ in range(k):
                    u.remove(x);u.append(y)
                new[ix[tuple(sorted(u))]]+=binom(n,k)*forms[r]
        forms=new
    width=len(power(4))
    w=np.zeros((width,L+1,12),dtype=np.int32)
    for j in range(L+1):w[shift(4)[j],j]=forms
    m=w.reshape(len(w),-1)
    return m[np.any(m,axis=1)]
def find(i,L,b,changes,modes=(1,0,2)):
    w=splitmat(i,L,b,changes)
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
def split(i,L=10,b=B,changes=()):
    for a in range(L):
        for c in range(a+1,L):
            z=find(i,L,b,changes+((a,c),),modes=(1,))
            if not z:continue
            u=find(i,L,b,changes+((c,a),))
            if u:return ['cut',a,c,z,u]

def direct(i):
    return solve(i,degree=3,modes=(1,0,2))

def minimum(i):
    return hunt(i,10,B,3)

def main():
    unfinished=set(orders)
    print('initial',len(unfinished),flush=True)
    for method in (direct,minimum,split):
        with out.open('a')as f:
            for i in sorted(unfinished):
                j,k,*o=orders[i]
                z=method(i)
                if z:
                    verify(g[j-1],o,z)
                    print(i+1,json.dumps(z,separators=(',',':')),file=f,flush=True)
                    unfinished.remove(i)
                print(method.__name__,i+1,j,'ok'if z else 'open',time.process_time(),flush=True)
        print('after',method.__name__,'left',len(unfinished),time.process_time(),flush=True)
        if not unfinished:break
    for i in sorted(unfinished):print('open',i+1,orders[i][0])
if __name__=='__main__':main()
