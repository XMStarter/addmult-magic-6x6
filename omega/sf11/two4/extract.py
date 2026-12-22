from pathlib import Path
C=Path('../catalog').read_text().splitlines()
for tag,n in [('4433',444),('44333',760)]:
    L=['11 '+' '.join(l.split()[4:])for l in C if l.split()[0]==tag]
    assert len(set(L))==len(L)==n and all('_'in l for l in L)
    Path(tag+'.raw').write_text('\n'.join(L)+'\n')
