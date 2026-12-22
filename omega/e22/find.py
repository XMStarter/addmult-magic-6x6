from cert import *
from math import lcm
from fractions import Fraction
import numpy as np
from scipy.optimize import linprog
from scipy.sparse import csr_matrix
import warnings,time
warnings.filterwarnings('ignore',message='Unrecognized options')
def lp(W,t):
    e=list(combinations_with_replacement(range(9),t))
    if t:
        V={}
        for i,k in enumerate(e):
            for m,w in W.items():
                u=tuple(sorted(m+k))
                if u not in V:V[u]=[0]*(14*len(e))
                V[u][14*i:14*i+14]=w
    else:V=W
    xx=np.asarray(list(V.values()),dtype=np.int32).reshape(len(V),len(e),14)
    v=(xx[:,:,1:]-xx[:,:,:1]).reshape(len(V),-1)
    v=np.unique(v,axis=0)
    T=v.sum(axis=0)
    r=linprog(-T,A_ub=csr_matrix(-v.astype(float)),b_ub=np.zeros(len(v)),bounds=(-1,1),method='highs',options={'threads':1})
    if not r.success or r.fun>=-1.e-6:return
    q=[Fraction(float(x)).limit_denominator(100000) for x in r.x]
    d=lcm(*(x.denominator for x in q))
    z=[int(x*d) for x in q]
    return [[m,[-sum(c)]+c] for j,m in enumerate(e) if any(c:=z[13*j:13*j+13])]
if __name__=='__main__':
    t=time.process_time();h=Counter()
    with open('proof','w') as f:
        for i,(k,g,o) in enumerate(variants(),1):
            W=build(g,o)
            for u in range(2):
                r=lp(W,u)
                if r:
                   try:check(g,o,r)
                   except AssertionError:
                       print('retry',i,k,u,flush=True)
                       r=None
                       continue
                   h[u]+=1;break
            else:
                h[-1]+=1
                print('miss',i,k,flush=True)
            print(json.dumps(r,separators=(',',':')),file=f)
            if i%250==0:print(i,h,time.process_time()-t,flush=True)
        print(i,h,time.process_time()-t,flush=True)
