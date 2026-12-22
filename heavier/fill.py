from setup import *
from collections import Counter
idx={m:j for j,m in enumerate(masks)}
A=[]
for g in G:
 A.append(tuple(idx[sum(1<<g[i] for i in range(36) if m&(1<<i))] for m in masks))
def orbit(c):return {tuple(sorted(g[v] for v in c)) for g in A}
def labels(c):
 return [tuple(i for i,v in enumerate(c) if ((masks[v]>>j)&1)) for j in range(36)]
from collections import defaultdict,Counter
lines=[tuple([i//6,6+i%6]+[12]*(i//6==i%6)+[13]*(i//6+i%6==5)) for i in range(36)]
def fill(m,t,L,s,c):
 y=labels(c);r=len(c)
 miss=[2+(m-2)*int(i==t)-((L>>i)&1)-len(g) for i,g in enumerate(y)]
 assert all(v>=0 for v in miss)
 assert all(sum(miss[i] for i,h in enumerate(lines) if j in h)==2*s for j in range(14))
 if s==1:
  u=[g+(r,)*d for g,d in zip(y,miss)]
  assert len(set(u))==36 and max(miss)<=2
  yield u;return
 groups=defaultdict(list)
 for i,(g,d) in enumerate(zip(y,miss)):
  groups[g,d].append(i)
 table=[]
 for (_,d),cells in groups.items():
  opts=[range(d+1) if i!=t else range(max(1,d-2),min(3,d)) for i in cells]
  if len(cells)>d+1:return
  if d==0:continue
  options=[choice for choice in product(*opts) if len(set(choice))==len(cells)]
  if not options:return
  table.append((cells,d,options))
 table.sort(key=lambda t:(len(t[2]),-len(t[0])))
 x=[0]*36
 left=[2]*14;avail=[4]*14
 def go(a):
  if a==len(table):
   assert not any(left)
   if tuple(x)<tuple(v-w for v,w in zip(miss,x)):
    u=[g+(r,)*w+(r+1,)*(d-w)for g,d,w in zip(y,miss,x)]
    assert len(set(u))==36
    yield u
   return
  cells,d,options=table[a]
  for choice in options:
   valid=True
   for i,w in zip(cells,choice):
    x[i]=w
    for j in lines[i]:
     left[j]-=w;avail[j]-=d
     if left[j]<0 or left[j]>avail[j]:valid=False
   if valid:yield from go(a+1)
   for i,w in zip(cells,choice):
    for j in lines[i]:left[j]+=w;avail[j]+=d
 yield from go(0)

def write(u,n,f):
 print(n,*(''.join('0123456789A'[j] for j in g) for g in u),file=f)
if __name__=='__main__':
 seen=set()
 C=Counter()
 out=open('grids','w')
 for l in open('found'):
  t,z,*q=map(int,l.split());c=tuple(sorted(q))
  if c in seen:continue
  orb=orbit(c)
  y=labels(c);assert len(set(y))==36 and z==0
  seen.update(orb)
  C[11,max(map(len,y))]+=1
  write(y,11,out)
 assert len(seen)==2688
 types=[tuple(map(int,l.split())) for l in open('singles')]
 for l in open('rcases'):
  id,s,*c=map(int,l.split());m,t,L=types[id-1]
  for u in fill(m,t,L,s,c):
   C[11-s,m]+=1
   write(u,11-s,out)
 print('schemes',C)
