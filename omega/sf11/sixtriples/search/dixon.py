import numpy as np
from pathlib import Path
from math import lcm,gcd,isqrt
from functools import reduce
from ctypes import CDLL,c_int,c_void_p
from scipy.sparse import csr_matrix
lib=CDLL(str(Path(__file__).absolute().with_name('inverse.so')))
inv=lib.inverse
inv.argtypes=[c_int,c_void_p,c_void_p]
inv.restype=c_int
p=32749
def denom(x,m,d):
    a,b,u,v=m,x,0,1
    while b>d:a,b,u,v=b,a%b,v,u-(a//b)*v
    return abs(v)
def ray(W):
    n=len(W)
    if n==0 or n>2000:return
    A=np.ascontiguousarray(W,dtype=np.int32)
    I=np.empty((n,n),dtype=float)
    if not inv(n,A.ctypes.data,I.ctypes.data):return
    B=A.astype(float)
    assert np.abs(B).max()*p*n<2**53 and B.shape==(n,n)
    # Numerical lifting uses only integers exactly represented in binary64.
    y=np.zeros(n);y[0]=1.
    z=[0]*n;m=1
    for step in range(1,301):
        a=np.einsum('ij,j->i',I,y%p)%p
        y=np.rint((y-np.einsum('ij,j->i',B,a))/p)
        z=[x+m*d for x,d in zip(z,a.astype(np.int64).tolist())]
        m*=p
        if step%5:continue
        d=isqrt(m//2)
        D=lcm(*(denom(q%m,m,d) for q in (sum(z),sum(i*t for i,t in enumerate(z)),z[0],z[n//2])))
        while D<=d:
            v=[(t*D+m//2)%m-m//2 for t in z]
            idx=max(range(n),key=lambda j:abs(v[j]))
            if abs(v[idx])<=d:break
            extra=lcm(D,denom(z[idx],m,d))
            if extra==D:
                D=d+1;break
            D=extra
        if D>d:continue
        if (d*int(np.abs(B).max())*n+D)<m:
            g=reduce(gcd,v)
            if g:return [t//g for t in v]
def exact_active(w,S,q):
    stat=q.getBasis()
    r=np.flatnonzero([int(x)==1 for x in stat.col_status])
    c=S[np.flatnonzero([int(x)!=1 for x in stat.row_status])]
    if not len(r) or len(r)!=len(c) or r[0]!=0:return
    z=ray(w[np.ix_(r,c)])
    if not z:return
    ans=[0]*w.shape[1]
    for i,t in zip(c,z):ans[i]=t
    return ans
