def parse(l):
    n,*s=l.split()
    assert n=='11'
    y=[tuple(int(a,11) for a in t if a!='_')for t in s]
    assert len(set(y))==len(y)==36 and all(tuple(sorted(t))==t for t in y)
    high=[t for t in y if len(t)>=3]
    assert max(map(len,high))<=5
    lines=[y[6*i:6*i+6] for i in range(6)]+[y[i::6] for i in range(6)]+[y[::7],y[5:31:5]]
    for r in lines:
        assert sorted(sum((list(g) for g in r),[]))==list(range(11))
    return 11,lines,high
