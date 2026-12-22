"""Generate and validate full-expansion certificates. Run with k cacheFile."""
from solve import *
from quartic import exact
from fullcheck import explicit,terms
from scipy.sparse import hstack,eye

def expanded_matrix(record,o,degree):
    n,lines,_=record
    rawpol=dict()
    for j,line in enumerate(lines):
        for cell in line:
            indices=tuple(sorted(o.index(v) for v in cell))
            for term,v in terms(n,indices):
                if term not in rawpol:rawpol[term]=[0]*14
                rawpol[term][j]+=v
    F={t:[x-g[0] for x in g[1:]] for t,g in rawpol.items()}
    mult=list(combinations_with_replacement(range(n),degree))
    if degree>=1:mult=[t for d in range(degree+1) for t in combinations_with_replacement(range(n),d)]
    keys=sorted(set(tuple(sorted(t+m))for t in F for m in mult))
    idx={t:i for i,t in enumerate(keys)}
    W=np.zeros((len(keys),len(mult),13),dtype=np.int16)
    for i,m in enumerate(mult):
        for t,g in F.items():W[idx[tuple(sorted(t+m))],i]=g
    W=W.reshape(len(keys),-1)
    return W[np.any(W,axis=1)],mult

def face(W,method='highs',timeout=6.0):
    m,n=W.shape
    B=csr_matrix(-W.astype(float))
    options={'threads':1,'time_limit':timeout}
    r=linprog(np.zeros(n),A_ub=B,b_ub=-np.ones(m),bounds=(None,None),method=method,options=options)
    if r.success:
        z=exact(W,r.x,[])
        if z:return z
    A=hstack([B,eye(m)],format='csr')
    r=linprog(np.r_[np.zeros(n),-np.ones(m)],A_ub=A,b_ub=np.zeros(m),bounds=[(None,None)]*n+[(0,1)]*m,method=method,options=options)
    if not r.success or r.fun>-.5:return
    zero=np.flatnonzero(W@r.x[:n]<0.5)
    if len(zero)>180 and n>200:return
    if len(zero)>180:
        zero=np.unique(W[zero],axis=0)
        import sympy as sp
        from math import lcm
        cols=np.flatnonzero(np.any(zero,axis=0))
        K,piv=sp.Matrix(zero[:,cols].tolist()).rref()
        z=list(map(int,np.rint(r.x[:n]*1000000)))
        for j in piv:z[cols[j]]=0
        delta=-K*sp.Matrix([z[i] for i in cols])
        for row,j in enumerate(piv):z[cols[j]]=delta[row]
        d=lcm(*(int(sp.denom(t)) for t in z))
        z=[int(t*d) for t in z]
        v=W@np.array(z,dtype=object)
        if min(v)>=0 and max(v)>0:return [[-sum(z[i:i+13])]+z[i:i+13] for i in range(0,len(z),13)]
        return
    return exact(W,r.x[:n],zero)
def direct(record,o,maxdegree=1):
    for degree in range(maxdegree+1):
        W,mults=expanded_matrix(record,o,degree)
        c=lp(W)
        if not c:c=face(W)
        if not c:continue
        L=[[list(m),v] for m,v in zip(mults,c)if any(v)]
        explicit(record,o,L)
        return ['full',L]

def run(k,cache,maxdegree):
    data=[parse(l) for l in open('g%d'%k)]
    P=open('p%d'%k).readlines()
    D={int(l.split()[0]):l.split()[1] for l in open(cache)}
    with open(cache,'a') as f:
        for i,s in D.items():
            if s!='null':continue
            j,*o=map(int,P[i-1].split())
            g=data[j-1]; w=direct(g,o,maxdegree)
            if w: print(i,json.dumps(w,separators=(',',':')),file=f,flush=True)
            print(i,'fixed' if w else 'open',time.process_time(),flush=True)
if __name__=='__main__':run(int(sys.argv[1]),sys.argv[2],int(sys.argv[3])if len(sys.argv)>3 else 1)
