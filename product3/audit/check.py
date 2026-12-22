"""Small independent sample validation of the interval sieve."""
import math
from pathlib import Path
from bisect import bisect_left,bisect_right,insort
from collections import defaultdict
root=Path(__file__).resolve().parents[1]
def nth(v,k):
    b=math.floor(v**(1/k))
    if b**k<v:b+=1
    assert (b-1)**k<v<=b**k
    return b
def lg(y):
    n=y.bit_length()-1
    z=y<<(30-n)
    for _ in range(20):
        w=(z*z)>>30
        move=int(w>=1<<31)
        z=w>>move
        n=2*n+move
    return n
for y in range(1,15951):
    s=math.log2(y)*2**20-lg(y)
    assert 0<=s<2
items={}
for j,l in enumerate(open(root/'products.dat')):
    if j%1487!=0:continue
    p,h,*q=map(int,l.split())
    items[p]=h,q
ranges=defaultdict(list)
for l in open(root/'ranges.dat'):
    n=l.index(' ')
    p=int(l[:n])
    if p not in items:continue
    u=list(map(int,l[n:].split()))
    ranges[p]=list(zip(u[::2],u[1::2]))
def calc(p,q,h):
    ds=[i for i in range(1,h-14)if p%i==0]
    points=[]
    for x in ds:
        r=p//x
        if r==1:s=5
        else:
            g=max(2*t for t in q if r%t==0)
            s=nth(5**5*r,5)
            if g**5>=r:
                s=max(s,g+nth((256*r+g-1)//g,4))
        start=max(x+s,547,6*max(q)+15)
        if start<=h: points.append((start,x))
    points.sort()
    vals=[]
    for i,(l,x) in enumerate(points):
        insort(vals,x)
        if len(vals)<36:continue
        hi=points[i+1][0]-1 if i+1<len(points) else h
        if l>hi:continue
        if any(sum(v%t==0 for v in vals)<6 for t in q):continue
        if len(vals)-bisect_left(vals,(l+20)//6)<6:continue
        j=max(30,bisect_left(vals,(l+20)//6))
        low=vals[:30]+vals[j:j+6]
        top=[]
        for r in range(1,7):
            cutoff=(hi-r*(r-1)//2-(6-r)*(7-r)//2)//r
            if top:cutoff=min(cutoff,top[-1]-1)
            k=bisect_right(vals,cutoff)
            if k<6:break
            top+=vals[k-6:k][::-1]
        if len(top)<36:continue
        top=top[::-1]
        if any(a>b for a,b in zip(low,top)) or math.prod(low)>p**6:continue
        # Exact majorization bound using the sum of logs, independent of fixed-point code
        L=6*math.log(p)-sum(map(math.log,low))
        total=sum(low)
        for a,b in reversed(list(zip(low,top))):
            if a==b:continue
            u=min(1.,L/math.log(b/a));total+=(b-a)*u
            if u<1:break
            L-=math.log(b/a)
        hi=min(hi,math.floor((total+1e-8)/6))
        if hi>=l:yield l,hi
cnt=t=0
for p,(h,q)in items.items():
    for l,r in calc(p,q,h):
        cnt+=1;t+=r-l+1
        assert any(a<=l<=r<=b for a,b in ranges[p]), (p,l,r,ranges[p])
print(len(items),cnt,t)
