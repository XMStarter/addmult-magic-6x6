"""Linear combinations with quadratic multipliers in some of the gaps."""
from finish import *
from math import prod

@lru_cache(40)
def shift2(pair):
    return np.array([power(5)[tuple(sorted(t+pair))]for t in power(3)],dtype=np.int32)

def quadratic(i,k,L=10,b=B,method=1):
    j,_,*o=orders[i]
    terms=len(power(3))
    curr=np.zeros((36,terms),dtype=np.int32)
    for pos,c in enumerate(g[j-1]):
        t=expand(tuple(sorted(o.index(w)for w in c)),L,b)
        curr[pos,:len(t)]=t
    grid=curr[lines].sum(axis=1,dtype=np.int32)
    forms=(grid[R]-grid[0]).T
    pairs=[(0,t)for t in range(L+1)]+[(k,t)for t in range(1,L+1)]
    raw=np.zeros((len(power(5)),len(pairs),12),dtype=np.int32)
    for a,pair in enumerate(pairs):raw[shift2(pair),a]=forms
    w=raw.reshape(len(raw),-1)
    w=w[np.any(w,axis=1)]
    A=csr_matrix(-w.astype(float))
    m,n=A.shape
    opts=dict(method='highs',options={'threads':1,'time_limit':6,'presolve':True})
    rhs=np.r_[-1,np.zeros(m-1)]if method==1 else -np.ones(m)
    sol=linprog(np.zeros(n),A_ub=A,b_ub=rhs,bounds=(None,None),**opts)
    if not sol.success:return
    z=exact(w,sol.x)
    if not z:return
    return ['quad',*[[a,b,*z[12*j:12*j+12]] for j,(a,b) in enumerate(pairs) if any(z[12*j:12*j+12])]]

def add_weights(i):
    for k in (10,1,2,9,3,7,5,8,6,4):
        z=quadratic(i,k)
        print('try',i+1,k,bool(z),time.process_time(),flush=True)
        if z:return z

if __name__=='__main__':
    with out.open('a')as f:
        for i,(j,_,*o) in orders.items():
            z=add_weights(i)
            if z:
                verify(g[j-1],o,z)
                print(i+1,json.dumps(z,separators=(',',':')),file=f,flush=True)
            else:print('open',i+1,j,flush=True)
