from collections import Counter
import sys
n=Counter()
f={}
for line in open('../ten/grids'):
    k,*c=line.split()
    if '_'not in c:continue
    h=''.join(sorted((str(len(s))for s in c if len(s)>2),reverse=True))
    if len(h)<4 or '5'in h:continue
    if h not in f:f[h]=open('g'+h,'w')
    f[h].write(line)
    n[h]+=1
print(n,sum(n.values()))
