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
def solve(spec,o):
    W,E=mat(spec,o)
    m,n=W.shape
    # Bound the total coefficient. Minimise the sum of the weights of the auxiliary inequalities.
    T=np.vstack([W,W.sum(axis=0,keepdims=True)])
    r=linprog(np.r_[np.zeros(143),np.ones(n-143)],A_ub=csr_matrix(-T.astype(float)), b_ub=np.r_[np.zeros(m),-1000],bounds=[(None,None)]*143+[(0,None)]*(n-143),method='highs',options={'threads':1,'time_limit':1})
    if not r.success:return
    v=np.einsum("ij,j->i",W,r.x)
    z=exact(W,r.x,v)
    if z:
        qs=[(a,b,c,int(q)) for q,(a,b,c) in zip(z[143:],E)if q]
        rows=[]
        for l in range(11):
            y=list(map(int,z[13*l:13*l+13]))
            rows.append([-sum(y)]+y)
        return ['mixed',rows,qs]
tag=sys.argv[1]
data=[parse(l) for l in open(tag+'.raw')]
prev=0;C=Counter()
prefix=Path(tag+'.pref')
early=prefix.read_text().splitlines(True) if prefix.exists()else None
with open(tag+'.rem1','w')as f:
    for i,l in enumerate(open(tag+'.final'),1):
        if early and not early[i-1].startswith('null'):
            C['prior']+=1
            f.write(early[i-1])
            continue
        j,*o=map(int,l.split())
        if j!=prev:
            history=[]
            prev=j
        spec=data[j-1];mode='cache'
        for item in reversed(history):
            c=item.test(o)
            if c:break
        else:
            c=solve(spec,o)
            if c:
                mode='mixed';history.append(Cache(spec,o,c))
                if len(history)>36:history.pop(0)
            else:
                mode='open'
                print('open',i,j,flush=True)
        C[mode]+=1
        print(json.dumps(c,separators=(',',':')),file=f,flush=True)
        if i%100==0:print('stage',i,C,time.process_time(),flush=True)
print('tot',sum(C.values()),C,time.process_time())
