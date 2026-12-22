"""Independent checks of the bounds for anchor.cpp without floating point."""
from math import isqrt, prod

def smallest(p, q):
    return sorted(p**i*q**j for i in range(36) for j in range(36))[:36]

vals = smallest(2, 3)
assert 76000000**6 < prod(vals[:30])
assert 37916487141**6 < prod(vals) < 37916487142**6
weights = [(h,k,sum(sorted(h*i+k*j for i in range(36) for j in range(36))[:36]))
           for h in range(1,11) for k in range(1,11)]
P0 = min(2**a*3**b for a in range(37) for b in range(37) if
         all(6*(h*a+k*b) >= w for h,k,w in weights))
assert P0 < 2**37
print('Bound from the exponent weights', P0)

primes = [p for p in range(2,2000) if all(p%d != 0 for d in range(2,isqrt(p)+1))]
for Pmin, Pmax, filename, pairs, orders, steps in [
    (37916487141, 10**18, 'results18.log', 13, 4614,
     (3304963,1253,1068,31815,100)),
    (10**18+1, 50000**6//6**6, 'results50k.log', 273, 44555,
     (1447758,861,745,22717,111))
]:
    feasible=[]
    for i,p in enumerate(primes):
        for q in primes[i+1:]:
            if prod(smallest(p,q))>Pmax**6:
                break
            feasible.append((p,q))
        else:
            raise AssertionError("The list of primes is too short")
        if q==primes[i+1]:
            break
    assert len(feasible)==pairs
    assert sum(Pmin<=p**a*q**b<=Pmax for p,q in feasible
               for a in range(Pmax.bit_length())
               for b in range(Pmax.bit_length()))==orders
    with open(filename,encoding='utf-8') as f:
        lines = [line.split() for line in f]
    assert len(lines)==pairs+1
    assert [(int(z[0]),int(z[1])) for z in lines[:-1]]==feasible
    assert lines[-1][-4:]==['pairs',str(pairs),'orders',str(orders)]
    z=lines[-2]
    assert tuple(int(z[z.index(w)+1]) for w in
        ('six','active','potential','anchors','maxlines','overflow','candidates'))==steps+(0,0)
    print(filename, pairs, orders, 'OK')
