from itertools import product,combinations_with_replacement
from collections import Counter
def partitions(n,hi=20):
 if n==0:yield ()
 for k in range(min(n,hi),0,-1):
  for t in partitions(n-k,k):
   yield (k,)+t
def test(e,largest=6):
 d=list(product(*(range(a+1) for a in e)))
 s=sorted(map(sum,d))
 if len(s)<36: return (0,0)
 if sum(s[:36])>sum(e)*6:return (len(s),sum(s[:36]))
 types=sorted(set(e))
 for wx in product(range(1,largest+1),repeat=len(types)):
    w=[wx[types.index(b)]for b in e]
    s=sorted(sum(a*b for a,b in zip(w,x)) for x in d)
    if sum(s[:36])>6*sum(a*b for a,b in zip(w,e)):return (w,sum(s[:36]),6*sum(a*b for a,b in zip(w,e)))
 return 'OK'
if __name__=='__main__':
 for e in partitions(11):
    if len(e)>=7: print(e,test(e,8))
