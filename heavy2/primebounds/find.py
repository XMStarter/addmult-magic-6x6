"""Search for integer certificates with lower bounds on the primes."""
from verify import BASE, HERE, PRIMES, parse, verify
from solve import mapper, raw
import json
import numpy as np
from scipy.optimize import linprog
from scipy.sparse import csr_matrix


def make(data, order):
    Q, T, triples = raw(data)
    a, b = np.triu_indices(11)
    Q = Q[:, order][:, :, order].cumsum(1).cumsum(2)[:, a, b]
    Q[:, a == b] //= 2
    A = np.hstack([Q, T])
    extra = []
    for t, triple in enumerate(triples):
        i, j, k = sorted(order.index(x) for x in triple)
        for u, v, w in [(i, j, k), (j, k, i), (i, k, j)]:
            r = np.zeros(68, dtype=int)
            r[:66] = -(np.int64((a>=u)&(b>=v))+np.int64((a>=v)&(b>=u))) * (PRIMES[10-w]-1)
            r[:66][a==b] //= 2
            r[66+t] = 1
            extra.append(r)
    return np.vstack([A[1:] - A[0], -np.asarray(extra)]).T


def find(D, deg):
    if deg == 2:
        W = D
    else:
        M, index = mapper(11, deg)
        l = len(index)
        W = np.zeros((len(M), l, D.shape[1]), dtype=np.int64)
        W[index, np.arange(l)[:, None]] = D
        W = W.reshape(len(M), -1)
    W = W[np.any(W, axis=1)]
    n = W.shape[1]
    bounds = ([(None, None)]*13 + [(0, None)]*6) * (n//19)
    r = linprog(np.zeros(n), A_ub=csr_matrix(-W.astype(float)), b_ub=-np.ones(len(W)),
                bounds=bounds, method='highs', options={'threads':1})
    if r.success:
        for scale in range(1,1001):
            z = np.rint(r.x*scale).astype(np.int64)
            if min(W@z) >= 0 and max(W@z) > 0:
                return [[-sum(map(int,z[j:j+13])), *map(int,z[j:j+19])] for j in range(0,n,19)]


if __name__ == '__main__':
    grids = (BASE/'g11').read_text().splitlines()
    orders = (BASE/'p11').read_text().splitlines()
    for pos in [83949,104999,112749]:
        i, *order = map(int, orders[pos-1].split())
        data = parse(grids[i-1])
        D = make(data, order)
        cert = find(D, 2) or find(D, 3)
        count = verify(data, order, cert)
        print(pos,i,count)
        (HERE/(str(pos)+'.generated')).write_text(json.dumps(cert))
