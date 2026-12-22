import itertools as I,collections
from functools import lru_cache
alpha='abc12345'
idx=tuple(range(8))
G=[u+v for u in I.permutations(range(3))for v in I.permutations(range(3,8))]
def mv(p,a):
 return tuple(sorted(p[x]for x in a))
def move(p,s):
 return tuple(sorted((mv(p,a)for a in s),key=lambda x:(len(x),x)))
pairs=list(I.combinations(idx,2))+[(i,i)for i in range(3)]
high={n:[x for x in I.combinations_with_replacement(idx,n)if all(x.count(i)<=1+(i<3)for i in x)]for n in range(3,7)}
def rec(sub,remain,group,allowed,prev=()):
 if not remain:
    yield sub,group
    return
 for n in range(max(3,len(prev)),3+remain):
    seen=set()
    for x in high[n]:
       if (len(x)==len(prev) and x<=prev) or x in seen:continue
       if sum(t>=3 for t in x)>allowed:continue
       nxt=[]
       for p in group:
         w=mv(p,x)
         seen.add(w)
         if w==x:nxt.append(p)
       yield from rec(sub+(x,),remain+2-n,nxt,allowed-sum(t>=3 for t in x),x)
def miss(k,res):
 if any(i<0 for i in res):return
 while k<8 and not res[k]:k+=1
 if k==8:
    yield ();return
 for a in range(min(k<3,res[k]//2)+1):
    for adj in I.combinations([x for x in range(k+1,8)if res[x]>0],res[k]-2*a):
       b=res[:]
       b[k]=0
       for x in adj:b[x]-=1
       for t in miss(k+1,b):yield ((k,k),)*a+tuple((k,i)for i in adj)+t
def gen(z,e0,e1):
 ex=tuple(range(e0))+tuple(range(3,3+e1))
 group=[p for p in G if mv(p,ex)==ex]
 H=2*z+2-e0-e1
 singles=[(i,)for i in idx if i not in ex]
 seen=set()
 for w,g in rec((),H,group,3*H-6-e0):
    if w in seen:continue
    sym=[]
    for p in group:
        v=move(p,w)
        seen.add(v)
        if v==w:sym.append(p)
    ct=collections.Counter(I.chain.from_iterable(singles+pairs+list(w)))
    req=[ct[i]-6*(1+(i<3)) for i in idx]
    drop=set()
    for t in miss(0,req):
       if t in drop:continue
       for p in sym:drop.add(move(p,t))
       s=[()]*z+singles+[p for p in pairs if p not in t]+list(w)
       assert len(set(s))==len(s)==36
       assert sorted(I.chain.from_iterable(s))==sorted((idx[:3]+idx)*6)
       yield s
if __name__=='__main__':
 import sys
 for z in range(2):
   for a in range(3):
     for b in range(3-a):
        v=0
        for s in gen(z,a,b):
           print(' '.join(''.join(alpha[x]for x in e)or '-' for e in s))
           v+=1
        print(z,a,b,v,file=sys.stderr,flush=True)
