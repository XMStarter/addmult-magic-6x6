from random import Random
from collections import Counter
import os,sys
f=open(sys.argv[1],'rb')
n=os.fstat(f.fileno()).st_size
r=Random(433)
cnt=Counter()
chosen=set()
with open('sample.ids','w') as ids:
 while len(chosen)<256:
    i=r.randrange(n)
    if i>=n or i in chosen:continue
    f.seek(i);f.readline();i=f.tell();
    if i>=n or i in chosen:continue
    s=f.readline().decode()
    m,*cells=s.split()
    assert m=='10'and len(cells)==36 and s[-1]=='\n'
    t=tuple(sorted(len(x)for x in cells if len(x)>2))
    if '_'not in cells or len(t)<4 or max(t)>4:continue
    cnt[t]+=1
    chosen.add(i)
    print(i,file=ids)
    print(s,end='')
print(cnt,file=sys.stderr)
