"""Two crossing lines through 8 for P=2^A 3^B, A=5 or 6."""
from itertools import product, combinations

def patterns(R):
    # Index i stands for 2^i 3^b. +1 puts it into the row, -1 into the column.
    target = (0, 0)
    def visit(a, b, carry, word):
        if a == b == target and not carry:
            yield word
            return
        i,h = a
        u,k = b
        if h<0 or k<0 or h>R*i or k>R*u:
            return
        # (number of cells not taken yet, sum of the exponents of 2)
        options = [range(-int(t<=k),1+int(t<=h)) for t in range(R+1)]
        for col in product(*options):
            if not any(col) and not carry:
                continue
            c = carry + sum(n*(2**t) for t,n in enumerate(col))
            if c%3:
                continue
            x = [t for t,n in enumerate(col) if n>0]
            y = [t for t,n in enumerate(col) if n<0]
            if len(x)>i or len(y)>u:
                continue
            yield from visit((i-len(x),h-sum(x)),(u-len(y),k-sum(y)),c//3,word+(col,))
    start=tuple(1 if t==2 else -1 if t==0 else 0 for t in range(R+1))
    yield from visit((4,R-2),(4,R),1,(start,))

def gaps(word):
    # The powers of 3 are summed with sign. An extra gap before b
    # increases the difference of the sums by the signed number of remaining cells.
    delta = sum(b*sum(col) for b,col in enumerate(word))
    moves={}
    carry=0
    for b,col in enumerate(word):
        if b and carry==0:
            moves[b] = sum(map(sum,word[b:]))
        w = carry+sum(n*2**t for t,n in enumerate(col))
        assert w%3==0
        carry=w//3
    assert carry==0
    return delta,moves

for A in (5,6):
    raw=list(patterns(A-3))
    keep=[]
    for word in raw:
        delta, moves=gaps(word)
        if delta==0 or any(delta*m<0 for m in moves.values()):
            keep.append((word,delta,moves))
    print('A',A,'patterns',len(raw),'survivors',len(keep))
    if A==5:
        assert not keep
    else:
        expected=((-1,0,1,0),(-1,0,0,0),(1,1,0,0),(0,0,-1,0),
                  (1,0,0,0),(-1,-1,0,0),(1,0,0,0))
        assert keep==[(expected,0,{2:1,5:-1})]
for d in (2,3):
    x=3**d
    y=3*x*x
    skip={8,4,x,2*x,9*x,3*y,1,3,12*x,y,2*y,2}
    S=12+12*x+3*y
    B=5*d+4
    choices=[(2**a*3**b,a,b) for a in range(4) for b in range(1,2*d+3)
             if 2**a*3**b < S-6 and 2**a*3**b not in skip]
    assert not any(tuple(map(sum,zip(*quad)))==(S-6,3,B)
                   for quad in combinations(choices,4))
    print('d',d,'OK')
