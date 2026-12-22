"""Find an exact integer certificate of weighted degree four when splitting fails."""
from solve import *
from check import verify
from scipy.sparse import hstack,eye

def exact(W,x,zero):
    z=list(map(int,np.rint(x*1000000)))
    if len(zero):
        import sympy as sp
        U=W[zero]
        cols=np.flatnonzero(np.any(U,axis=0))
        K,piv=sp.Matrix(U[:,cols].tolist()).rref()
        for j in piv:z[cols[j]]=0
        delta=-K*sp.Matrix([z[i] for i in cols])
        for row,j in enumerate(piv):z[cols[j]]=delta[row]
        d=lcm(*(int(sp.denom(t)) for t in z))
        z=[int(t*d) for t in z]
    v=W@np.array(z,dtype=object)
    if min(v)>=0 and max(v)>0:
        return [[-sum(z[i:i+13])]+z[i:i+13] for i in range(0,len(z),13)]

def interior(W):
    W=W[np.any(W,axis=1)]
    B=csr_matrix(-W.astype(float))
    m,n=W.shape
    r=linprog(np.zeros(n),A_ub=B,b_ub=-np.ones(m),bounds=(None,None),method='highs',options={'threads':1, 'time_limit':6})
    if r.success:
        z=exact(W,r.x,[])
        if z:return z
    A=hstack([B,eye(m)],format='csr')
    r=linprog(np.r_[np.zeros(n),-np.ones(m)],A_ub=A,b_ub=np.zeros(m),bounds=[(None,None)]*n+[(0,1)]*m,method='highs',options={'threads':1, 'time_limit':6})
    if not r.success or r.fun>-.5:return
    x=r.x[:n]
    zero=np.flatnonzero(W@x<0.5)
    print('forced zero rows',len(zero),'max',np.max(abs(x)),flush=True)
    if len(zero)<180:return exact(W,x,zero)

def run(k,cache):
    data=[parse(l) for l in open('g%d'%k)]
    P=open('p%d'%k).readlines()
    D={int(l.split()[0]):l.split()[1] for l in open(cache)}
    with open(cache,'a') as f:
        for i,s in D.items():
            if s!='null':continue
            j,*o=map(int,P[i-1].split())
            g=data[j-1]; A=build(raw(g),o)
            w=interior(matrix(A,k,4))
            if w:
                verify(g,o,w)
                print(i,json.dumps(w,separators=(',',':')),file=f,flush=True)
            print(i,'fixed' if w else 'open',time.process_time(),flush=True)
if __name__=='__main__':run(int(sys.argv[1]),sys.argv[2])
