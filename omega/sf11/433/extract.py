import sys
n=0
for l in sys.stdin:
    t,_,_,_,*cells=l.split()
    if t!='433':continue
    assert len(cells)==36 and sorted(len(c) for c in cells if len(c)>2)==[3,3,4]
    print(*cells)
    n+=1
assert n==368
