from collections import Counter
import sys
cnt=Counter()
for line in sys.stdin:
    d,*cells=line.split()
    assert d=='10' and len(cells)==36 and len({''.join(sorted(c))for c in cells})==36
    pr=tuple(sorted(len(x)for x in cells if len(x)>2))
    if pr in ((3,4),(4,4)):
        cnt[pr]+=1;print(line.rstrip())
print(cnt,file=sys.stderr)
