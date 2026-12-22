"""Check of all 14 multisets and labels for every representative."""
from collections import Counter
if not __debug__:
    raise RuntimeError("Run without -O")
from functools import lru_cache

alpha="0123456789A"
@lru_cache(None)
def label(s):
    if s=='_':
        return 0
    assert ''.join(sorted(set(s)))==s
    return sum(8**alpha.index(c) for c in s)

def verify():
    target=label(alpha)
    n=allcount=0
    seen=set()
    with open('catalog') as f:
        for record in f:
            profile,typ,empty,orbit,*S=record.split()
            assert len(set(S))==len(S)==36
            assert ''.join(sorted((str(len(s)) for s in S if len(s)>2),reverse=True))==profile.replace('-','')
            assert int(empty)==S.count('_')
            assert 192%int(orbit)==0
            values=tuple(map(label,S))
            assert values not in seen
            seen.add(values)
            for i in range(6):
                assert sum(values[6*i:6*i+6])==sum(values[i::6])==target
            assert sum(values[::7])==sum(values[5:31:5])==target
            n+=1
            allcount+=int(orbit)
    assert (n,allcount)==(61931,11877792)
    print(n,allcount,'OK')
if __name__=='__main__':verify()
