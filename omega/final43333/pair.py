from tail import *
from math import comb as binom
def splitmat(i,L,b,changes):
    n,k,*o=orders[i]
    ranks=[tuple(sorted(o.index(w) for w in c))for c in g[n-1]]
    count=len(power(4))
    curr=np.zeros((36,count),dtype=np.int32)
    for p,r in enumerate(ranks):
        t=expand(r,L,b)
        curr[p,:len(t)]=t
    grid=curr[lines].sum(axis=1,dtype=np.int32)
    forms=(grid[R]-grid[0]).T
    ix=power(4)
    for a,c in changes:
        x=a+1;y=c+1
        new=forms.copy()
        for term,r in ix.items():
            n=term.count(x)
            for k in range(1,n+1):
                u=list(term)
                for _ in range(k):
                    u.remove(x);u.append(y)
                new[ix[tuple(sorted(u))]]+=binom(n,k)*forms[r]
        forms=new
    width=len(power(5))
    w=np.zeros((width,L+1,12),dtype=np.int32)
    for j in range(L+1):w[shift(5)[j],j]=forms
    m=w.reshape(len(w),-1)
    return m[np.any(m,axis=1)]
def find(i,L,b,changes,modes=(1,0,2)):
    w=splitmat(i,L,b,changes)
    A=csr_matrix(-w.astype(float))
    m,n=A.shape
    for mode in modes:
        opts=dict(method='highs',options={'threads':1,'time_limit':1,'presolve':True})
        if mode<2:
            rhs=-np.ones(m)if mode==0 else np.r_[-1,np.zeros(m-1)]
            r=linprog(np.zeros(n),A_ub=A,b_ub=rhs,bounds=(None,None),**opts)
        else:
            c=np.r_[np.zeros(n),-np.ones(m)]
            r=linprog(c,A_ub=hstack([A,eye(m)],format='csr'),b_ub=np.zeros(m),bounds=[(None,None)]*n+[(1,1)]+[(0,1)]*(m-1),**opts)
        if r.success:
            z=exact(w,r.x[:n])
            if z:
                return [[j,*z[12*j:12*j+12]] for j in range(L+1) if any(z[12*j:12*j+12])]
def split(i,L=10,b=B,changes=()):
    for a in range(L):
        for c in range(a+1,L):
            z=find(i,L,b,changes+((a,c),),modes=(1,))
            if not z:continue
            u=find(i,L,b,changes+((c,a),))
            if u:return ['cut',a,c,z,u]
if __name__=='__main__':
    out=Path(sys.argv[1])
    known={int(l.split()[0])for l in out.open()}
    for i,(j,k,*o) in enumerate(orders):
        if time.process_time()>110:break
        if i+1 in known:continue
        z=split(i)
        if z:
            verify(g[j-1],o,z)
            with out.open('a')as f:
                print(i+1,json.dumps(z,separators=(',',':')),file=f)
        else:
            print('open',i+1,j,flush=True)
