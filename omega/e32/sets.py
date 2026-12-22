from itertools import combinations as choose, permutations,product
from collections import Counter
import sys
a='pqabcdef'
def high():
 yield ('ppp','pppq','ppq')
 yield ('ppp','ppq','ppa','pqq')
 yield ('ppp','ppq','ppa','pqa')
 yield ('ppp','ppq','ppa','pqb')
 yield ('ppp','ppa','ppb','pqq')
def pack(S):
 return tuple(sorted(''.join(sorted(x)) for x in S))
def sets():
 for h in high():
  basic=['']+list(a)+['pp','qq','pq']+['p'+j for j in a[2:]]+list(h)
  if h!=('ppp','ppq','ppa','pqq'):basic+=['q'+j for j in a[2:]]
  moves=[]
  for t in permutations(a[2:]):
   p=str.maketrans(a[2:],''.join(t))
   if pack(x.translate(p) for x in h)==pack(h):moves.append(p)
  cand=[''.join(f) for f in choose(a[2:],2)]
  for excl in (['a','b'] if h==('ppp','ppq','ppa','pqq') else [None]):
   core=basic+(['q'+j for j in a[2:] if j!=excl] if excl else [])
   keep=[p for p in moves if not excl or excl.translate(p)==excl]
   seen=set()
   for F in choose(cand,36-len(core)):
    if F in seen:continue
    for p in keep:seen.add(pack(x.translate(p) for x in F))
    S=tuple(core)+F
    if Counter(''.join(S))==Counter('pppqqabcdef'*6):
     yield S
def lines(S):
 W=lambda c:sum(32**a.index(i) for i in c)
 target=W('pppqqabcdef')
 V=[W(c)for c in S]
 tris={}
 for f in choose(range(36),3):
  z=sum(V[i] for i in f)
  tris.setdefault(z,[]).append(f)
 for z,fs in tris.items():
  if target-z not in tris:continue
  gs=tris[target-z]
  for f in fs:
   for g in gs:
    if f[2]<g[0]:yield f+g
if __name__=='__main__':
 for i,S in enumerate(sets()):
  L=list(lines(S));C=Counter(k for l in L for k in l)
  print(i,len(L),min(C.values()),' '.join(S))
