"""Additional search for integer weights of polynomial combinations."""
from pathlib import Path
import sys
base=Path(__file__).resolve().parents[2]/'proofs'

sys.path[:0]=[str(base),str(base/'search')]
from model import parse
from lower_lp import *
from mixed import *
from lift_lp import mat
from simple import unbounded
from itertools import permutations
import simple,quick,lift_lp,gzip,lower_lp,json,time
exact=simple.exact=quick.exact
def lowerbounds(W0):
    idx=lower_lp.mapper(len(W0)-66)
    width=W0.shape[1]
    N=11*13
    M=np.zeros((1+idx.max(),11,width),dtype=np.int32)
    M[idx,np.arange(11)[:,None]]=W0
    W=np.hstack([M[:,:,:13].reshape(len(M),N),M[:,:,13:].reshape(len(M),-1)])
    W=W[np.any(W,axis=1)]
    m,n=W.shape
    r=linprog(-W.sum(axis=0).astype(float),A_ub=csr_matrix(-W.astype(float)), b_ub=np.zeros(m),bounds=[(-1,1)]*N+[(0,1)]*(n-N),method='highs',options={'threads':1,'time_limit':2})
    if not r.success or r.fun>=-1e-6:return
    z=exact(W,r.x,np.einsum("ij,j->i",W,r.x))
    if not z:return
    ans=[]
    for i in range(11):
        u=z[13*i:13*i+13]
        a=N+(width-13)*i
        ans.append([-sum(u)]+u+z[a:a+width-13])
    return ans

class Bare:
    def __init__(self,spec,o,c):
        rows=[r[:14]for r in c[1]]
        self.M=None
        if sum(abs(t)for r in rows for t in r)>10**13:return
        x=np.array(rows,dtype=np.int64)
        x[1:]=x[1:]-x[:-1]
        self.delta=x[np.argsort(o)]
        self.spec=spec
        self.R=np.zeros([11,len(spec[2])],dtype=np.int64)
        Q=np.zeros([11,11,11],dtype=np.int64)
        for k,line in enumerate(spec[1]):
            for word in line:
                if len(word)>=3:self.R[:,spec[2].index(word)]+=self.delta[:,k]
                for u,v in combinations(word,2):Q[:,u,v]+=self.delta[:,k]
        self.M=sum(Q.transpose(t)for t in permutations(range(3)))
    def test(self,o):
        if self.M is None or np.any(self.R[o].cumsum(0)<0):return
        t=self.M[np.ix_(o,o,o)].cumsum(0).cumsum(1).cumsum(2)
        if np.any(t<0):return
        b=len(lower_lp.facts(self.spec,o,0)[2])
        return [0,[r+[0]*b for r in self.delta[o].cumsum(0).tolist()]]

class Cache:
    def __init__(self,spec,o,c):
        assert c[0]=='mixed'
        rows=c[1]
        self.rows=[rows[o.index(i)]for i in range(11)]
        self.ineq=[([o[i]for i in a],[o[i]for i in b],k,z) for a,b,k,z in c[2]]
        f=Counter()
        for i,row in enumerate(self.rows):
            for r,line in zip(row,spec[1]):
                if r:
                    for T in line:
                        for u,v in combinations(T,2):f[tuple(sorted([i,u,v]))]+=r
        for a,b,k,z in self.ineq:
            if len(b)==3:f[tuple(sorted(b))]+=k*z
        self.M=None
        if sum(map(abs,f.values()))>10**17:return
        self.M=np.zeros([11,11,11],dtype=np.int64)
        for t,r in f.items():
            for a in permutations(t):self.M[a]+=r
    def test(self,o):
        if self.M is None:return
        v=self.M[np.ix_(o,o,o)].cumsum(0).cumsum(1).cumsum(2)
        if np.any(v<0):return
        q=[]
        for a,b,c,z in self.ineq:
            s=sorted(o.index(i)for i in a)
            t=sorted(o.index(i)for i in b)
            if dominates(s,t)<c:return
            q.append((s,t,c,z))
        return ['mixed',[self.rows[i]for i in o],q]
def build(W,E,spec,o):
    m,n=W.shape
    # First only the bounds for the higher terms by cubic monomials are used.
    for full in [False,True]:
        if not full:
            ids=[j for j,(a,b,c) in enumerate(E)if len(a)==4 and len(b)==3]
            V=W[:,list(range(143))+[143+i for i in ids]]
            V=V[np.any(V,axis=1)]
            F=[E[j]for j in ids]
        else:
            V=W;F=E
        h,t=V.shape
        r=linprog(-V.sum(axis=0).astype(float),A_ub=csr_matrix(-V.astype(float)), b_ub=np.zeros(h),bounds=[(-1,1)]*143+[(0,1)]*(t-143),method='highs',options={'threads':1,'time_limit':2})
        if not r.success or r.fun>=-1e-6:continue
        X=np.einsum("ij,j->i",V,r.x)
        z=exact(V,r.x,X)
        if z:
            qs=[(a,b,c,int(q)) for q,(a,b,c) in zip(z[143:],F)if q]
            rows=[]
            for l in range(11):
                y=list(map(int,z[13*l:13*l+13]))
                rows.append([-sum(y)]+y)
            return ['mixed',rows,qs]
tag=sys.argv[1]
data=[parse(l) for l in open(tag+'.raw')]
prev=0;C=Counter()
with open(tag+'.rem1','w')as f:
    for i,l in enumerate(open(tag+'.final'),1):
        j,*o=map(int,l.split())
        if j!=prev:
            history=[]
            prev=j
        spec=data[j-1];mode='cache'
        for item in reversed(history):
            c=item.test(o)
            if c:break
        else:
            Q=lower_lp.matrix(spec,o,0)
            w=unbounded(Q,3)
            if not w:w=lowerbounds(Q)
            if w:
                c=[0,w]
                mode="bounds" if any(any(r[14:])for r in w) else "bare"
                if mode=="bare":
                    history.append(Bare(spec,o,c))
                    if len(history)>36:history.pop(0)
            else:
                W,E=mat(spec,o)
                c=build(W,E,spec,o)
                if c:
                    mode='mixed';history.append(Cache(spec,o,c))
                    if len(history)>36:history.pop(0)
                else:
                    mode='open'
                    print("open",i,j,flush=True)
        C[mode]+=1
        print(json.dumps(c,separators=(',',':')),file=f,flush=True)
        if i%100==0:print('stage',i,C,time.process_time(),flush=True)
print('tot',sum(C.values()),C,time.process_time())
