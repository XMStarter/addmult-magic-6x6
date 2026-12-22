"""Linear program without additional inequalities on the higher terms."""
from fractions import Fraction
from math import lcm
import numpy as np
from scipy.optimize import linprog
from scipy.sparse import csr_matrix
from reconstruct import exact
import lower_lp
def unbounded(W,deg):
    A=W[:,:13]
    if deg==3:
        idx=lower_lp.mapper(len(W)-66)
        C=np.zeros((1+idx.max(),11,13),dtype=np.int16)
        C[idx,np.arange(11)[:,None]]=A
        A=C.reshape(len(C),-1)
    A=A[np.any(A,axis=1)]
    n=A.shape[1]
    r=linprog(-A.sum(axis=0).astype(float),A_ub=csr_matrix(-A.astype(float)), b_ub=np.zeros(len(A)),bounds=(-1,1),method='highs',options={'threads':1})
    if not r.success or r.fun>=-1e-6:return
    q=[Fraction(float(x)).limit_denominator(100000)for x in r.x]
    d=lcm(*(x.denominator for x in q))
    if d.bit_length()<=40:
        z=[int(x*d) for x in q]
        if min(A@z)<0:z=None
    else:z=None
    if not z:
        z=exact(A,r.x,np.einsum("ij,j->i",A,r.x))
        if not z:return
    h=W.shape[1]-13
    return [[-sum(z[i:i+13]),*z[i:i+13]]+[0]*h for i in range(0,n,13)]
