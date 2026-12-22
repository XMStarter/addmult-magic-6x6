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
def fill(t,v,empty,L,s,c):
 y=labels(c);r=len(c)
 miss=[2+int(i==t or i==v)-2*int(i==empty)-((L>>i)&1)-len(g) for i,g in enumerate(y)]
 assert all(v>=0 for v in miss)
 assert all(sum(miss[i] for i,h in enumerate(lines) if j in h)==2*s for j in range(14))
 if s==1:
  u=[g+(r,)*d for g,d in zip(y,miss)]
  assert max(miss)<=2
  if len(set(u))!=36:return
  yield u;return
 groups=defaultdict(list)
 for i,(g,d) in enumerate(zip(y,miss)):
  groups[g,d].append(i)
 table=[]
 for (_,d),cells in groups.items():
  opts=[range(max(0,d-2),min(2,d)+1) for i in cells]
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
 print(n,*(''.join('0123456789A'[j] for j in g) or '_' for g in u),file=f)

def canon(x):
 # x = (n-1 or n-2 simple labels + one or two doubled). use actual grids with stabilizer of T,L
 n=1+max(max(g,default=-1) for g in x)
 r=2*n-11
 p=tuple(sum(1<<j for j,t in enumerate(x) if i in t) for i in range(r))
 b=tuple(tuple(t.count(i)for t in x)for i in range(r,n))
 return tuple(sorted(p)),tuple(sorted(b))
def stabilizer(T,L,e):
 return [g for g in G if {g[v] for v in T}==T and (e<0 or g[e]==e)
         and all((L>>v&1)==(L>>g[v]&1) for v in range(36))]
def action(u,g):
 b=[None]*36
 for j,w in enumerate(g):b[w]=u[j]
 return b
def checked(u,n):
 assert len(set(u))==36
 expected=sorted(list(range(n))+list(range(2*n-11,n)))
 for i in range(14):
  assert sorted(a for j,v in enumerate(u) if i in lines[j] for a in v)==expected
 assert sorted(len(g) for g in u if len(g)>=3)==[3,3]
if __name__=='__main__':
 seen=set();C=Counter()
 out={k:open('g%d'%k,'w')for k in (9,10,11)}
 for l in open('found'):
  t,z,*q=map(int,l.split());c=tuple(sorted(q))
  if c in seen:continue
  orb=orbit(c)
  y=labels(c);checked(y,11)
  seen.update(orb)
  C[11,y.count(())]+=1
  write(y,11,out[11])
 print('simple',len(seen),C,flush=True)
 types=[tuple(map(int,l.split())) for l in open('singles')]
 groups=[stabilizer({t,v},L,e) for t,v,e,L in types]
 seen=set()
 raw=Counter()
 for l in open('rcases'):
  id,s,*c=map(int,l.split());t,v,e,L=types[id-1]
  for u in fill(t,v,e,L,s,c):
   n=11-s
   checked(u,n)
   raw[n,e>=0]+=1
   key=canon(u)
   if key in seen:continue
   for g in groups[id-1]:seen.add(canon(action(u,g)))
   C[n,e>=0]+=1
   write(u,n,out[n])
 print('raw',raw)
 print('schemes',C)
