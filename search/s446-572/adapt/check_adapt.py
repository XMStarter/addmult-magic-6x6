"""Check of the choice of a low label at the thresholds for n and for the share of high 6-sets."""
from collections import Counter
import random,subprocess,re
rng=random.Random(6311560)
def scan(g,bad=False):
    first=[r[i] for i,r in enumerate(g)]
    last=[r[(i+1)%6 if bad else 5-i] for i,r in enumerate(g)]
    return {tuple(sorted(x)) for x in g+list(zip(*g))+[first,last]}
def check(n,h,kind,shift):
    v=rng.sample(range(1,93),36)
    if kind!='small':v[shift%36]=240
    g=[v[j:j+6] for j in range(0,36,6)]
    target=scan(g,kind=='cycle')
    needed=h-sum(r[-1]>=240 for r in target)
    noise=set()
    while len(noise)<n-len(target):
        high=len(noise)<needed
        row=rng.sample(range(93,199),3 if high else 4)+[199,200]+([240] if high else [])
        noise.add(tuple(sorted(row)))
    assert min(Counter(x for r in noise for x in r).values())>=8
    pool=list(target|noise)
    assert len(pool)==n and sum(r[-1]>=240 for r in pool)==h
    rng.shuffle(pool)
    msg=str(n)+'\n'+'\n'.join(' '.join(map(str,row)) for row in pool)+'\n'
    p=subprocess.run(['./test','raw'],check=True,text=True,capture_output=True,input=msg)
    if kind!='ok':
        assert not p.stdout
        return
    out=p.stdout.splitlines()
    assert len(out)==7
    a=[list(map(int,t.split())) for t in out[1:]]
    assert scan(a)==target and len(set(sum(a,[])))==36
    lead,size=map(int,re.search(r'lead=(\d+) n=(\d+)',out[0]).groups())
    assert size==n and (lead<240)==(n>1000 and 20*h>=9*n),out[0]
    print('case',n,h,lead)
for i,n in enumerate((1000,1001,1024,1025,1536,1537,2048,2049,2292,3072,3073,4096,4097,8192)):
    h=(9*n+19)//20
    check(n,h-1,'ok',2*i)
    check(n,h,'ok',2*i+1)
    if n in [1001,1537,2049,3073,4097,8192]:
        check(n,h,'cycle',i)
        check(n,h,'small',i)
print('threshold tests: 28 positive, 6 six-cycles, 6 grids below M')
