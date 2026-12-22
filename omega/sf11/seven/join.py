"""Combine independently reproduced catalog and mod-3 survivors with a complete log."""
from pathlib import Path
import sys
if not __debug__:
    raise RuntimeError('Python -O disables assertions')
if len(sys.argv)!=4:
    raise SystemExit('python3 -B join.py LOG GRIDS LEFT3')
log,grids,left3=map(Path,sys.argv[1:])
inputs=Path('input').read_text().splitlines()
positions=[int(x)for x in Path('catalog.ids').read_text().split()]
data=grids.read_text().splitlines()
assert len(data)==61931
assert len(inputs)==len(positions)==7402 and positions==sorted(set(positions)) and 1<=positions[0]<=positions[-1]<=len(data)
assert inputs==[' '.join(data[k-1].split()[-36:])for k in positions]
old=[int(x)for x in left3.read_text().split()]
assert old==sorted(set(old)) and 1<=old[0]<=old[-1]<=len(data)
left=set(old)
survive=[]
rows=log.read_text().splitlines()
assert len(rows)==7402
both=[]
for i,(k,row) in enumerate(zip(positions,rows),1):
    a,b,c,d,e,f,g=row.split()
    assert int(a)==i and (int(b)==-1)==(int(c)==0)
    if k in left:
        survive.append(i)
        if int(b)!=-1:
            both.append(i)
Path('joint.ids').write_text(''.join(f'{i}\n' for i in both))
Path('joint.rows').write_text(''.join(inputs[i-1]+'\n'for i in both))
print('After mod 3',len(survive),'further excluded',len(survive)-len(both),'left',len(both))
