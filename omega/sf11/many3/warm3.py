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
from scipy.optimize._highspy._core import _Highs
import resource
def solveopt(i,w,pairs,n=144):
    A=csr_matrix(w,dtype=np.float64)
    A.data*=norm[A.indices]
    A.data*=np.repeat(rowpower,np.diff(A.indptr))
    A.data/=65536.
    m,h=A.shape
    C=A.T.tocsr()
    q=_Highs()
    for k,v in (('output_flag',False),('threads',1),('presolve','off'),('solver','simplex'),('simplex_strategy',1),('time_limit',90.),('primal_feasibility_tolerance',1.e-8),('dual_feasibility_tolerance',1.e-8)):
        q.setOptionValue(k,v)
    ub=np.full(m,q.getInfinity());ub[0]=1.
    q.addVars(m,np.zeros(m),ub)
    ids=np.arange(m,dtype=np.int32)
    q.changeColsCost(m,ids,np.ones(m))
    q.changeColCost(0,-1.e10)
    S=np.arange(n)
    start=0
    for repeat in range(24):
        D=C[S[start:]]
        z=np.zeros(D.shape[0])
        q.addRows(len(z),z,z,D.nnz,D.indptr,D.indices,D.data)
        start=len(S)
        q.run()
        stat=q.getModelStatus()
        info=q.getInfo()
        sol=q.getSolution()
        print('warm',i+1,len(S),stat,q.getObjectiveValue(),info.simplex_iteration_count,time.process_time(),resource.getrusage(resource.RUSAGE_SELF).ru_maxrss,flush=True)
        if int(stat)!=7:return
        if q.getObjectiveValue()<-.5:
            cost=np.abs(C@np.array(sol.col_value));cost[S]=0
            selected=[j for j in np.argsort(-cost)[:80]if cost[j]>1.e-7]
            if not selected:return
            S=np.r_[S,selected];continue
        x=-np.array(sol.row_dual)/1.e10
        prod=A[:,S]@x
        print(i+1,len(S),sum(abs(x)>1e-8),min(prod),prod[0],max(abs(x)),time.process_time(),flush=True)
        if prod[0]>.9 and min(prod)>-1e-4:
            z=exact(w[:,S]*norm[S],x)
            print('rational',bool(z),time.process_time(),flush=True)
            if z:
                allz=[0]*h
                for a,t in zip(S,z):allz[a]=int(t)*int(norm[a])
                return ['quad',*[[a,b,*allz[12*j:12*j+12]]for j,(a,b) in enumerate(pairs) if any(allz[12*j:12*j+12])]]
        return

for idx,(i,(j,*o)) in enumerate(orders.items()):
    if len(sys.argv)>2 and idx>=int(sys.argv[2]):break
    w,pairs=get(i)
    z=solveopt(i,w,pairs)
    if z:
        verify(g[j-1],o,z)
        print(i+1,json.dumps(z,separators=(',',':')),file=out.open('a'))
