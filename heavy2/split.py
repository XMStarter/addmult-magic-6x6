from solve import *
def moved(A,n,i,j):
    a,b=np.triu_indices(n)
    V=np.zeros((14,n,n),dtype=np.int64)
    V[:,a,b]=A[:,:-2]
    V[:,j,:]+=V[:,i,:]
    V[:,:,j]+=V[:,:,i]
    B=A.copy()
    B[:,:-2]=V[:,a,b]
    B[:,np.flatnonzero(a!=b)]+=V[:,b[a!=b],a[a!=b]]
    return B

def half(A,n,i,j,deg):
    B=moved(A,n,i,j)
    W=matrix(B,n,deg)
    c=lp(W)
    if c:
        z=np.array([v[1:] for v in c]).ravel()
        u=W@z
        assert min(u)>=0
        if any(u[k]>0 and i not in key for k,key in enumerate(mapper(n,deg)[0])):
            return c

def split(A,n):
    D=[]
    for i,j in combinations(range(n),2):
        x=half(A,n,i,j,2)
        y=half(A,n,j,i,2)
        if x and y:return [i,j,x,y]
        D.append((i,j,x,y))
    D.sort(key=lambda t:bool(t[2] or t[3]), reverse=True)
    for i,j,x,y in D:
        x=x or half(A,n,i,j,3)
        if not x:continue
        y=y or half(A,n,j,i,3)
        if y:return [i,j,x,y]

if __name__=='__main__':
    k=int(sys.argv[1])
    pre=[raw(parse(l)) for l in open('g%d'%k)]
    with open('proof%d'%k,'w') as f:
        for i,(l,c) in enumerate(zip(open('p%d'%k),open('lp%d'%k)),1):
            if c.startswith('null'):
                j,*o=map(int,l.split())
                w=split(build(pre[j-1],o),k)
                c=json.dumps(w,separators=(',',':'))+'\n'
                print(i,'split',w[:2] if w else 'failed',time.process_time(),flush=True)
            f.write(c)
