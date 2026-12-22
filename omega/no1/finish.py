"""Completion of the list of certificates."""
from repair import *
from pathlib import Path
import itertools
grids=[parse(l) for l in open('input')]
orders=Path('orders').read_text().splitlines()
proof=Path('fastproof').read_text().splitlines()
assert len(proof)==len(orders)==184174
cache={int(l.split()[0]):json.loads(l.split()[1])for l in open('sproof')}
for row,entry in zip(open('nosplit'),open('liftproof'),strict=True):
    p=int(row.split()[0])
    if entry.strip()!='null':cache[p]=json.loads(entry)
for l in open('deep.out'):
    p,c=l.split()
    cache[int(p)]=json.loads(c)
if Path('extra').exists():
    for line in open('extra'):
        i,v=line.split()
        cache[int(i)]=json.loads(v)
prev=None
counts=Counter()
last=0
with open('extra','a') as extra,open('proof','w') as stream:
    for p,(l,s) in enumerate(zip(orders,proof),1):
        i,k,*order=map(int,l.split())
        data=grids[i-1]
        if s=='null':
            cert=cache.get(p)
            if not cert:
                if i==last and prev:
                    try:
                        verify(data,order,prev)
                        cert=prev
                    except AssertionError:pass
                if not cert:cert=solve(data,order)
                if not cert:cert=repair(data,order)
                if cert:
                    verify(data,order,cert)
                    print(p,json.dumps(cert,separators=(',',':')),file=extra,flush=True)
                    prev=cert
                    last=i
                else:print('open',p,i,flush=True)
            s=json.dumps(cert,separators=(',',':'))
            counts[len(cert or [])]+=1
        else:counts['initial']+=1
        print(s,file=stream)
        if p%1000==0 or p in (102,4270,len(proof)):
            print(p,i,counts,time.process_time(),flush=True)
