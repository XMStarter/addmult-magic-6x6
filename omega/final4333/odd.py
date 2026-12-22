"""Two certificates for order 1999 if no common one could be found."""
from seek import *
out=sys.argv[1]
i=1998
known={int(l.split()[0])for l in open(out)}
if i+1 not in known:
    proof=['odd']
    for L,b in [(9,tuple(range(21,1,-2))),(10,tuple(range(23,3,-2)))]:
        for d in [2,3,4]:
            z=solve(i,L,b,degree=d,modes=(1,0,2))
            if z:
                proof.append(z)
                break
        else:raise ValueError((L,b))
    with open(out,'a')as f:
        print(i+1,json.dumps(proof,separators=(',',':')),file=f)
