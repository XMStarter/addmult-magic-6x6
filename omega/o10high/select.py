"""Selection of the profiles with three high cells, at least one of them of degree four."""
import sys
a=[[],[],[]]
for line in sys.stdin:
    k,*cells=line.split()
    assert k=='10' and len(cells)==36 and len({''.join(sorted(c))for c in cells})==36
    h=sorted(len(c) for c in cells if len(c)>2)
    if len(h)==3 and h[-1]==4:
        a[h.count(3)].append(line)
assert list(map(len,a))==[14,459,4188]
for part in a:
    sys.stdout.writelines(part)
