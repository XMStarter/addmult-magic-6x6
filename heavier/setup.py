from itertools import permutations,combinations,product
a=range(6)
p=[s for s in permutations(a) if sum(i==j for i,j in enumerate(s))==1 and sum(i+j==5 for i,j in enumerate(s))==1]
masks=[sum(1<<(i*6+j) for i,j in enumerate(s)) for s in p]
G=[]
for s in permutations(a):
 if any(s[i]+s[5-i]!=5 for i in a):continue
 for t,r in product(range(2),repeat=2):
  g=[]
  for i,j in product(a,repeat=2):
   x,y=s[i],s[j]
   if t:x,y=y,x
   if r:y=5-y
   g.append(6*x+y)
  G.append(tuple(g))
def gen(t,m):
 i,j=divmod(t,6)
 for x,y in product(combinations(set(a)-{i},m-1),combinations(set(a)-{j},m-1)):
  z={6*h+j for h in x}|{6*i+h for h in y}
  r=set(a)-{i,*x}
  for c in permutations(set(a)-{j,*y}):
   l=z|{6*g+h for g,h in zip(r,c)}
   if len([h for h in l if h//6==h%6])!=1+(i==j):continue
   if len([h for h in l if h//6+h%6==5])!=1+(i+j==5):continue
   yield sum(1<<g for g in l)

assert len(p)==96 and len(set(G))==192
assert {g[0] for g in G}=={i for i in range(36) if i//6==i%6 or i//6+i%6==5}
assert len({g[1] for g in G})==24
if __name__=='__main__':
 with open('masks','w') as f:print(*masks,file=f)
 with open('types','w') as f,open('singles','w') as s:
  for m in (3,4):
   for t in ((0,1) if m==3 else (1,)):
    print(len({g[t] for g in G}),1,t,m,file=f)
    seen=set()
    n=0
    for z in gen(t,m):
     if z in seen:continue
     orb={sum(1<<g[i]for i in range(36)if z&(1<<i))for g in G if g[t]==t}
     assert not seen&orb
     n+=1;seen.update(orb)
     print(m,t,z,file=s)
    print('m',m,'cell',t,'singleton classes',n,'sets',len(seen))
