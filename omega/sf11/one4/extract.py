from pathlib import Path
C=Path('../catalog').read_text().splitlines()
L=['11 '+' '.join(l.split()[4:])for l in C if l.split()[0]=='4333' and l.split()[2]=='1']
assert len(set(L))==len(L)==2739 and all('_'in l for l in L)
# Stratified parts, in the original order within each part.
for i in range(24):
    Path(f'work/b{i:02d}.raw').write_text('\n'.join(L[i::24])+'\n')
