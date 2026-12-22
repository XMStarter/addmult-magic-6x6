"""Check of the complete assignments by an independent count of multiplicities."""
from collections import Counter
import sys
if not __debug__:
    raise RuntimeError("Run without -O")
goal=Counter('aaa12345678')
hist=Counter()
data=set()
for k,line in enumerate(open('grids'),1):
    S=line.split()
    assert len(S)==36
    cells=[tuple(sorted(s.strip('-'))) for s in S]
    assert len(set(cells))==36
    assert tuple(cells) not in data
    data.add(tuple(cells))
    Q=[cells[t:t+6] for t in range(0,36,6)]+[cells[j::6] for j in range(6)]+[cells[::7],cells[5:31:5]]
    for q in Q:
        assert Counter(u for x in q for u in x)==goal
    hist[max(map(len,cells))]+=1
print('OK',k,hist)
