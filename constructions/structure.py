#!/usr/bin/env python3
"""Structure of given squares: python3 structure.py squares.txt

Every line of the input is  name:n:numbers separated by commas  (n*n numbers row by row). Reported for every square:
  1. the 2n+2 lines (sum and product), distinctness, factorisation of P;
  2. how many divisors of P not exceeding the largest entry are used;
  3. whether the set of entries is a multiplication table A x B, rectangular ones |A||B| = n^2 included;
  4. symmetries of the arrangement (centre, reflections, transposition);
  5. for every prime p with exponent 1 in P: whether the multiples of p lie on a line c = s*r + t (mod n);
  6. whether the row segments of length m have equal sums and products, for every divisor m of n;
  7. for even n: whether the four quarters are additive-multiplicative magic squares themselves.
"""
import sys
from math import prod
from collections import Counter

sys.setrecursionlimit(100000)


def load(path):
    out = {}
    for line in open(path, encoding="ascii"):
        line = line.strip()
        if not line or line.startswith("#"):
            continue
        name, n, nums = line.split(":")
        n = int(n)
        v = [int(x) for x in nums.split(",")]
        assert len(v) == n * n, (name, len(v))
        out[name] = [v[i * n:(i + 1) * n] for i in range(n)]
    return out


def factor(x):
    f, d = {}, 2
    while d * d <= x:
        while x % d == 0:
            f[d] = f.get(d, 0) + 1
            x //= d
        d += 1
    if x > 1:
        f[x] = f.get(x, 0) + 1
    return f


def fmt(f):
    return "·".join(f"{p}^{e}" if e > 1 else f"{p}" for p, e in sorted(f.items()))


def lines_of(A):
    n = len(A)
    L = [list(r) for r in A] + [[A[r][c] for r in range(n)] for c in range(n)]
    L.append([A[i][i] for i in range(n)])
    L.append([A[i][n - 1 - i] for i in range(n)])
    return L


def any_table(cells):
    """Complete search for {entries} = {a*b : a in A, b in B} with |A|, |B| >= 2 and all products distinct.

    The entries are divided by the smallest one, x0; if some entry is not divisible by x0, "skip" is returned and
    rect_table is used instead. After the division 1 lies in A and in B, and the next entry in increasing order
    either is a product already or is a new element of A or of B.
    Returns (A, B) or None, and the number of nodes."""
    x0 = min(cells)
    if any(v % x0 for v in cells):
        return "skip", 0
    V = sorted(v // x0 for v in cells)
    VS, N, nodes = set(V), len(V), [0]

    def rec(i, A, B, prods):
        nodes[0] += 1
        while i < N and V[i] in prods:
            i += 1
        if i == N:
            return (A, B) if len(A) >= 2 and len(B) >= 2 else None
        v = V[i]
        for side in (0, 1):
            if side == 1 and len(A) == 1 and len(B) == 1:
                continue                      # symmetry: the first new entry goes to A
            X, Y = (A, B) if side == 0 else (B, A)
            if (len(X) + 1) * len(Y) > N:
                continue
            new = [v * y for y in Y]
            if len(set(new)) != len(new) or any(p not in VS or p in prods for p in new):
                continue
            r = rec(i, A + [v], B, prods | set(new)) if side == 0 else rec(i, A, B + [v], prods | set(new))
            if r:
                return r
        return None

    return rec(1, [1], [1], {1}), nodes[0]


def rect_table(cells, k, n2, limit=500000):
    """Tables k x n^2/k without divisibility by the smallest entry x0: entries = {u*w/x0}."""
    V = sorted(cells); VS = set(V); x0 = V[0]; m = n2 // k
    N = {u: {w for w in V if (u * w) % x0 == 0 and (u * w) // x0 in VS} for u in V}
    cand = [u for u in V if len(N[u]) >= m]
    steps, sols = [0], []

    def rec(U, W, start):
        if steps[0] > limit or sols:
            return
        steps[0] += 1
        if len(U) == k:
            if len(W) == m and {u * w // x0 for u in U for w in W} == VS:
                sols.append((list(U), sorted(W)))
            return
        for i in range(start, len(cand)):
            W2 = W & N[cand[i]]
            if len(W2) < m:
                continue
            U.append(cand[i]); rec(U, W2, i + 1); U.pop()
            if sols:
                return

    rec([x0], set(N[x0]), 1)
    return (sols[0] if sols else None), steps[0] > limit


def report(name, A):
    n = len(A)
    v = [x for r in A for x in r]
    L = lines_of(A)
    S, P = sum(L[0]), prod(L[0])
    fP = factor(P)
    okS = sum(1 for l in L if sum(l) == S)
    okP = sum(1 for l in L if prod(l) == P)
    mx = max(v)
    divs = sum(1 for d in range(1, mx + 1) if P % d == 0)
    print(f"== {name}: n={n}  S={S}  P={fmt(fP)}")
    print(f"   lines with sum S: {okS}/{2*n+2}, with product P: {okP}/{2*n+2}; distinct entries {len(set(v))}/{n*n}; max={mx}")
    print(f"   divisors of P up to max: {divs}; used {n*n} ({100*n*n/divs:.0f}%)")
    res, nodes = any_table(v)
    if res == "skip":
        from math import gcd
        from functools import reduce
        for k in [d for d in range(2, n + 1) if (n * n) % d == 0]:
            sol, cut = rect_table(v, k, n * n)
            print(f"   table {k} x {n*n//k}: {'YES' if sol else 'no'}{' (search cut off)' if cut else ''}")
            if sol:
                U, W = sol
                gU, gW = reduce(gcd, U), reduce(gcd, W)
                print(f"     Q={sorted(u // gU for u in U)}")
                print(f"     A={sorted(w // gW for w in W)}")
    elif res:
        a, b = res
        print(f"   table A x B: YES, |A|={len(a)}, |B|={len(b)} (entries divided by {min(v)})")
        print(f"     A={sorted(a)}")
        print(f"     B={sorted(b)}")
    else:
        print(f"   table A x B of any size: no, complete search, nodes {nodes}")
    sym = []
    for nm, f in (("centre", lambda r, c: (n - 1 - r, n - 1 - c)), ("left-right", lambda r, c: (r, n - 1 - c)),
                  ("top-bottom", lambda r, c: (n - 1 - r, c)), ("transposition", lambda r, c: (c, r))):
        sums = Counter(A[r][c] + A[f(r, c)[0]][f(r, c)[1]] for r in range(n) for c in range(n))
        prods = Counter(A[r][c] * A[f(r, c)[0]][f(r, c)[1]] for r in range(n) for c in range(n))
        sym.append(f"{nm} {sums.most_common(1)[0][1]}/{prods.most_common(1)[0][1]}")
    print(f"   symmetries (most frequent pair sum / pair product, out of {n*n}): " + "; ".join(sym))
    single = []
    for p in sorted(fP):
        if fP[p] != 1:
            continue
        col = {r: c for r in range(n) for c in range(n) if A[r][c] % p == 0}
        on_line = any(all((col[r] - s * r - col[0]) % n == 0 for r in range(n)) for s in range(n))
        single.append(f"{p}: {'on a line' if on_line else 'not on a line'}")
    if single:
        print("   primes with exponent 1, cells on a line c = s*r+t (mod n)? " + "; ".join(single))
    for m in [d for d in range(2, n) if n % d == 0]:
        segS = all(sum(r[j:j + m]) * (n // m) == S for r in A for j in range(0, n, m))
        segP = len({prod(r[j:j + m]) for r in A for j in range(0, n, m)}) == 1
        print(f"   row segments of length {m}: equal sums {'yes' if segS else 'no'}, equal products {'yes' if segP else 'no'}")
    if n % 2 == 0:
        h = n // 2
        q = []
        for I in range(2):
            for J in range(2):
                B = [row[h * J:h * J + h] for row in A[h * I:h * I + h]]
                LB = lines_of(B)
                q.append(len({sum(l) for l in LB}) == 1 and len({prod(l) for l in LB}) == 1)
        print(f"   quarters {h}x{h} that are add-mult magic squares themselves: {sum(q)} of 4")


if __name__ == "__main__":
    for name, A in load(sys.argv[1]).items():
        report(name, A)
