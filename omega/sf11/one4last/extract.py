from pathlib import Path
from collections import Counter
if not __debug__:raise RuntimeError('No python -O')
alpha='0123456789A'
raw=[x.split()for x in Path('../catalog').read_text().splitlines()if x.split()[0]=='433333']
assert len(raw)==4693 and all(x[2]=='1' for x in raw)
L=[' '.join(x[4:])for x in raw]
assert len(set(L))==len(L)
for row in L:
    cells=row.split()
    assert len(set(cells))==len(cells)==36 and '_'in cells
    cells=[''if x=='_'else x for x in cells]
    assert all(x==''.join(sorted(x))for x in cells)
    assert Counter(map(len,cells))=={0:1,1:11,2:18,3:5,4:1}
    lines=[cells[6*i:6*i+6]for i in range(6)]+[cells[i::6]for i in range(6)]+[cells[::7],cells[5:31:5]]
    assert all(''.join(sorted(''.join(r)))==alpha for r in lines)
def ids(file):
    q=list(map(int,Path(file).read_text().split()))
    assert q==sorted(set(q))and 1<=min(q)<=max(q)<=len(L)
    return set(q)
three=ids('three.ids')
two=ids('two.ids')
all_ids=set(range(1,len(L)+1))
rest=sorted(all_ids-three-two)
assert not three & two and len(three)==1324 and rest
w=Path('work')
def save(file,ids,prefix=''):
    (w/file).write_text(''.join(prefix+L[j-1]+'\n'for j in ids))
# The control row checks that the ternary test has read all the preceding ones.
save('three',sorted(three)+[rest[0]])
save('two',sorted(two))
(w/'direct.ids').write_text(''.join(str(i)+'\n' for i in rest))
print('Schemes',len(L),'ternary',len(three),'binary',len(two),'direct',len(rest))
for i in range(24):
    save(f'b{i:02d}.raw',rest[i::24],'11 ')
