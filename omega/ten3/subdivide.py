from repair import *
from pathlib import Path
import itertools
def splice(W,labels,i,j):
    # d_i = e_i + d_j; e_i>=0. All other d are positive.
    ids={t:k for k,t in enumerate(labels)}
    out=W.copy()
    for r,t in enumerate(labels):
        for s in itertools.product(*([(i,j)if l==i else (l,) for l in t])):
            if s!=t:out[ids[tuple(sorted(s))]]+=W[r]
    return out
def strict(W,b,labels,i,h,ix):
    # The certificate has to be positive even on the splitting hyperplane.
    def attempt(A,B,m):
        for f in [find,recover]:
            cert=f(A,b,m)
            if cert and (B@np.asarray([q for c in cert for q in c[1:]],dtype=object)).max()>0:
                return cert
    cr=attempt(W,W[[a for a,t in enumerate(labels) if i not in t]],1)
    if cr:return cr
    Z=np.zeros((h,n,b),dtype=np.int64)
    Z[ix,np.arange(n)[:,None]]=W
    V=Z.reshape(h,-1)
    ind=np.unique([ix[r,j]for r in range(n)for j,t in enumerate(labels)if i!=r and i not in t])
    return attempt(V,V[ind],n)
def search(data,o):
    W,h,ix=matrix(problem(data,o),data)
    labels=mapper(3)[0]
    for i,j in itertools.combinations(range(10),2):
        a=strict(splice(W,labels,i,j),W.shape[1],labels,i,h,ix)
        if not a:continue
        b=strict(splice(W,labels,j,i),W.shape[1],labels,j,h,ix)
        if b:return [i,j,a,b]
if __name__=='__main__':
    grids=[parse(l)for l in open('input')]
    labels=Path('orders').read_text().splitlines()
    extra=Path('split')
    known={int(l.split()[0])for l in extra.read_text().splitlines()}if extra.exists()else set()
    with extra.open('a') as f:
        for x in open('progress.log'):
            if not x.startswith('open '):continue
            p,i=map(int,x.split()[1:])
            if p in known:continue
            j,k,*o=map(int,labels[p-1].split())
            assert i==j and k==10 and sorted(o)==list(range(10))
            out=search(grids[i-1],o)
            if out:
                print(p,json.dumps(out,separators=(',',':')),file=f,flush=True)
                print('split',p,out[:2],time.process_time(),flush=True)
            else:print('open',p,time.process_time(),flush=True)
