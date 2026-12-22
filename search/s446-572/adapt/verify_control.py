"""Independent exact check of the reconstructed control grid."""
from math import prod
from pathlib import Path
def lines(a):
    assert len(a)==6 and all(len(r)==6 for r in a)
    assert min(sum(a,[]))>0 and len(set(sum(a,[])))==36
    return a+list(zip(*a))+[[a[i][i]for i in range(6)],[a[i][5-i]for i in range(6)]]
def read(rows):
    return [list(map(int,r.split()))for r in rows]
source=lines(read(Path('example15311.txt').read_text().splitlines()))
log=Path('test.log').read_text().splitlines()
assert log[-14].startswith('CONTROL lead=260 n=15 ')
assert log[-7].startswith('CONTROL lead=320 n=14 ')
for start in (-14,-7):
    out=lines(read(log[start+1:][:6]))
    assert {tuple(sorted(v)) for v in out}=={tuple(sorted(v)) for v in source}
    assert all(prod(v)==158505984000 for v in out)
    assert [sum(v) for v in out[:12]]==[632]*12
    assert sorted(sum(v) for v in out[12:])==[488,632]
    print('control source=15311',log[start].split()[1],'distinct=36 sums=13/14 products=14/14 conditions=27/28')
