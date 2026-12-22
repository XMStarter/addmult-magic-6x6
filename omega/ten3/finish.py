from repair import *
from pathlib import Path
from itertools import zip_longest
grids=[parse(l) for l in open('input')]
orders=Path('orders').read_text().splitlines()
proof=Path('fastproof').read_text().splitlines()
assert len(proof)==len(orders)==102232
additional=Path('extra')
done={}
if additional.exists():
    for line in additional.read_text().splitlines():
        p,c=line.split();done[int(p)]=c
counts=Counter()
with additional.open('a') as f, open('proof','w') as stream:
    for p,(order,s) in enumerate(zip(orders,proof,strict=True),1):
        i,k,*o=map(int,order.split())
        data=grids[i-1]
        assert k==10 and 1<=i<=len(grids)
        if p in done:s=done[p]
        if s=='null':
            cert=solve(data,o)
            if not cert:cert=repair(data,o)
            if cert:
                verify(data,o,cert)
                s=json.dumps(cert,separators=(',',':'))
                print(p,s,file=f,flush=True)
            else:
                print('open',p,i,flush=True)
        else:
            cert=json.loads(s)
            verify(data,o,cert)
        counts[len(cert or [])]+=1
        print(s,file=stream)
        if p%1000==0:print(p,counts,time.process_time(),flush=True)
print(len(grids),len(orders),counts,time.process_time())
