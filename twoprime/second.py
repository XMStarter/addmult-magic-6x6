from math import prod
B=10**18
def calc(p,q):
    d=sorted(p**i*q**j for i in range(60) for j in range(38) if p**i*q**j<=1327+B//76010743)
    F=prod(d[:24]);T=sum(d[20:24])
    good=[]
    for j,m in enumerate(d):
        if j<35: continue
        L=[M*max(1,(m+19-M)//5,m+15-M-T) for M in d[:j+1] if 6*M>m+15]
        if len(L)>=6 and F*prod(sorted(L)[:6])<=B**6: good.append(m)
    print(p,q,T,len(d),len(good),max(good,default=0))
for p,q in [(2,q)for q in (3,5,7,11,13,17,19,23,29,31,37)]+[(3,5),(3,7)]: calc(p,q)
