# stratified by number of cells shared with the main diagonal
import sys, csv, itertools, math
import numpy as np
perms=np.array(list(itertools.permutations(range(6)))); fix=(perms==np.arange(6)).sum(1); rows6=np.arange(6)
T={k:[0,0,0,0] for k in range(6)}
for r in csv.DictReader(open(sys.argv[1])):
    S=int(r['S']); P=int(r['P'])
    A=np.array([[int(r['a%d%d'%(i+1,j+1)]) for j in range(6)] for i in range(6)],dtype=np.int64)
    vals=A[rows6,perms]; sums=vals.sum(1); logs=np.log(vals.astype(np.float64)).sum(1)
    s_ok=(sums==S); p_close=np.abs(logs-math.log(P))<1e-9; p_ok=np.zeros(720,bool)
    for i in np.nonzero(p_close)[0]:
        pr=1
        for v in vals[i]: pr*=int(v)
        p_ok[i]=(pr==P)
    for k in range(5):
        m=(fix==k); t=T[k]; t[0]+=int(m.sum()); t[1]+=int((s_ok&m).sum()); t[2]+=int((p_ok&m).sum()); t[3]+=int((s_ok&p_ok&m).sum())
te=0;tb=0
for k in range(5):
    n,s,p,b=T[k]; e=s*p/n; te+=e; tb+=b
    print("shared cells %d: candidates %9d sum ok %6d (%.2e) product ok %5d (%.2e) both %d expected-indep %.2f"%(k,n,s,s/n,p,p/n,b,e))
print("stratified total: both %d, expected if independent %.2f, ratio %.2f"%(tb,te,tb/te))
