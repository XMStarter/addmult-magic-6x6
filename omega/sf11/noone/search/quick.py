from fractions import Fraction
from math import gcd,lcm
from functools import reduce
from itertools import chain
def exact(W,x,v,free=143):
    cols=[j for j,t in enumerate(x)if abs(t)>1e-8]
    rows=[i for i,t in enumerate(v)if t<1e-6]
    pivots=[]
    for i in rows:
        a={j:int(W[i,j])for j in cols if W[i,j]}
        for h,b in pivots:
            t=a.get(h)
            if t:
                c=b[h];g=gcd(c,t);c//=g;t//=g
                if c!=1:a={j:r*c for j,r in a.items()}
                for j,u in b.items():
                    z=a.get(j,0)-u*t
                    if z:a[j]=z
                    else:a.pop(j,None)
                g=reduce(gcd,a.values(),0)
                if g>1:a={j:r//g for j,r in a.items()}
        if a:
            h=min(a,key=lambda j:abs(a[j]))
            pivots.append((h,a))
    for scale in [1000000,1000000000,1000000000000,1000,1]:
        y={j:round(float(x[j])*scale)for j in cols}
        for h,a in reversed(pivots):
            v=-sum((b*y[j] for j,b in a.items()if j!=h),0)
            z=Fraction(v,a[h])
            y[h]=z.numerator if z.denominator==1 else z
        den=lcm(*(t.denominator for t in y.values()))
        z=[int(y.get(j,0)*den)for j in range(len(x))]
        d=reduce(gcd,z)
        if d==0:continue
        z=[t//d for t in z]
        if min(z[free:],default=0)<0:continue
        val=[sum(z[j]*int(r[j])for j in cols)for r in W]
        if min(val)>=0 and max(val)>0:return z
