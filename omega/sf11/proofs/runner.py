from pathlib import Path
C=Path('../catalog').read_text().splitlines()
for tag,pats in [('three',{'444','4443'}),('plus',{'443'})]:
    S=[' '.join(l.split()[4:])for l in C if l.split()[0] in pats]
    Path(tag+'.raw').write_text('\n'.join(S)+'\n')
