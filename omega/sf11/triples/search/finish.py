"""Additional search over monomials of degree four."""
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
import simple,quick,lift_lp,gzip
exact=simple.exact=quick.exact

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
    # lower and upper c drop coefficient proportional. first pass subset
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
data=[parse(l) for l in open('input')]
prev=0;C=Counter()
with gzip.open('remaining.new.gz','wt',compresslevel=2)as f:
    for i,(l,k) in enumerate(zip(open('remaining.orders'),open('linear.out')),1):
        j,*o=map(int,l.split())
        if j!=prev:
            history=[]
            prev=j
        if k.startswith('null'):
            spec=data[j-1];mode='cache'
            for item in reversed(history):
                c=item.test(o)
                if c:break
            else:
                w=unbounded(lower_lp.matrix(spec,o,0),3)
                if w:c=[0,w];mode='bare'
                else:
                    W,E=mat(spec,o)
                    c=build(W,E,spec,o) or lift_lp.solve(spec,o)
                    if c:
                        mode='mixed';history.append(Cache(spec,o,c))
                        if len(history)>36:history.pop(0)
                    else:
                        mode='open'
                        print("open",i,j,flush=True)
            C[mode]+=1
            k=json.dumps(c,separators=(',',':'))+'\n'
        else:C['first']+=1
        f.write(k)
        if i%500==0:print('stage',i,C,time.process_time(),flush=True)
print('tot',i,C,time.process_time())
