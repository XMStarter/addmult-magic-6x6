"""Compare the model with the number of squares with 13 exact lines found by exhaustive search on 802 pairs."""
import math,sys
from pathlib import Path
HERE=Path(__file__).parent/'data'
obs={}
for l in open(HERE/'pairs13.txt'):
    S,P,c,L,V=l.split(); obs[(int(S),int(P))]=int(c)
rows=[]
for l in open(HERE/'pairs13_model.txt'):
    S,P,L,V,Veff,e0,e1,e2=l.split(); rows.append((int(S),int(P),int(L),int(V),float(Veff),float(e0),float(e1),float(e2)))
print("pairs",len(rows),"observed 13-line squares",sum(obs[(r[0],r[1])] for r in rows))
tot=sum(math.exp(r[6]) for r in rows); print("model total E13 = %.1f"%tot)
for S in sorted({r[0] for r in rows}):
    rr=[r for r in rows if r[0]==S]
    o=sum(obs[(r[0],r[1])] for r in rr); m=sum(math.exp(r[6]) for r in rr)
    print(" S=%d pairs=%d observed=%d model=%.2f ratio=%.3f"%(S,len(rr),o,m,o/m if m>0 else 0))
# does the model rank? sort by model, cumulative observed
rows.sort(key=lambda r:-r[6])
n=len(rows); 
for q in (0.1,0.25,0.5,1.0):
    k=int(n*q); o=sum(obs[(r[0],r[1])] for r in rows[:k]); m=sum(math.exp(r[6]) for r in rows[:k]); print(" top %.0f%% by model: observed %d, model %.1f"%(q*100,o,m))
# Poisson fit of a single constant kappa: obs ~ Poisson(kappa*E)
kappa=sum(obs.values())/tot; print("kappa (obs/model) = %.4f, ln kappa = %.2f"%(kappa,math.log(kappa)))
# fit ln(obs rate) = a + b*lnE via Poisson regression (Newton)
import numpy as np
x=np.array([r[6] for r in rows]); y=np.array([obs[(r[0],r[1])] for r in rows],float)
a,b=math.log(kappa),1.0
for it in range(100):
    mu=np.exp(a+b*x); g=np.array([np.sum(y-mu),np.sum((y-mu)*x)]); Hm=np.array([[np.sum(mu),np.sum(mu*x)],[np.sum(mu*x),np.sum(mu*x*x)]]); d=np.linalg.solve(Hm,g); a+=d[0]; b+=d[1]
    if abs(d[0])+abs(d[1])<1e-10: break
cov=np.linalg.inv(Hm); print("Poisson regression: ln rate = %.2f + %.2f*lnE_model  (se %.2f, %.2f)"%(a,b,cov[0,0]**.5,cov[1,1]**.5))
print("pairs with squares: (S,P,L,V,Veff,lnE13,count)")
for r in rows:
    if obs[(r[0],r[1])]: print("  ",r[0],r[1],r[2],r[3],r[4],r[6],obs[(r[0],r[1])])
