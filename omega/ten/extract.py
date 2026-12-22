from collections import Counter
import sys
stats=Counter()
lines=[list(range(i*6,i*6+6)) for i in range(6)]+[list(range(i,36,6))for i in range(6)]+[list(range(0,36,7)),list(range(5,31,5))]
with open('peak','w') as high, open('h3','w') as h3:
 for j,l in enumerate(open('grids'),1):
    dim,*cells=l.split()
    assert dim=='10' and len(cells)==36 and len(set(cells))==36
    cells=[c.replace('_','')for c in cells]
    assert all(''.join(sorted(''.join(cells[i] for i in line)))=='01234567899' for line in lines)
    h=sum(max(0,len(c)-2)for c in cells)
    k=sum(len(c)>2 for c in cells)
    p=max(map(len,cells))
    assert p<=5
    stats[h,k,p]+=1
    if p==5:high.write(l)
    if h==3:h3.write(l)
for s in sorted(stats):print(*s,stats[s])
print('all',sum(stats.values()))
