"""The pseudo-square whose 14 line sums are congruent modulo N: python3 local.py [N ...]

For the matrices L, U, V below and lambda = 6*phi(N) the entries are 2^A * 3^B with A = L + lambda*U, B = lambda*V.
All properties used in the proof are checked, and the congruences are verified directly for the given moduli.
"""
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent.parent / "relations"))
from lattice import LINES  # noqa: E402

L = [0, 1, 2, 3, 4, 5, 1, 2, 0, 5, 3, 4, 4, 3, 5, 0, 2, 1, 3, 0, 1, 4, 5, 2, 5, 4, 3, 2, 1, 0, 2, 5, 4, 1, 0, 3]
U = [0, 1, 1, 3, 5, 5, 5, 5, 0, 1, 2, 2, 2, 3, 3, 0, 4, 3, 5, 0, 4, 2, 2, 2, 2, 3, 5, 3, 2, 0, 1, 3, 2, 6, 0, 3]
V = [2, 0, 3, 2, 4, 2, 0, 4, 4, 1, 3, 1, 2, 3, 2, 5, 1, 0, 3, 1, 0, 4, 2, 3, 4, 1, 1, 1, 0, 6, 2, 4, 3, 0, 3, 1]


def check(condition, text):
    if not condition:
        raise SystemExit("failed: " + text)


def phi(n):
    r, m, p = n, n, 2
    while p * p <= m:
        if m % p == 0:
            r -= r // p
            while m % p == 0:
                m //= p
        p += 1
    return r - r // m if m > 1 else r


check(all(sorted(L[c] for c in line) == list(range(6)) for line in LINES), "L is a diagonal Latin square")
check(all(sum(U[c] for c in line) == 15 for line in LINES), "line sums of U")
check(all(sum(V[c] for c in line) == 13 for line in LINES), "line sums of V")
check(all((U[c] == 0) == (L[c] == 0) and (V[c] == 0) == (L[c] == 1) and min(U[c], V[c]) >= 0 for c in range(36)), "zeros of U and V")
check(len(set(zip(L, U, V))) == 36, "distinct triples")
print("L, U, V have the required properties")
for n in map(int, sys.argv[1:] or ["60466176", str(6**12 * 5**3 * 7**2 * 11 * 13), str(10**12)]):
    lam = 6 * phi(n)
    a, b = [x + lam * u for x, u in zip(L, U)], [lam * v for v in V]
    check(len(set(zip(a, b))) == 36 and min(a) == min(b) == 0, "distinct entries without a common divisor")
    sums = {sum(pow(2, a[c], n) * pow(3, b[c], n) for c in line) % n for line in LINES}
    check(len(sums) == 1, f"congruence modulo {n}")
    print(f"N = {n}: lambda = {lam}, all 14 line sums are congruent to {sums.pop()}")
