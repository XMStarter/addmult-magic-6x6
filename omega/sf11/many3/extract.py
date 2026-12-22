from pathlib import Path
import sys
k=sys.argv[1]
n={'3333':4573,'33333':14330}[k]
rows=[]
for raw in Path(sys.argv[2]).read_text().splitlines():
    p,itype,unit,orbit,*cells=raw.split()
    if unit!='1' or p!=k:continue
    assert len(cells)==36 and len(set(cells))==36 and '_' in cells
    rows.append("11 "+" ".join(cells))
assert len(rows)==len(set(rows))==n
print('\n'.join(rows))
