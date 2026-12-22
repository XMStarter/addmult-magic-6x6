from basic import *
B=10**9
def vals(ps,E,cap=30):
 out=[1]
 for p,e in zip(ps,E):out=sorted(x*p**k for x in out for k in range(e+1))[:cap]
 return out
def metric(v,S):
 v=[min(x,j+1+(S//6-30))for j,x in enumerate(v)]
 return math.prod(v)*math.prod(S-sum(v[5*i:5*i+5])for i in range(6))
def viable(B,S):
 m=B**6
 for n,E in powers(B):
  if math.prod(t+1 for t in E)<36:continue
  if metric(vals(P,E),S)<=m:yield n,E
if __name__=='__main__':
 for S in [3500,3000,2500,2000,1500,1000,750,544]:
  z=list(viable(B,S))
  print(S,len(z),collections.Counter(len(e)for n,e in z))
  if z:print(z[:4],max(B//(n//P[len(e)-1]**e[-1])for n,e in z))
