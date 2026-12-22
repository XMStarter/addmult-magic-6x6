from itertools import combinations as pairs
from collections import defaultdict, Counter
from math import gcd
from pathlib import Path
import sys, time
n = 10
L = [list(range(i * 6, i * 6 + 6)) for i in range(6)] + [list(range(j, 36, 6)) for j in range(6)] + [list(range(0, 36, 7)), list(range(5, 31, 5))]
F = list(range(n))
KEY = [85905, 90614, 128445, 137272, 138340, 139609]

def rows(s):
    C = [list(map(int, k.strip('_'))) for k in s.split()[1:]]
    W = []
    for l in L:
        q = Counter()
        for k in l:
            for i in [2, 3]:
                for a in pairs(C[k], i):
                    m = tuple(a)
                    q[m] += 1
        W.append(q)
    out = []
    for v in W[1:11] + W[12:]:
        v.subtract(W[0])
        out.append({k: i for k, i in v.items() if i})
    return out

def mul(A, w):
    return {tuple(sorted(m + w)): t for m, t in A.items()}

def val(t):
    return (t & -t).bit_length() - 1

def cancel(A, B, p):
    if p not in A:
        return A
    a = B[p]
    b = A[p]
    k = gcd(a, b)
    a //= k
    b //= k
    d = {m: t * a for m, t in A.items()}
    for m, t in B.items():
        u = d.get(m, 0) - b * t
        if u:
            d[m] = u
        elif m in d:
            del d[m]
    k = gcd(*d.values())
    if k > 1:
        d = {m: t // k for m, t in d.items()}
    return d

def pivot(rows, w, c=1):
    R = {}
    for v in rows:
        a = v
        for p, b in R.items():
            if p in a:
                a = cancel(a, b, p)
        if a:
            p = min(a, key=lambda m: (w[m] + c * val(a[m]), m))
            R[p] = a
    for p, a in reversed(list(R.items())):
        for q, b in R.items():
            if q == p:
                break
            if p in b:
                R[q] = cancel(b, a, p)
    return R
