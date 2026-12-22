"""Check of the records passed on unchanged by affinecheck."""
from check import parse,profile,verify
import json
from pathlib import Path
ids=set()
for raw in open('extra'):
    key,enc=raw.split()
    i=int(key)
    assert i>=1 and i not in ids
    ids.add(i)
orders={};count=0
for i,raw in enumerate(open('left'),1):
    count=i
    if i in ids:orders[i]=tuple(map(int,raw.split()))
assert set(orders)==ids
needed={r[0]-1 for r in orders.values()}
grids=[]
for i,row in enumerate(open('grids')):
    grid=parse(row)
    grids.append(grid if i in needed else None)
assert len(grids)=={4:4573,5:11144}[len(profile)]
for raw in open('extra'):
    key,enc=raw.split()
    num=int(key)
    ids.remove(num)
    n,*o=orders[num]
    assert 1<=n<=len(grids)
    verify(grids[n-1],o,json.loads(enc))
assert not ids
print(f'grids={len(grids)} orders={count} extra={len(orders)} verified={len(orders)}')
