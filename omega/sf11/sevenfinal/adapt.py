from finish import *
from scipy.sparse import vstack
@lru_cache(80)
def shift2(pair):
    return np.array([power(5)[tuple(sorted(t+pair))]for t in power(3)],dtype=np.int32)

from scipy.sparse import coo_matrix
@lru_cache(1)
def falling():
    ix=power(5)
    row=[]; col=[]; data=[]
    for mon,k in ix.items():
        terms={():1}
        for j in mon:
            if not j:continue
            add={}
            for part,n in terms.items():
                m=part.count(j)
                if m:add[part]=add.get(part,0)+n*m*(2 if j<=9 else 1)
                new=part+(j,)
                add[new]=add.get(new,0)+n
            terms=add
        for part,n in terms.items():
            row.append(ix[(0,)*(5-len(part))+part]);col.append(k);data.append(n)
    return coo_matrix((np.array(data,dtype=np.int32),(row,col)),shape=(len(ix),len(ix))).tocsr()
def get(i,L=11,b=B,fall=False):
    j,*o=orders[i]
    terms=len(power(3))
    curr=np.zeros((36,terms),dtype=np.int32)
    for pos,c in enumerate(g[j-1]):
        t=expand(tuple(sorted(o.index(w)for w in c)),L,b)
        curr[pos,:len(t)]=t
    grid=curr[lines].sum(axis=1,dtype=np.int32)
    forms=(grid[R]-grid[0]).T
    pairs=[p for p in power(2) if p[-1]<=L]
    raw=np.zeros((len(power(5)),len(pairs),12),dtype=np.int32)
    for a,pair in enumerate(pairs):raw[shift2(pair),a]=forms
    w=raw.reshape(len(raw),-1)
    if fall:w=falling()@w
    mask=np.any(w,axis=1)
    w=w[mask]
    global norm,rowpower
    a=9
    norm=np.array([a**(2-sum(q!=0 for q in t)) for t in pairs for _ in range(12)])
    rowpower=np.array([a**sum(q!=0 for q in t) for t in power(5)])[mask]
    return w,pairs
from scipy.optimize._highspy._core import _Highs
import resource,dixon
def solveopt(i,w,pairs,n=144,fall=False):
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
        # solution can be reconstructed from the LP vector below
        prod=A[:,S]@x
        print(i+1,len(S),sum(abs(x)>1e-8),min(prod),prod[0],max(abs(x)),time.process_time(),flush=True)
        if prod[0]>.9 and min(prod)>-1e-4:
            # Remove the perturbation used for pricing before lifting.
            q.changeColsCost(m,ids,np.zeros(m))
            q.changeColCost(0,-1.e4)
            q.run()
            if int(q.getModelStatus())!=7 or q.getObjectiveValue()<-.5:return
            allz=dixon.exact_active(w,S,q)
            print('rational',bool(allz),time.process_time(),flush=True)
            if allz:
                return ['fall' if fall else 'quad',*[[a,b,*allz[12*j:12*j+12]]for j,(a,b) in enumerate(pairs) if any(allz[12*j:12*j+12])]]
        return


def test(i,L=11,b=B,fall=False):
    print("test",i+1,L,b,fall,time.process_time(),flush=True)
    w,pairs=get(i,L,b,fall)
    cert=solveopt(i,w,pairs,12*(L+1),fall)
    if cert:
        j,*o=orders[i]
        try:verify(g[j-1],o,cert,L,b)
        except AssertionError:
            print("invalid",i+1,L,flush=True)
            return
        return cert
def branch(i,L,b,depth=0):
    # Choose the next search heuristic, never an exclusion. For order 5750
    # skip the two unsplit models, which failed in the exploratory run.
    if depth==0 and i+1!=5750:
        z=test(i,L,b)
        if z:return z
    if depth or i+1!=5750:
        z=test(i,L,b,True)
        if z:return z
    if depth==3:return
    lo=branch(i,L-1,b,depth+1)
    if not lo:return
    p=b[L-1]+1
    while any(p%v==0 for v in range(2,p)):p+=1
    hi=branch(i,L,tuple(range(p+2*L-2,p-1,-2))+b[L:],depth+1)
    if hi:return ['min',lo,hi]
if __name__=="__main__":
    for i,(j,*o) in orders.items():
        if len(sys.argv)>2 and i+1 not in map(int,sys.argv[2:]):continue
        z=branch(i,11,B)
        if z:
            verify(g[j-1],o,z)
            print(i+1,json.dumps(z,separators=(',',':')),file=out.open('a'))
        print("final",i+1,bool(z),time.process_time(),flush=True)
