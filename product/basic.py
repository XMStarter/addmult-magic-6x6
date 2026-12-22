import math,collections
P=[2,3,5,7,11,13,17,19,23,29,31,37,41,43,47]
def powers(B,idx=0,n=1,exps=()):
 if exps:yield n,exps
 p=P[idx]
 for k in range(1,64):
  n*=p
  if n>B:break
  yield from powers(B,idx+1,n,exps+(k,))
def value(D,m):
 out=[1]
 for p,e in zip(P,D):
  out=sorted(x*p**k for x in out for k in range(e+1))[:m]
 return out
def nums(B):
 best=[]
 for n,E in powers(B):
  if math.prod(t+1 for t in E)<36:continue
  if any(n*P[k]<=B for k in range(len(E))):continue
  v=value(E,30)
  w=math.prod(v)
  best.append((w,n,E,v))
 return sorted(best)
if __name__=='__main__':
 for b in [10**8,10**9,10**10]:
  a=nums(b)
  print(b,len(a))
  for m,n,e,v in a[:6]:
   print(int(m**(1/6)),n,e,v)
