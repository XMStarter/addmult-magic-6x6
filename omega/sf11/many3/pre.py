from pathlib import Path
import sys
a=Path(sys.argv[1])
b=Path(sys.argv[2])
from hashlib import sha256
if not __debug__:raise RuntimeError('Assertions required')
assert sha256(a.read_bytes()).hexdigest()=='2651c80d28ac1993e3e17e726d946dc66c849e6683722c14b471d052536c9261'
assert sha256((b/'left3').read_bytes()).hexdigest()=='c63c96e6ae809f659cbfa6af764ea96926104c064bd87a21b21fe103e34bb9bf'
if (b/'catalog').is_file():assert a.read_bytes()==(b/'catalog').read_bytes()
ids=[int(l) for l in (b/'left3').read_text().splitlines()]
assert ids==sorted(set(ids)) and len(ids)==46851 and min(ids)>=1 and max(ids)<=61931
ids=set(ids)
rows=[]
for i,l in enumerate(a.read_text().splitlines(),1):
    p,t,unit,orbit,*words=l.split()
    if p=='33333' and unit=='1' and i in ids:
        assert len(words)==len(set(words))==36 and '_' in words
        rows.append('11 '+' '.join(words))
assert i==61931 and len(rows)==len(set(rows))==11144
print('\n'.join(rows))
