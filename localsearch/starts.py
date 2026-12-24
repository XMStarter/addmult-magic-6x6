"""Select the starting squares from the public catalogue of JorisT78.

Usage: python3 starts.py near_misses.csv > starts.txt

Every row of the catalogue is a square with exact rows, columns and main diagonal (13 lines). A simultaneous
permutation of rows and columns keeps these 13 lines and lets any of the 15 perfect matchings of the six indices
become the other diagonal. The script prints every arrangement in which that diagonal has the exact product P,
so that 27 of the 28 conditions hold (all but the sum of the second diagonal).
"""
import csv
import math
import sys


def matchings(rest):
    if not rest:
        yield []
        return
    a = rest[0]
    for b in rest[1:]:
        for m in matchings([x for x in rest if x not in (a, b)]):
            yield [(a, b)] + m


def lines(a):
    n = range(6)
    return [a[i] for i in n] + [[a[i][j] for i in n] for j in n] + [[a[i][i] for i in n], [a[i][5 - i] for i in n]]


for row in csv.DictReader(open(sys.argv[1])):
    a = [[int(row[f"a{i}{j}"]) for j in range(1, 7)] for i in range(1, 7)]
    s, p = int(row["S"]), int(row["P"])
    for m in matchings(list(range(6))):
        order = [0] * 6
        for k, (x, y) in enumerate(m):
            order[k], order[5 - k] = x, y
        b = [[a[i][j] for j in order] for i in order]
        t = lines(b)
        if not all(sum(x) == s and math.prod(x) == p for x in t[:13]):
            sys.exit("a row of the catalogue violates one of its 13 lines")
        if math.prod(t[13]) == p:
            print(*(x for r in b for x in r))
