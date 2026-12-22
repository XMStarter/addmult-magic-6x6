from listp import *
import sys,time
def primes(u):
 return [k for k in range(2,u+1) if all(k%p for p in range(2,math.isqrt(k)+1))]
def enum(B,S):
 m=B**6
 pp=primes((B//253000+140-15)//6)
 for base,E in viable(B,S):
  n=len(E)
  def go(ps,i,b):
   j=len(ps)
   for k in range(i,len(pp)-n+j+1):
    p=pp[k]
    qs=ps+pp[k:k+n-j]
    if b*math.prod(p**e for p,e in zip(qs[j:],E[j:]))>B:break
    v=vals(qs,E)
    if metric(v,max(S,6*qs[-1]+15))>m:break
    c=b*p**E[j]
    if j+1==n:
     if metric(v,max(S,6*p+15))<=c**6:yield c,qs,E,v
    else:yield from go(ps+[p],k+1,c)
  yield from go([],0,1)
if __name__=='__main__':
 S=int(sys.argv[1])
 B=int(sys.argv[2]) if len(sys.argv)>2 else 10**9
 t=time.process_time()
 n=0
 for c,qs,E,v in enum(B,S):
  n+=1
  if n%10000==0:print(n,time.process_time()-t,file=sys.stderr,flush=True)
  print(c,*qs)
 print(S,n,time.process_time()-t,file=sys.stderr)
