"""Search for integer certificates after shifting the gaps between the primes."""
from pathlib import Path
import sys,gzip
base=Path(__file__).resolve().parents[2]/'proofs'

sys.path[:0]=[str(base),str(base/'search')]
from lower_lp import *
from model import parse
from quick import exact
from itertools import product
L=11
deg=4 if sys.argv[1]=="4333" else 3
from itertools import combinations_with_replacement
from functools import lru_cache
BASE=tuple(range(20,0,-2))+(1,)
trip=list(combinations_with_replacement(range(12),deg))
ids={v:i for i,v in enumerate(trip)}
four=list(combinations_with_replacement(range(12),deg+1))
idx={v:i for i,v in enumerate(four)}
ix=np.array([[idx[tuple(sorted(t+(j,)))]for t in trip]for j in range(12)])
@lru_cache(None)
def expand(t):
    col=np.zeros(len(trip),dtype=np.int32)
    for a in product(*[(0,*range(i+1,L+1))for i in t]):
        c=prod(BASE[i]for i,u in zip(t,a)if u==0)
        col[ids[tuple(sorted(a+(0,)*(deg-len(a))))]]+=c
    return col
def mat(spec,o):
    h=np.zeros((14,len(trip)),dtype=np.int32)
    for i,line in enumerate(spec[1]):
        for a in line:
            for n in range(2,len(a)+1):
                for t in combinations(a,n):
                    h[i]+=expand(tuple(sorted(o.index(r)for r in t)))
    w=(h[1:]-h[0]).T
    V=np.zeros((len(four),12,13),dtype=np.int32)
    V[ix,np.arange(12)[:,None]]=w
    return V.reshape(len(V),-1)
def solve(spec,o):
    W=mat(spec,o)
    if not W[0].any():return
    W=W[np.any(W,axis=1)]
    m,n=W.shape
    A=csr_matrix(-W.astype(float))
    for k in range(3):
        if k<2:
            b=np.ones(m)if k==0 else np.r_[1,np.zeros(m-1)]
            r=linprog(np.zeros(n),A_ub=A,b_ub=-b,bounds=(None,None),method='highs',options={'threads':1,'time_limit':4})
            if not r.success:continue
            x=r.x
        else:
            c=np.r_[np.zeros(n),-np.ones(m)]
            r=linprog(c,A_ub=hstack([A,eye(m)],format='csr'),b_ub=np.zeros(m),bounds=[(None,None)]*n+[(1,1)]+[(0,1)]*(m-1),method='highs',options={'threads':1,'time_limit':4})
            if not r.success:continue
            x=r.x[:n]
        z=exact(W,x,np.einsum('ij,j->i',W,x),n)
        if z and sum(int(c)*y for c,y in zip(W[0],z))>0:
            return ['shifted',[[-sum(z[j:j+13]),*z[j:j+13]]for j in range(0,n,13)]]

def search(spec,o):
    global L,BASE
    tests=[(11,tuple(range(20,0,-2))+(1,)),
           (10,tuple(range(20,0,-2))+(1,)),
           (10,tuple(range(22,0,-2))),
           (11,tuple(range(24,2,-2)))]
    rows=[]
    for i,(L,BASE) in enumerate(tests):
        expand.cache_clear()
        p=solve(spec,o)
        if not i:
            if p:return p
        elif p:rows.append(p[1])
        else:return
    return ['min',*rows]

if __name__=='__main__':
    tag=sys.argv[1]
    data=[parse(l)for l in open(tag+'.raw')]
    with open(tag+'.rem1')as f,open(tag+'.ans','w')as out:
        for i,(l,k)in enumerate(zip(open(tag+'.final'),f),1):
            if k.startswith('null'):
                j,*o=map(int,l.split())
                c=search(data[j-1],o)
                print(i,j,c[0]if c else 'open',time.process_time(),flush=True)
                k=json.dumps(c,separators=(',',':'))+'\n'
            out.write(k)
