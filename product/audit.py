"""Complete regeneration of the candidates with Python integers."""
import sys
import math
from functools import lru_cache
def primes(u):
 return [k for k in range(2,u+1) if all(k%p for p in range(2,math.isqrt(k)+1))]

def powers(B,pp=None,n=1,exps=()):
 if pp is None:pp=primes(50)
 if exps:yield n,exps
 p=pp[len(exps)]
 for k in range(1,64):
  n*=p
  if n>B:break
  yield from powers(B,pp,n,exps+(k,))

def metric(v,S):
 v=[min(x,j+1+(S//6-30))for j,x in enumerate(v)]
 return math.prod(v)*math.prod(S-sum(v[5*i:5*i+5])for i in range(6))


@lru_cache(maxsize=40000)
def append_prime(v,p,e):
 if len(v)==30 and p>v[-1]:
  return v
 return tuple(sorted(x*p**k for k in range(e+1) for x in v)[:30])

def candidates(B,s0):
 cap=B**6
 pp=primes((B//253000+140-15)//6)
 for base,exps in powers(B):
  if math.prod(t+1 for t in exps)<36:continue
  k=len(exps)
  def dfs(prefix,start,b,v):
   j=len(prefix)
   for i in range(start,len(pp)-k+j+1):
    tail=pp[i:i+k-j]
    last=tail[-1]
    s=max(s0,6*last+15)
    c=b*math.prod(p**e for p,e in zip(tail,exps[j:]))
    if c>B:break
    u=v
    for p,e in zip(tail,exps[j:]):
     u=append_prime(u,p,e)
    f=metric(u,s)
    if f>cap:break
    if len(tail)==1:
     if f<=c**6:
      yield c,tuple(prefix+tail),u
    else:
     p=tail[0]
     yield from dfs(prefix+[p],i+1,b*p**exps[j],append_prime(v,p,exps[j]))
  yield from dfs([],0,1,(1,))

if __name__=='__main__':
 B=int(sys.argv[1])
 s0=int(sys.argv[2])
 tab={}
 for line in open(sys.argv[3]):
  p,s,*pp=map(int,line.split())
  assert p not in tab
  tab[p]=(s,tuple(pp))
 n=total=peak=0
 for p,pp,v in candidates(B,s0):
  s,check=tab.pop(p)
  assert check==pp and metric(v,s)<=p**6<metric(v,s+1)
  lo=max(s0,6*pp[-1]+15)
  assert lo<=s
  n+=1
  total+=s-lo+1
  peak=max(peak,s)
 assert not tab
 print('verified',n,total,peak)
