"""The same comparison as compare.py, split by properties of the pair."""
import math
from pathlib import Path
HERE=Path(__file__).parent/'data'
from collections import defaultdict
obs={}
for l in open(HERE/'pairs13.txt'):
    S,P,c,L,V=l.split(); obs[(int(S),int(P))]=int(c)
def fac(P):
    f={}; p=2
    while p*p<=P:
        while P%p==0: f[p]=f.get(p,0)+1; P//=p
        p+=1
    if P>1: f[P]=f.get(P,0)+1
    return f
rows=[]
for l in open(HERE/'pairs13_model.txt'):
    S,P,L,V,Veff,e0,e1,e2=l.split(); rows.append((int(S),int(P),int(L),int(V),float(Veff),float(e0),float(e1),float(e2)))
def grp(keyf,name):
    g=defaultdict(lambda:[0,0.0,0])
    for r in rows:
        k=keyf(r); g[k][0]+=obs[(r[0],r[1])]; g[k][1]+=math.exp(r[6]); g[k][2]+=1
    print(name)
    for k in sorted(g): print("   %-12s pairs=%4d obs=%3d model=%8.1f ratio=%.3f"%(k,g[k][2],g[k][0],g[k][1],g[k][0]/g[k][1]))
grp(lambda r: len(fac(r[1])),"by omega")
grp(lambda r: sum(1 for e in fac(r[1]).values() if e==1),"by number of primes with exponent 1")
grp(lambda r: sum(1 for e in fac(r[1]).values() if e<=2),"by number of primes with exponent <=2")
grp(lambda r: int(r[4]//20*20),"by Veff bucket")
grp(lambda r: int(r[2]//2000*2000),"by L bucket")
grp(lambda r: round(r[6]),"by model lnE13 (rounded)")
