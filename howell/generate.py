from designs import *
from itertools import combinations_with_replacement
from math import gcd,lcm
from fractions import Fraction
import numpy as np
from collections import Counter

def build(k,o):
 assert sorted(o)==list(range(12))
 M=mats(k)
 sets=[set(m[i] for m in M[:6]) for i in o]
 gaps=[bool(sets[i]&sets[i+1]) for i in range(11)]
 mandatory=np.outer(gaps,gaps)
 B=[]
 for m in M:
  a=np.zeros((12,12),dtype=int)
  for t,i in enumerate(o):
   a[t,o.index(m[i])]=1
  B.append(a.cumsum(0).cumsum(1)[:-1,:-1])
 A=np.array(B)
 assert np.all(A.transpose(0,2,1)==A)
 A=A[(slice(None),)+np.triu_indices(11)]
 return A,mandatory[np.triu_indices(11)]
def lp(A,h):
 from scipy.optimize import linprog
 m=(A[1:]-A[0]).T
 t=m[h].sum(axis=0)
 # maximize number of strictly positive comparisons
 cost=-t
 q=linprog(cost,A_ub=-m,b_ub=np.zeros(len(m)),bounds=(-1,1),method='highs',options={'threads':1})
 if not q.success or q.fun>=-1.e-6:return
 y=[Fraction(float(x)).limit_denominator(100000) for x in q.x]
 d=lcm(*(x.denominator for x in y))
 z=[int(x*d) for x in y]
 return [-sum(z)]+z
def verify(A,h,c):
 v=np.array(c,dtype=object)@A
 return sum(c)==0 and min(v)>=0 and max(v[h])>0
def pairsw(A,h):
 ix=np.array(list(combinations_with_replacement(range(14),2)))
 r=A[ix].sum(axis=1)
 proj=r[:,h].sum(axis=1)
 # Vectorized comparisons after eliminating tied or smaller sums
 for i in np.argsort(proj):
  viable=np.flatnonzero(proj>proj[i])
  good=viable[np.all(r[viable]>=r[i],axis=1)]
  if len(good):
   c=[0]*14
   for j in ix[i]:c[j]-=1
   for j in ix[good[0]]:c[j]+=1
   return c
def proof(line):
 k,*o=map(int,line.split())
 A,h=build(k,o)
 c=pairsw(A,h)
 if c is None:
  c=lp(A,h)
 if c is None or not verify(A,h,c):return None
 return c
import json,warnings
from scipy.optimize import linprog
from scipy.sparse import csr_matrix
warnings.filterwarnings('ignore',message='Unrecognized options')
a,b=np.triu_indices(11)
def solve(A,h,degree):
 D=A[1:]-A[0]
 D[:,a!=b]*=2
 M=list(combinations_with_replacement(range(11),degree))
 J={m:i for i,m in enumerate(M)}
 V=list(combinations_with_replacement(range(11),degree-2))
 W=np.zeros((len(M),len(V),len(D)),dtype=np.int16)
 for i,t in enumerate(V):
  for j,pair in enumerate(zip(a,b)):
   W[J[tuple(sorted(t+pair))],i]=D[:,j]
 W=W.reshape(len(M),-1)
 mask=np.any(W,axis=1)
 H=h[a==b][M].all(axis=1)
 t=W[H].sum(axis=0)
 W=W[mask]
 Mt=csr_matrix(-W.astype(float))
 r=linprog(-t,A_ub=Mt,b_ub=np.zeros(len(W)),bounds=(-1,1),method='highs',options={'threads':1})
 if not r.success or r.fun>=-1.e-6:return
 y=[Fraction(float(x)).limit_denominator(1000000) for x in r.x]
 d=lcm(*(x.denominator for x in y))
 z=[int(x*d) for x in y]
 if min(W@z)>=0 and t@z>0:return [[-sum(z[i:i+13])]+z[i:i+13] for i in range(0,len(z),13)]
if __name__=='__main__':
 stats=Counter()
 with open('proof.txt','w') as f:
  for n,l in enumerate(open('perm.txt')):
   k,*o=map(int,l.split())
   c=proof(l)
   if c: c=[c]
   else:
    A,h=build(k,o);c=solve(A,h,3)
   if not c:print('FAILED',n,k,o,flush=True)
   stats[k,len(c or [])]+=1
   print(json.dumps(c,separators=(',',':')),file=f,flush=True)
 print(stats)
