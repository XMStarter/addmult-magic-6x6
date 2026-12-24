"""Structure of the 7x7 additive-multiplicative magic square of Sebastien Miquel (2016, published on multimagie.com):
the 16 lines, the exponents of the primes and the broken diagonals modulo 7."""
import itertools, math
from collections import Counter
M = [[126,66,50,90,48,1,84],
     [20,70,16,54,189,110,6],
     [100,2,22,98,36,72,135],
     [96,60,81,4,10,49,165],
     [3,63,30,176,120,45,28],
     [99,180,14,25,7,108,32],
     [21,24,252,18,55,80,15]]
n=7
S=465; P=150885504000
def lines(M):
    n=len(M)
    L=[[(r,c) for c in range(n)] for r in range(n)]+[[(r,c) for r in range(n)] for c in range(n)]
    L.append([(i,i) for i in range(n)]); L.append([(i,n-1-i) for i in range(n)])
    return L
ok=True
for ln in lines(M):
    s=sum(M[r][c] for r,c in ln); p=math.prod(M[r][c] for r,c in ln)
    if s!=S or p!=P: ok=False
print("verify 16 lines:",ok, "distinct:",len({x for row in M for x in row})==49)
primes=[2,3,5,7,11]
def v(x,p):
    k=0
    while x%p==0: x//=p;k+=1
    return k
for p in primes:
    print("E_%d (line sum %d):"%(p,v(P,p)))
    for r in range(n): print("  "," ".join(str(v(M[r][c],p)) for c in range(n)))
# affine (broken-diagonal) classes: lines c = s*r + b mod 7
print("\nProducts/sums along affine lines c = s*r+b (mod 7):")
for s in range(1,7):
    prods=[math.prod(M[r][(s*r+b)%7] for r in range(7)) for b in range(7)]
    sums=[sum(M[r][(s*r+b)%7] for r in range(7)) for b in range(7)]
    print(" slope",s,"prod==P:",[int(x==P) for x in prods],"sum==S:",[int(x==S) for x in sums], "sums",sums)
# per-prime: for each slope, exponent sums along affine lines
for p in primes:
    for s in range(1,7):
        es=[sum(v(M[r][(s*r+b)%7],p) for r in range(7)) for b in range(7)]
        if len(set(es))==1: print(" prime",p,"slope",s,"exponent sums all equal",es[0])
