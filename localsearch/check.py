"""Check the squares found by anneal: python3 check.py starts.txt PREFIX.near ...

Every line of a .near file is the median of the line sums, the deviation of the odd line and 36 numbers.
A square counts as new if its numbers, divided by their common divisor, are not those of a starting square.
"""
import math
import sys


def key(a):
    g = math.gcd(*a)
    return tuple(sorted(x // g for x in a))


def lines(a):
    n = range(6)
    rows = [a[6 * i:6 * i + 6] for i in n]
    return rows + [[r[j] for r in rows] for j in n] + [[rows[i][i] for i in n], [rows[i][5 - i] for i in n]]


start = {key(list(map(int, line.split()))) for line in open(sys.argv[1])}
total = new = 0
for name in sys.argv[2:]:
    for line in open(name):
        median, _, *a = map(int, line.split())
        t = lines(a)
        products = {math.prod(x) for x in t}
        if len(products) != 1 or len(set(a)) != 36 or min(a) < 1:
            sys.exit("a square with unequal products or repeated numbers")
        total += 1
        if key(a) not in start:
            new += 1
            print("NEW", median, products.pop(), sum(sum(x) == median for x in t), *a)
print("squares with at least 13 equal sums:", total, "new:", new)
