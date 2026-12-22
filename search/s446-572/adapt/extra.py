"""Two maxima in one row, the start at the smaller one, and all mask sizes."""
import random,subprocess,re
from pathlib import Path
rng=random.Random(274175)
def scan(a):
    return {tuple(sorted(t)) for t in a+list(zip(*a))+[[a[i][i] for i in range(6)],[a[i][5-i] for i in range(6)]]}
def run(pool,expected=None,size=None):
    rng.shuffle(pool)
    msg=str(len(pool))+'\n'+'\n'.join(' '.join(map(str,row)) for row in pool)+'\n'
    p=subprocess.run(['./test','raw'],check=True,text=True,capture_output=True,input=msg)
    if expected is None:
        assert not p.stdout
        return
    lines=p.stdout.splitlines()
    assert len(lines)==7
    a=[list(map(int,t.split())) for t in lines[1:]]
    assert scan(a)==expected and len(set(sum(a,[])))==36
    if size:
        assert f'lead=240 n={size} ' in lines[0],lines[0]
def check_limits():
    sizes=(14,500,501,512,513,1024,1025,1536,1537,2048,2049,2292,3072,3073,4096,4097,8192)
    for n in sizes:
        labels=[241,240]+list(range(1,35))
        a=[labels[6*i:6*i+6]for i in range(6)]
        target=scan(a)
        pool=set(target)
        if n>14:
            for i in range(64):
                pool.add(tuple(sorted(80+(i+j)%64 for j in range(6))))
            while len(pool)<n:
                pool.add(tuple(sorted(rng.sample(range(80,144),6))))
        run(list(pool),target,n)
    print('nonmaximum pivot 240 with maximum 241, sizes',*sizes)
def check_mixed():
    for k in range(360):
        v=rng.sample(range(1,93),36)
        for j in range(1+k%9):
            v[(k+5*j)%36]=240+j
        a=[v[6*i:6*i+6] for i in range(6)]
        target=scan(a)
        pool=set(target)
        for j in range((k%4)*512+20):
            x=rng.sample(range(93,220),6)
            if k%2 and j%5==1:x[-1]=rng.choice(v)
            pool.add(tuple(sorted(x)))
        run(list(pool),target)
        if k<72:
            invalid=a+list(zip(*a))+[[a[i][i]for i in range(6)],[a[i][(i+1)%6]for i in range(6)]]
            run([tuple(sorted(t))for t in invalid])
    print('mixed positives=360 rejected six-cycles=72')
check_limits()
check_mixed()
