"""Placements of 18 cells in a 6x6 board with three cells in every row and column.

Two cells are close if they lie on one line, or if the row of one and the column of the other meet in a cell of the
placement. The program counts the placements and checks that any two cells are joined by at most two steps, except in
the placements that consist of two 3x3 blocks.
"""
from collections import Counter
from itertools import combinations

ROWS = [sum(1 << j for j in t) for t in combinations(range(6), 3)]
result = Counter()


def examine(rows):
    cells = [(i, j) for i in range(6) for j in range(6) if rows[i] >> j & 1]
    near = []
    for i, j in cells:
        mask = 0
        for n, (k, l) in enumerate(cells):
            if i == k or j == l or rows[i] >> l & 1 or rows[k] >> j & 1:
                mask |= 1 << n
        near.append(mask)
    full = (1 << 18) - 1
    if all(m == full for m in near):
        return "one step"
    two = []
    for m in near:
        r = 0
        for n in range(18):
            if m >> n & 1:
                r |= near[n]
        two.append(r)
    if all(m == full for m in two):
        return "two steps"
    blocks = Counter(rows)
    if sorted(blocks.values()) == [3, 3] and sum(blocks) == 63:
        return "two 3x3 blocks"
    return "other"


def rec(rows, count):
    if len(rows) == 6:
        result[examine(rows)] += 1
        return
    left = 5 - len(rows)
    for r in ROWS:
        c = tuple(count[j] + (r >> j & 1) for j in range(6))
        if all(3 - left <= v <= 3 for v in c):
            rec(rows + [r], c)


rec([], (0,) * 6)
print("placements:", sum(result.values()), dict(result))
if set(result) - {"one step", "two steps", "two 3x3 blocks"}:
    raise SystemExit("unexpected placement")
