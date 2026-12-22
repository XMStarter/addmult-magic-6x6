from itertools import permutations
p=[s for s in permutations(range(6)) if sum(a==i for i,a in enumerate(s))==1 and sum(a+i==5 for i,a in enumerate(s))==1]
idx=lambda x:[6*i+a for i,a in enumerate(x)]
masks=[sum(1<<j for j in idx(s)) for s in p]
conf=[sum(1<<i for i,h in enumerate(masks) if (s&h).bit_count()>1) for s in masks]
cells=[sum(1<<i for i,h in enumerate(masks) if (h>>j)&1) for j in range(36)]
def bits(x):
 while x:
  t=x&-x;yield t.bit_length()-1;x^=t
counts=[0]*13
def rec(c,ok,once,twice):
 counts[len(c)]+=1
 if len(c)==12:
  assert twice+1==1<<36
  yield c;return
 best=9999
 for j in bits(((1<<36)-1)^twice):
  r=ok&cells[j]
  m=r.bit_count()-1+((once>>j)&1)
  if m<=0: return
  if m<best: best=m;ch=r
 for i in bits(ch):
  ok^=1<<i
  avail=ok&~conf[i]
  for j in bits(masks[i]&once):avail &= ~cells[j]
  yield from rec(c+(i,),avail,once|masks[i],twice|(once&masks[i]))

def actions():
 for s in permutations(range(6)):
  if any(s[i]+s[5-i]!=5 for i in range(3)):continue
  for t in (0,1):
   for r in (0,1):
    pm=[]
    for f in p:
     h=[None]*6
     for i,j in enumerate(f):
      a,b=s[i],s[j]
      if t:a,b=b,a
      if r:b=5-b
      h[a]=b
     pm.append(p.index(tuple(h)))
    yield tuple(pm)
def pairs(c):return [tuple(i for i,v in enumerate(c) if ((masks[v]>>j)&1)) for j in range(36)]

stats=[0]*11
allmask=(1<<36)-1
def run(c,ok,once,twice):
 s=len(c)
 stats[s]+=1
 if s==10:
  if once.bit_count()==35 and all((once&~twice&masks[v]).bit_count()==1 for v in c):
   yield c
  return
 for h in c:
  single=masks[h]&~twice
  if single.bit_count()-1 > 10-s: return
  poss=0
  for i in bits(single):
   poss+=bool(ok&cells[i])
  if poss+1<single.bit_count():return
 for i in bits(ok):
  ok^=1<<i
  avail=ok&~conf[i]
  for j in bits(masks[i]&once):avail &= ~cells[j]
  yield from run(c+(i,),avail,once|masks[i],twice|(once&masks[i]))

def orbits(candidates, group):
 found=set()
 reps=[]
 for c in candidates:
  c=tuple(sorted(c))
  if c in found:
   continue
  reps.append(c)
  orb={tuple(sorted(g[v] for v in c)) for g in group}
  assert not (found&orb)
  found.update(orb)
 return reps,found

G=list(actions())
assert len(p)==96
assert len(G)==192 and len(set(G))==192
assert set(g[0] for g in G)==set(range(96))
seed=((0,),((1<<96)-1)^conf[0],masks[0],0)
selected,full=orbits(rec(*seed),G)
special,partial=orbits(run(*seed),G)
assert len(selected)==4 and len(full)==64
assert len(special)==4 and len(partial)==192
for c in partial:
 assert any(set(c).issubset(b) for b in full)
for c in full:
 assert len(set(pairs(c)))==36
 assert all(len(q)==2 for q in pairs(c))

def alllines(k):
 c=selected[k]; g=pairs(c)
 return [g[6*i:6*i+6] for i in range(6)]+[g[i::6] for i in range(6)]+[g[::7],g[5:31:5]]
def aut(k):
 c=selected[k]
 return [tuple(c.index(g[v]) for v in c)for g in G if {g[v] for v in c}==set(c)]
def mats(k):
 lines=alllines(k)
 out=[]
 for l in lines:
  m=[-1]*12
  for i,j in l:m[i]=j;m[j]=i
  assert sorted(m)==list(range(12))
  out.append(m)
 assert len({tuple(m) for m in out})==14
 return out
if __name__=='__main__':
 with open('cases.h','w') as f:
  def dump(name,t):
   print('constexpr int',name,'=',str(t).replace('(','{').replace(')','}').replace('[','{').replace(']','}'),';',file=f)
  dump('sz[4]',[len(aut(k)) for k in range(4)])
  dump('G[4][24][12]',[aut(k) for k in range(4)])
  dump('allM[4][14][12]',[mats(k) for k in range(4)])
 for k in range(4):
  L=alllines(k)
  assert len(aut(k))==len(set(aut(k)))
  for g in aut(k):
   for r in L:
    assert sorted(tuple(sorted((g[i],g[j]))) for i,j in r) in [sorted(l) for l in L]

 print('mask count',len(p),'full',len(full),'partial',len(partial))
 for i,r in enumerate(selected):
  print('class',i,'masks',*r,'stabilizer',len(aut(i)))
