"""Full check of the printed arrangements in unbounded integers."""
from collections import Counter
from functools import lru_cache

if not __debug__:
    raise RuntimeError("Run without -O")

@lru_cache(None)
def label(s):
    if s=='-':
        return 0
    return sum(256**'ab1234567'.index(c) for c in s)

def validate(path='grids'):
    goal=label('aabb1234567')
    hist=Counter()
    for i,row in enumerate(open(path),1):
        strings=row.split()
        cells=list(map(label,strings))
        assert len(cells)==len(set(cells))==36
        hist[max(map(len,strings))]+=1
        for j in range(6):
            assert sum(cells[6*j:6*j+6])==sum(cells[j::6])==goal
        assert sum(cells[::7])==sum(cells[5:31:5])==goal
    print('OK',i,hist)

if __name__=='__main__':
    validate()
