from pathlib import Path
import sys
if not __debug__:
    raise RuntimeError('Assertions required')
grids=Path('grids').read_text().splitlines()
log=Path('order.log').read_text().splitlines()
assert len(log)==len(grids)==11144
todo=[];occ=[]
for i,x in enumerate(log,1):
    g,first,n,cpu,seconds=x.split()
    assert int(g)==i and 0<=int(n)<=int(first)
    occ.append(int(n))
    if int(n)>=3500:todo.append(i)
expected=[grids[i-1]for i in todo]
if not sys.argv[1:]:
    print('\n'.join(expected))
    sys.exit(0)
assert Path('input2').read_text().splitlines()==expected
rows=Path(sys.argv[1]).read_text().splitlines()
assert len(rows)==len(todo)
solved=set()
for k,line in enumerate(rows,1):
    i,reason,remain,full,nodes,lifts,t=line.split()
    assert int(i)==k and int(remain)>=0 and (int(remain)==0)==(int(reason)==-1)
    if int(reason)==-1:solved.add(todo[k-1])
with open('status','w')as f:
    for i,n in enumerate(occ,1):print(i,n,int(i in solved),file=f)
dropped=sum(occ[i-1]for i in solved)
print(f"grids={len(occ)} orders={sum(occ)} tested={len(todo)} excluded={len(solved)} dropped={dropped} remaining={sum(occ)-dropped}")
