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

board=[tuple([i//6,6+i%6]+[12]*(i//6==i%6)+[13]*(i//6+i%6==5)) for i in range(36)]
assert len(p)==96 and len(set(G))==192

def gen(T,empty):
    degree=lambda i:int(i in T)-2*int(i==empty)
    target=[1+sum(degree(i) for i in range(36) if j in board[i]) for j in range(14)]
    if min(target)<0:return
    opts=[]
    for r in a:
        cells=[r*6+j for j in a if r*6+j not in T and r*6+j!=empty]
        opts.append(list(combinations(cells,target[r])))
    def dfs(r,w):
        if r==6:
            if not any(target[6:]):
                yield w
            return
        for g in opts[r]:
            m=w
            for i in g:
                m|=1<<i
                for j in board[i][1:]:target[j]-=1
            if min(target[6:])>=0 and max(target[6:])<=5-r:
                yield from dfs(r+1,m)
            for i in g:
                for j in board[i][1:]:target[j]+=1
    yield from dfs(0,0)

def heavy():
    seen=set()
    for i,j in combinations(range(36),2):
        if (i,j) in seen: continue
        orb={tuple(sorted((g[i],g[j]))) for g in G}
        seen.update(orb)
        yield (i,j),len(orb)
if __name__=='__main__':
    with open('masks','w') as f:print(*masks,file=f)
    with open('types','w') as f,open('singles','w') as s:
        for i,(T,count) in enumerate(heavy()):
            d,e=T
            print(count,2,d,3,e,3,file=f)
            H=[g for g in G if {g[d],g[e]}==set(T)]
            candidates=[-1]
            if d//6!=e//6 and d%6!=e%6:
                candidates.extend([d//6*6+e%6,e//6*6+d%6])
            seen=set()
            n=0
            for empty in candidates:
                for z in gen(T,empty):
                    if (empty,z) in seen:continue
                    orb={(g[empty] if empty>=0 else -1,sum(1<<g[i]for i in range(36)if z&(1<<i)))for g in H}
                    assert not seen&orb
                    n+=1;seen.update(orb)
                    print(d,e,empty,z,file=s)
            print('pair',T,'classes',n,'sets',len(seen))
