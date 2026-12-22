"""Completion of exact certificates where rounding broke zero coefficients."""
from find import *
from scipy.sparse import hstack,eye

def basis(rows):
    echelon = {}
    for w in rows:
        a={int(i):Fraction(int(w[i])) for i in np.flatnonzero(w)}
        while a:
            p=next((k for k in a if k in echelon),None)
            if p is None:break
            c=a.pop(p)
            for i,v in echelon[p].items():
                a[i]=a.get(i,0)+c*v
                if not a[i]:del a[i]
        if a:
            p=min(a,key=lambda i:abs(a[i]))
            c=a.pop(p)
            echelon[p]={i:-v/c for i,v in a.items()}
    return echelon

def convert(W,x,zero):
    E=basis(W[zero])
    for scale in [1,10,100,10000,1000000,1000000000]:
        z=list(map(int,np.rint(x*scale)))
        for p,row in reversed(E.items()):
            z[p]=sum(c*z[i] for i,c in row.items())
        d=lcm(*(c.denominator for c in z))
        z=np.array([int(c*d) for c in z],dtype=object)
        y=W@z
        if min(y)>=0 and max(y)>0:return z

def recover(W,b,degree):
    W=W[np.any(W,axis=1)]
    f,m=W.shape
    constraints=np.eye(m,dtype=np.int64)[np.arange(m)%b>=13]
    E=np.vstack([W,constraints])
    h=len(E)
    A=hstack([csr_matrix(-E.astype(float)),eye(h)],format='csr')
    for method in ['highs','highs-ipm']:
        r=linprog(np.r_[np.zeros(m),-np.ones(h)],A_ub=A,b_ub=np.zeros(h),bounds=[(None,None)]*m+[(0,1)]*h,method=method,options={'threads':1})
        if not r.success or r.fun>-.5:continue
        x=r.x[:m]
        zero=np.flatnonzero(E@x<.5)
        z=convert(E,x,zero)
        if z is None:continue
        if max(W@z)>0:
            return [[-sum(z[j:j+13]),*z[j:j+b]] for j in range(0,m,b)]

def repair(data,order):
    forms=problem(data,order)
    W,h,ix=matrix(forms,data)
    b=W.shape[1]
    cert=recover(W,b,1)
    if cert:return cert
    Z=np.zeros((h,n,b),dtype=np.int64)
    Z[ix,np.arange(n)[:,None]]=W
    return recover(Z.reshape(h,-1),b,n)

if __name__=='__main__':
    grids=[parse(l) for l in open('input')]
    orders=open('orders').readlines()
    proof=open('proof').readlines()
    counts=Counter()
    for p,s in enumerate(proof):
        if s.strip()!='null':continue
        i,k,*order=map(int,orders[p].split())
        cert=repair(grids[i-1],order)
        if cert:
            verify(grids[i-1],order,cert)
            proof[p]=json.dumps(cert,separators=(',',':'))+'\n'
        counts[len(cert or [])]+=1
        print(p+1,i,'fixed' if cert else 'open',time.process_time(),flush=True)
    print(len(grids),len(orders),counts,time.process_time())
    with open('proof.new','w') as stream:stream.writelines(proof)
