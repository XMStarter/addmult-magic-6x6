"""Full expansion in the shifted gaps between the primes."""
from repair import *
from quick import exact
from pathlib import Path
from itertools import product,combinations_with_replacement
from functools import lru_cache

BASE=(20,18,16,14,12,10,8,6,4,2,1)
terms=list(combinations_with_replacement(range(12),4))
labels={v:i for i,v in enumerate(terms)}
full=list(combinations_with_replacement(range(12),5))
row_index={v:i for i,v in enumerate(full)}
ix=np.array([[row_index[tuple(sorted(t+(j,)))]for t in terms]for j in range(12)])

@lru_cache(None)
def expand(t,L,B):
    col=np.zeros(len(terms),dtype=np.int32)
    for indices in product(*[(0,*range(i+1,L+1))for i in t]):
        c=prod(B[i]for i,u in zip(t,indices)if u==0)
        col[labels[tuple(sorted(indices+(0,)*(4-len(indices))))]]+=c
    return col

def mat(data,order,L,B):
    h=np.zeros((14,len(terms)),dtype=np.int32)
    for i,line in enumerate(lines):
        for p in line:
            a=sorted(order.index(int(v,11))for v in data[p])
            for n in range(2,len(a)+1):
                for t in combinations(a,n):
                    h[i]+=expand(t,L,B)
    w=(h[1:]-h[0]).T
    V=np.zeros((len(full),L+1,13),dtype=np.int32)
    V[ix[:L+1],np.arange(L+1)[:,None]]=w
    return V.reshape(len(full),-1)

def solve_shift(data,order,L,B):
    W=mat(data,order,L,B)
    if not W[0].any():return
    W=W[np.any(W,axis=1)]
    for restricted in (False,):
        V=W[:,:13] if restricted else W
        m,n=V.shape
        A=csr_matrix(-V.astype(float))
        print("attempt",L,B,m,n,time.process_time(),flush=True)
        for k in [0,2,1]:
            if k<2:
                b=np.ones(m)if k==0 else np.r_[1,np.zeros(m-1)]
                r=linprog(np.zeros(n),A_ub=A,b_ub=-b,bounds=(None,None),method='highs',options={'threads':1,'time_limit':6})
                if not r.success:continue
                x=r.x
            else:
                c=np.r_[np.zeros(n),-np.ones(m)]
                r=linprog(c,A_ub=hstack([A,eye(m)],format='csr'),b_ub=np.zeros(m),bounds=[(None,None)]*n+[(1,1)]+[(0,1)]*(m-1),method='highs',options={'threads':1,'time_limit':6})
                if not r.success:continue
                x=r.x[:n]
            y=V@x
            print("solved model",k,"maximum",np.max(abs(x)),"tight",sum(y<1.e-6),"cols",sum(abs(x)>1.e-8),"cpu",time.process_time(),flush=True)
            z=exact(V,x,y,n)
            print("exact",bool(z),time.process_time(),flush=True)
            if z is None:continue
            if sum(int(c)*y for c,y in zip(V[0],z))>0:
                rows=[[-sum(z[j:j+13]),*z[j:j+13]]for j in range(0,n,13)]
                return rows+[[0]*14 for _ in range(L+1-len(rows))]

def shifted(data,order):
    z=solve_shift(data,order,11,BASE)
    if z:return ['s',z]
    out=['min']
    for L,B in [(10,BASE),(10,tuple(range(22,0,-2))),(11,tuple(range(24,2,-2)))]:
        z=solve_shift(data,order,L,B)
        if not z:return
        out.append(z)
    return out

if __name__=='__main__':
    from check import test_shift,parse as exact_input
    data=[parse(l) for l in open('input')]
    grids=[exact_input(l,i) for i,l in enumerate(open('input'))]
    orders=Path('orders').read_text().splitlines()
    out=Path('more')
    known={int(l.split()[0])for l in out.read_text().splitlines()}if out.exists()else set()
    with out.open('a')as f:
        for record in open('progress.log'):
            if not record.startswith('open '):continue
            p,i=map(int,record.split()[1:])
            if p in known:continue
            j,k,*o=map(int,orders[p-1].split())
            assert i==j and k==11
            cert=shifted(data[i-1],o)
            if cert:
                test_shift(grids[i-1],o,cert)
                print(p,json.dumps(cert,separators=(',',':')),file=f,flush=True)
            print(p,i,cert[0]if cert else 'open',time.process_time(),flush=True)
