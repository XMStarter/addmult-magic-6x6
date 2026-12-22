"""Subfamilies without the number 1 from the full catalogue."""
from pathlib import Path
C=Path('../catalog').read_text().splitlines()
for tag,n in [('4333',19),('3333',372),('33333',259)]:
    L=['11 '+' '.join(l.split()[4:])for l in C if l.split()[0]==tag and l.split()[2]=='0']
    assert len(set(L))==len(L)==n and all('_'not in l for l in L)
    Path(tag+'.raw').write_text('\n'.join(L)+'\n')
