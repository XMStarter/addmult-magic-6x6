from checkextra import readextra,check
from quartic import hi
from subdivide import search
from verify import parse
from pathlib import Path
import time, json
grids=[parse(l)for l in open('input')]
lines=Path('orders').read_text().splitlines()
known=readextra()
for x in open('progress.log'):
    if not x.startswith('open '):continue
    p,i=map(int,x.split()[1:])
    if p in known:continue
    j,k,*o=map(int,lines[p-1].split())
    assert i==j and k==10 and sorted(o)==list(range(10))
    for name,f in [('quart',hi),('split',search)]:
        out=f(grids[i-1],o)
        if out:
            check(grids[i-1],o,name,out)
            with open(name,'a')as w:
                print(p,json.dumps(out,separators=(',',':')),file=w)
            print(p,i,name,'ok',time.process_time(),flush=True)
            break
    else:print(p,i,'open',time.process_time(),flush=True)
