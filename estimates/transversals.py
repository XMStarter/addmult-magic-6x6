# For every catalog square (rows, columns and main diagonal exact): among the other transversals
# (one cell in each row and column) count those with exact sum, exact product, and both.
import sys, csv, itertools, math
import numpy as np
path=sys.argv[1]
perms=np.array(list(itertools.permutations(range(6))))
fix=(perms==np.arange(6)).sum(1)
invol=np.array([all(p[p[i]]==i for i in range(6)) for p in perms]) & (fix==0)
rows6=np.arange(6)
cls={'15 matchings':invol,'265 disjoint from diagonal':(fix==0),'all 719 others':(fix<6)}
tot={k:[0,0,0,0] for k in cls}
bothlist=[]; bad=0; nsq=0
byS={}
for r in csv.DictReader(open(path)):
    S=int(r['S']); P=int(r['P'])
    A=np.array([[int(r['a%d%d'%(i+1,j+1)]) for j in range(6)] for i in range(6)],dtype=np.int64)
    ok=all(A[i].sum()==S for i in range(6)) and all(A[:,j].sum()==S for j in range(6)) and A.trace()==S
    if not ok: bad+=1; continue
    nsq+=1
    vals=A[rows6,perms]            # 720 x 6
    sums=vals.sum(1); logs=np.log(vals.astype(np.float64)).sum(1)
    s_ok=(sums==S); p_close=np.abs(logs-math.log(P))<1e-9
    p_ok=np.zeros(720,bool)
    for i in np.nonzero(p_close)[0]:
        pr=1
        for v in vals[i]: pr*=int(v)
        p_ok[i]=(pr==P)
    if not p_ok[0]: bad+=1
    for k,m in cls.items():
        t=tot[k]; t[0]+=int(m.sum()); t[1]+=int((s_ok&m).sum()); t[2]+=int((p_ok&m).sum()); t[3]+=int((s_ok&p_ok&m).sum())
    b=np.nonzero(s_ok&p_ok&(fix<6))[0]
    for i in b: bothlist.append((S,P,int(fix[i]),bool(invol[i]),tuple(int(x) for x in perms[i]),r['rank']))
    a=byS.setdefault(S//500,[0,0,0,0,0]); m=(fix==0); a[0]+=1; a[1]+=int(m.sum()); a[2]+=int((s_ok&m).sum()); a[3]+=int((p_ok&m).sum()); a[4]+=int((s_ok&p_ok&m).sum())
print("squares used",nsq,"rejected",bad)
for k,t in tot.items():
    n,s,p,b=t; exp=s*p/n if n else 0
    print("%-28s candidates %9d  sum ok %6d (%.2e)  product ok %6d (%.2e)  both %4d  expected if independent %.2f  ratio %.2f"%(k,n,s,s/n,p,p/n,b,exp,b/exp if exp else 0))
print("by S (derangement transversals):")
for k in sorted(byS):
    a=byS[k]; exp=a[2]*a[3]/a[1]
    print("  S %4d-%4d squares %5d sum ok %5d prod ok %5d both %3d expected-indep %.2f"%(k*500,k*500+499,a[0],a[2],a[3],a[4],exp))
print("transversals with both exact (S,P,fixed points shared with diagonal,is matching,perm,rank):")
for b in bothlist: print("  ",b)
