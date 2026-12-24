"""Test of the lemma on three sign changes and of its corollary on pairs of 6-sets with equal sums and products.

Usage: python3 signs.py A B
All sets of six distinct numbers 2^i*3^j with product 2^A*3^B are grouped by their sum. For every two sets of a
group the signed sequence of their symmetric difference, in decreasing order, must change sign at least three times.
If it changes sign exactly three times, the set that contains the largest of these numbers must have the larger sum of
squares and the smaller sum of reciprocals.
"""
import sys
from collections import defaultdict
from fractions import Fraction
from itertools import combinations

A, B = map(int, sys.argv[1:])
cells = sorted((2**i * 3**j, i, j) for i in range(A + 1) for j in range(B + 1))
groups = defaultdict(list)


def rec(start, k, a, b, chosen):
    if k == 0:
        if a == b == 0:
            groups[sum(chosen)].append(tuple(chosen))
        return
    for n in range(start, len(cells) - k + 1):
        v, i, j = cells[n]
        if i <= a and j <= b:
            rec(n + 1, k - 1, a - i, b - j, chosen + [v])


rec(0, 6, A, B, [])
pairs = exact = 0
least = 99
for sets in groups.values():
    for x, y in combinations(sets, 2):
        terms = sorted([(v, 1) for v in set(x) - set(y)] + [(v, -1) for v in set(y) - set(x)], reverse=True)
        changes = sum(p[1] != q[1] for p, q in zip(terms, terms[1:]))
        pairs += 1
        least = min(least, changes)
        if changes == 3:
            exact += 1
            sign = terms[0][1]
            if sign * sum(s * v * v for v, s in terms) <= 0 or sign * sum(Fraction(s, v) for v, s in terms) >= 0:
                raise SystemExit(f"corollary violated by {x} {y}")
if least < 3:
    raise SystemExit("lemma violated")
print(f"product 2^{A}*3^{B}: sets {sum(map(len, groups.values()))}, pairs with equal sums {pairs}, least number of sign changes {least}, exactly three {exact}, violations 0")
