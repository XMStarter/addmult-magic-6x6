"""Two selected subfamilies of the full catalogue."""
from pathlib import Path
C=Path('../catalog').read_text().splitlines()
two=[]
five=[]
for j,l in enumerate(C,1):
    p,t,e,w,*s=l.split()
    if p in {'43','44'}:
        two.append('11 '+' '.join(s))
    if p.startswith('5'):
        five.append(' '.join(s))
assert len(two)==38 and len(five)==40
Path('two.grids').write_text('\n'.join(two)+'\n')
Path('all40').write_text('\n'.join(five)+'\n')
