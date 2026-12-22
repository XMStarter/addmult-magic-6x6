from collections import Counter
import sys
a='0123456789A'
n=int(sys.argv[1]) if len(sys.argv)>1 else 11
C=Counter()
for l in sys.stdin:
    prof,t,z,c,*g=l.split()
    assert len(g)==36 and len(set(''.join(sorted(x)) for x in g))==36
    assert all(len(x)<=5 for x in g)
    lines=[g[6*i:6*i+6] for i in range(6)]+[g[i::6]for i in range(6)]+[g[::7],g[5:31:5]]
    assert all(sorted(''.join(b).replace('_',''))==sorted(a[:n]+a[n-1]*(11-n))for b in lines)
    assert str(int('_'in g))==z
    assert (''.join(sorted((str(len(x))for x in g if len(x)>=3),reverse=True))or'-')==prof
    C[prof]+=1
    print(' '.join(g))
print(C,sum(C.values()),file=sys.stderr)
