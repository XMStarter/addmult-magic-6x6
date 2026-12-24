"""Primitive solutions of x1 + x2 = y1 + y2 in four distinct numbers 2^i*3^j up to 2^40.

The list is compared with the solutions of this kind in Proposition 5.2 of Bajpai and Bennett, arXiv:2308.05162.
"""
from collections import defaultdict
from itertools import combinations

v = sorted(2**i * 3**j for i in range(41) for j in range(26) if 2**i * 3**j <= 2**40)
by_sum = defaultdict(list)
for x, y in combinations(v, 2):
    by_sum[x + y].append((x, y))
found = set()
for pairs in by_sum.values():
    for p, q in combinations(pairs, 2):
        t = p + q
        if any(n % 2 for n in t) and any(n % 3 for n in t):
            found.add(frozenset((p, q)))
cited = """4 1 2 3|6 1 3 4|8 1 3 6|9 1 4 6|9 1 2 8|9 2 3 8|9 3 4 8|12 1 4 9|16 1 8 9|18 1 3 16|24 1 9 16|27 1 12 16|27 1 4 24|
32 1 9 24|32 1 6 27|32 3 8 27|32 4 9 27|72 1 9 64|81 1 18 64|96 1 16 81|128 1 48 81|144 1 64 81|256 3 16 243|512 1 27 486|512 1 81 432"""
cited = {frozenset(((b, a), (c, d))) for a, b, c, d in (map(int, t.split()) for t in cited.split("|"))}
for (a, b), (c, d) in sorted((max(s, key=max), min(s, key=max)) for s in found):
    print(f"{a} + {b} = {c} + {d}")
val = lambda n, p: 0 if n % p else 1 + val(n // p, p)
numbers = {n for s in found for p in s for n in p}
print("solutions:", len(found), "largest exponents:", max(val(n, 2) for n in numbers), max(val(n, 3) for n in numbers))
if found != cited:
    raise SystemExit(f"differs from the cited list: {found ^ cited}")
print("equal to the cited list")
