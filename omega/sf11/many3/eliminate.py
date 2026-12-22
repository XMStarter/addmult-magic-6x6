"""Search for weights after eliminating two primes for the last order."""
from pathlib import Path
import json
class P(dict):
    def __init__(self,x=0):
        super().__init__(x if type(x)!=int else {():x}if x else {})
    def __add__(self,y):
        z=P(self)
        for t,r in P(y).items():
            z[t]=z.get(t,0)+r
        return z
    __radd__=__add__
    def __neg__(self):return self*(-1)
    def __sub__(self,y):return self+-y
    def __rsub__(self,y):return (-self)+y
    def __mul__(self,y):
        z=P()
        for t,r in self.items():
            for v,s in P(y).items():
                e=tuple(sorted(t+v))
                z[e]=z.get(e,0)+r*s
        return z
    __rmul__=__mul__
X=[P({(i,):1})for i in range(11)]
def equations(cells,order):
    q=[P(b)+sum(X[r:])for r,b in enumerate((21,19,17,15,13,11,9,7,5,3,2))]
    a,b,c,d,e,f,g,h,i,j,k=q
    na=e*(k-1)+(c-1)*(d-e)-(j-1)*(f-g)
    da=k-1
    db=i-j
    nb=c*db+(c-d)*(j-1)+(d-e)*(j-k)-(e-f)*(h-j)
    q=[na,nb,c,d,e,f,g,h,i,j,k]
    polys=[]
    for word in cells:
        ranks=[order.index(int(x,11))for x in word.replace('_','')]
        val=P(1)
        if 0 not in ranks:val*=da
        if 1 not in ranks:val*=db
        for r in ranks:val*=q[r]
        polys.append(val)
    lines=[sum(polys[6*r:6*r+6])for r in range(6)]+[sum(polys[t::6])for t in range(6)]+[sum(polys[::7]),sum(polys[5:31:5])]
    forms=[lines[h]-lines[0]for h in [1,2,3,4,5,6,7,8,9,10,12,13]]
    assert not any((lines[1]-lines[13]).values())
    assert not any((lines[8]-lines[0]).values())
    return forms

def solve(cells,order):
    import os,sys,time
    for x in ['OPENBLAS_NUM_THREADS','MKL_NUM_THREADS','OMP_NUM_THREADS']:os.environ[x]='1'
    import numpy as np
    from scipy.sparse import coo_matrix
    from scipy.optimize._highspy._core import _Highs
    import dixon
    forms=equations(cells,order)
    deg=1
    A,B,C=[],[],[]
    idx={():0}
    mul=[()]+[(i,)for i in range(2,11)]
    print('degree',deg,'cols',len(mul)*12,time.process_time(),flush=True)
    for a,p in enumerate(mul):
        for r,F in enumerate(forms):
            for t,v in F.items():
                if v:
                    z=tuple(sorted(t+p))
                    A.append(idx.setdefault(z,len(idx)));B.append(12*a+r);C.append(v)
    w=coo_matrix((np.array(C,dtype=np.int32),(A,B)),shape=(len(idx),len(mul)*12)).tocsr()
    print('shape',w.shape,'nonzeros',w.nnz,flush=True)
    del A,B,C
    for scale in [4,1,9]:
        m,n=w.shape
        W=w.astype(float)
        W.data*=np.repeat([scale**len(t) for t in idx],np.diff(W.indptr))
        W.data*=np.array([scale**(deg-len(p))for p in mul for k in range(12)])[W.indices]
        W.data/=np.max(np.abs(W.data))*.005
        M=W.T.tocsr()
        Z=_Highs()
        for h,v in [('output_flag',False),('threads',1),('solver','simplex'),('presolve','off'),('time_limit',5.)]:Z.setOptionValue(h,v)
        Z.addVars(m,np.zeros(m),np.r_[1.,np.full(m-1,Z.getInfinity())]);Z.changeColCost(0,-1.)
        Z.addRows(n,np.zeros(n),np.zeros(n),M.nnz,M.indptr,M.indices,M.data)
        Z.run();status=Z.getModelStatus();print(scale,status,Z.getObjectiveValue(),time.process_time(),flush=True)
        if int(status)!=7 or Z.getObjectiveValue()<-.5:continue
        stat=Z.getBasis()
        rr=np.flatnonzero([int(x)==1 for x in stat.col_status])
        cc=np.flatnonzero([int(x)!=1 for x in stat.row_status])
        if not len(rr) or not len(cc) or rr[0]!=0:continue
        z=dixon.ray(w[rr,:][:,cc].toarray())
        if not z:continue
        columns=[0]*n
        for t,h in zip(cc,z):columns[t]=h
        g=P()
        for a,x in enumerate(columns):
            if x:g+=P({mul[a//12]:x})*forms[a%12]
        print('rational',bool(g.get((),0)>0 and min(g.values())>=0),flush=True)
        if g.get((),0)>0 and min(g.values())>=0:
            return ['elim',columns]

def append(path):
    from check import parse,verify
    want=[7,1,4,3,8,5,2,9,0,10,6]
    known={int(raw.split(b' ',1)[0]) for raw in open(path,'rb')}
    for n,l in enumerate(open('left'),1):
        if n in known:continue
        row,*order=map(int,l.split())
        if row!=4611 or order!=want:continue
        text=Path('grids').read_text().splitlines()[row-1]
        z=solve(text.split()[1:],order)
        if z:
            verify(parse(text),order,z)
            print(n,json.dumps(z,separators=(',',':')),file=open(path,'a'))
        return
if __name__=='__main__':
    import sys
    append(sys.argv[1])
