from finish import *
from scipy.sparse import vstack
@lru_cache(80)
def shift2(pair):
    return np.array([power(5)[tuple(sorted(t+pair))]for t in power(3)],dtype=np.int32)
def get(i,L=11,b=B):
    j,*o=orders[i]
    terms=len(power(3))
    curr=np.zeros((36,terms),dtype=np.int32)
    for pos,c in enumerate(g[j-1]):
        t=expand(tuple(sorted(o.index(w)for w in c)),L,b)
        curr[pos,:len(t)]=t
    grid=curr[lines].sum(axis=1,dtype=np.int32)
    forms=(grid[R]-grid[0]).T
    pairs=list(power(2))
    raw=np.zeros((len(power(5)),len(pairs),12),dtype=np.int32)
    for a,pair in enumerate(pairs):raw[shift2(pair),a]=forms
    w=raw.reshape(len(raw),-1)
    mask=np.any(w,axis=1)
    w=w[mask]
    global norm,rowpower
    a=9
    norm=np.array([a**(2-sum(q!=0 for q in t)) for t in pairs for _ in range(12)])
    rowpower=np.array([a**sum(q!=0 for q in t) for t in power(5)])[mask]
    return w,pairs
def solveopt(i,w,pairs,n=144):
    A=csr_matrix(w,dtype=np.float64)
    A.data*=norm[A.indices]
    A.data*=np.repeat(rowpower,np.diff(A.indptr))
    A.data/=65536.
    m,h=A.shape
    # max y0 subject to |A^t y|<=1, y>=0.
    c=np.zeros(m);c[0]=-16.
    C=A.T.tocsr();bound=np.ones(h)
    S=np.arange(n)
    for repeat in range(24):
        D=C[S]
        r=linprog(np.ones(m),A_eq=D,b_eq=np.zeros(len(S)),bounds=[(1,1)]+[(0,None)]*(m-1),method='highs-ds',options={'threads':1,'time_limit':10,'presolve':True})
        if r.success:
            cost=np.abs(C@r.x); cost[S]=0
            print('active',i+1,len(S),max(cost),time.process_time(),flush=True)
            selected=[j for j in np.argsort(-cost)[:60]if cost[j]>1.e-7]
            if not selected:return
            S=np.r_[S,selected];continue
        print('dual',r.status,len(S),time.process_time(),flush=True)
        r=linprog(c,A_ub=vstack([D,-D],format='csr'),b_ub=np.ones(2*len(S)),method='highs-ds',options={'threads':1,'time_limit':12,'primal_feasibility_tolerance':1e-9,'dual_feasibility_tolerance':1e-9,'presolve':True})
        if not r.success:
            print(i+1,len(S),'status',r.message,time.process_time(),flush=True)
            return
        cost=np.abs(C@r.x)
        v=r.ineqlin.marginals
        x=v[len(S):]-v[:len(S)]
        prod=A[:,S]@x
        print(i+1,len(S),r.fun,max(cost),sum(abs(x)>1e-8),min(prod),prod[0],time.process_time(),flush=True)
        if prod[0]>.9 and min(prod)>-1e-6 and r.fun>-1e8:
            z=exact(w[:,S]*norm[S],x)
            print('rational',bool(z),time.process_time(),flush=True)
            if z:
                allz=[0]*h
                for a,t in zip(S,z):allz[a]=int(t)*int(norm[a])
                return ['quad',*[[a,b,*allz[12*j:12*j+12]]for j,(a,b) in enumerate(pairs) if any(allz[12*j:12*j+12])]]
        cost[S]=0
        added=[j for j in np.argsort(-cost)[:80]if cost[j]>1.00001]
        if not added:return
        S=np.r_[S,added]
for i,(j,*o) in orders.items():
    w,pairs=get(i)
    z=solveopt(i,w,pairs)
    if z:
        verify(g[j-1],o,z)
        print(i+1,json.dumps(z,separators=(',',':')),file=out.open('a'))
