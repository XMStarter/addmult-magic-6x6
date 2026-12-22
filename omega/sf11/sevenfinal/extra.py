from check import parse,profile,verify
import json
from pathlib import Path
orders=Path('left').read_text().splitlines()
rows=Path('extra').read_text().splitlines()
proof={}
for raw in rows:
    num,enc=raw.split()
    i=int(num)
    assert 1<=i<=len(orders) and i not in proof
    proof[i]=json.loads(enc)
needed={int(orders[i-1].split()[0])-1 for i in proof}
grids=[]
for i,row in enumerate(open('grids')):
    grid=parse(row)
    grids.append(grid if i in needed else None)
assert len(grids)=={4:4573,5:14330,7:2494}[len(profile)]
for i,z in proof.items():
    n,*o=map(int,orders[i-1].split())
    assert 1<=n<=len(grids)
    verify(grids[n-1],o,z)
print(f'grids={len(grids)} orders={len(orders)} extra={len(proof)} verified={len(proof)}')
