"""Integrity checks and extraction of schemes not excluded by the 2-adic proof."""
from collections import Counter
import sys
from pathlib import Path

def matches(s):
    words=s.strip().split()
    if len(words)==40:words=words[4:]
    return len(words)==36 and words.count('_')==1 and Counter(map(len,words))=={1:12,2:17,3:7}
def choose(path):
    out=[]
    with open(path)as fd:
        for i,s in enumerate(fd,1):
            if matches(s):out.append((i,' '.join(s.split()[-36:])))
    return out

if not __debug__:
    raise RuntimeError('Python -O disables assertions')
data=Path('input').read_text().splitlines()
assert len(data)==7402 and len(set(data))==len(data)
for s in data:
    assert matches(s)
    cells=s.split()
    assert len(set(''.join(sorted(x))for x in cells))==36
    lines=[cells[6*i:6*i+6]for i in range(6)]+[cells[i::6]for i in range(6)]+[cells[::7],cells[5:31:5]]
    assert all(''.join(sorted(''.join(line).replace('_','')))=='0123456789A'for line in lines)
if len(sys.argv)>2:
    source=choose(sys.argv[2])
    assert [s for _,s in source]==data
    print('Source verified',sys.argv[2])
if len(sys.argv)>1:
    rows=Path(sys.argv[1]).read_text().splitlines()
    assert len(rows)==len(data)
    valid=set()
    counts=Counter()
    for i,line in enumerate(rows,1):
        a,b,c,d,e,f,g=line.split()
        assert int(a)==i and (int(b)==-1)==(int(c)==0)
        counts[int(b)]+=1
        if int(b)==-1:valid.add(i)
    print('Excluded',len(valid),'unresolved',len(rows)-len(valid),'counts',counts)
    if Path('excluded.ids').exists():
        expected={int(x)for x in Path('excluded.ids').read_text().split()}
        missing=expected-valid
        assert not missing,sorted(missing)
        print('All claimed exclusions reproduced')
    if len(sys.argv)>3:
        target=Path(sys.argv[3])
        target.write_text(''.join(s+'\n'for i,s in enumerate(data,1)if i not in valid))
