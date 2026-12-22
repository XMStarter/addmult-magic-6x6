from fractions import Fraction as Q
from math import lcm,gcd
from functools import reduce

def exact(W,x,v):
    # Interpolation in the kernel of the equalities that hold almost exactly.
    cols=[j for j,t in enumerate(x)if abs(t)>1e-8]
    rows=[i for i,t in enumerate(v)if t<1e-6]
    pivots=[]
    for i in rows:
        a={j:Q(int(W[i,j]))for j in cols if W[i,j]}
        for h,b in pivots:
            t=a.get(h)
            if t:
                for j,u in b.items():
                    z=a.get(j,0)-u*t
                    if z:a[j]=z
                    else:a.pop(j,None)
        if a:
            h=min(a,key=lambda j:abs(a[j]))
            t=a[h]
            pivots.append((h,{j:u/t for j,u in a.items()}))
    for scale in [1000000,1000000000,1000000000000,1000,1]:
        y={j:Q(round(float(x[j])*scale))for j in cols}
        for h,a in reversed(pivots):
            y[h]=-sum((b*y[j] for j,b in a.items()if j!=h),Q(0))
        den=lcm(*(t.denominator for t in y.values()))
        z=[int(y.get(j,0)*den)for j in range(len(x))]
        d=reduce(gcd,z)
        if d==0:continue
        z=[t//d for t in z]
        if min(z[143:],default=0)<0:continue
        val=[sum(z[j]*int(r[j])for j in cols)for r in W]
        if min(val)>=0 and max(val)>0:return z
