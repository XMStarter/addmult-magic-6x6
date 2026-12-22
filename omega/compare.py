"""Cross-check placements up to the row/column and two-diagonal symmetries."""
from collections import Counter
import sys
def key(s):
    k,*g=map(int,s.split())
    assert sorted(g)==list(range(36))
    def batch(rows):
        return tuple(sorted(tuple(sorted(r)) for r in rows))
    return k,tuple(sorted([batch([g[j:j+6]for j in range(0,36,6)]),batch([g[j::6] for j in range(6)])])),batch([g[::7],g[5:31:5]])
peak=[0]+[max(map(len,s.split())) for s in open('boards2')]
P=Counter(map(key,open('independent/solutions')))
print('placements',sum(P.values()),len(P),'sets',len(set(k[0]for k in P)))
for h in [5,4,3]:
    f='log'+str(h)
    log=open(f).read().splitlines() if h!=3 else ['partial']
    if h==3 and not log[-1].startswith('CPU='):
        Q=Counter(map(key,open('sample3')))
        A={k:v for k,v in P.items()if k[0]<=3000 and peak[k[0]]==3}
        steps=[k for k in range(1,3001)if peak[k]==3]
        Check=[line.split() for line in open('samplelog3')]
        assert steps==[int(row[0])for row in Check]
        assert sum(int(row[4])for row in Check)==sum(Q.values())
        assert Q.keys()==A.keys() and all(v==1 for v in Q.values())
        print('peak 3 through ID 3000',len(steps),'sets',len(Q),'layouts')
        continue
    if not log[-1].startswith('CPU='):
        print('incomplete',h)
        continue
    ids=[k for k in range(1,len(peak))if min(5,peak[k])==h]
    assert [int(line.split()[0])for line in log[:-1]]==ids
    Q=Counter(map(key,open('multi'+str(h))))
    assert all(v==1 for v in Q.values())
    A={k:v for k,v in P.items()if min(5,peak[k[0]])==h}
    print('peak',h,'inputs',len(ids),'two algorithms',len(A),len(Q),'raw',sum(A.values()),len(Q.keys()-A.keys()),len(A.keys()-Q.keys()))
    assert Q.keys()==A.keys()
