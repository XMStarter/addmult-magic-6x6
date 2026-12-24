"""No half consists of numbers 2^i*3^j up to the bound 3*(2^9*3^5)^2 (needs NumPy).

A half is a set of 18 distinct numbers placed with three in every row and column of a 6x6 board, all twelve sums being
equal. Its lines are twelve triples with the same sum, and every number lies in two of them. For every sum the numbers
that lie in fewer than two of the remaining triples are removed repeatedly. A half would leave at least 18 numbers and
12 triples.
"""
from collections import Counter
from itertools import combinations

import numpy as np

BOUND = 3 * (2**9 * 3**5) ** 2
v = sorted(2**i * 3**j for i in range(64) for j in range(41) if 2**i * 3**j <= BOUND)
a = np.array(v, dtype=np.int64)
i, j = np.triu_indices(len(a), 1)
pair = a[i] + a[j]
sums = np.concatenate([pair[j < k] + a[k] for k in range(2, len(a))])
values, counts = np.unique(sums, return_counts=True)
index = set(v)
candidates = values[counts >= 12].tolist()
most, survivors = (0, 0), 0
for s in candidates:
    triples = [(x, y, s - x - y) for n, x in enumerate(v) if 3 * x < s for y in v[n + 1:] if y < s - x - y and s - x - y in index]
    while True:
        c = Counter(x for t in triples for x in t)
        kept = [t for t in triples if all(c[x] >= 2 for x in t)]
        if len(kept) == len(triples):
            break
        triples = kept
    most = max(most, (len(triples), len(c)))
    survivors += len(triples) >= 12 and len(c) >= 18
print(f"bound {BOUND}: numbers {len(v)}, triples {len(sums)}, largest number of triples with one sum {counts.max()}")
print(f"sums with at least 12 triples: {len(candidates)}; after the removal at most {most[0]} triples (then {most[1]} numbers)")
print("possible halves:", survivors)
if survivors:
    raise SystemExit(1)
