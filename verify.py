#!/usr/bin/env python3
"""Checker for 6a. Input from a file or stdin, six integers per line."""
from collections import Counter
from math import prod
from pathlib import Path
import sys


def check(matrix):
    if len(matrix) != 6 or any(len(row) != 6 for row in matrix):
        raise ValueError("Six lines of six integers each are required.")
    numbers = [x for row in matrix for x in row]
    if any(type(x) is not int for x in numbers):
        raise ValueError("All entries must be integers.")
    distinct = len(set(numbers))
    positive = sum(x > 0 for x in numbers)
    lines = [(f"Row {i + 1}", row) for i, row in enumerate(matrix)]
    lines += [(f"Column {i + 1}", col) for i, col in enumerate(zip(*matrix))]
    lines += [("Main diag", [matrix[i][i] for i in range(6)]),
              ("Anti diag", [matrix[i][5-i] for i in range(6)])]
    checks = [(name, sum(vals), prod(vals)) for name, vals in lines]
    # Using the modes makes it possible to diagnose an error in the first row as well.
    s = Counter(a for _, a, _ in checks).most_common(1)[0][0]
    p = Counter(b for _, _, b in checks).most_common(1)[0][0]
    nsum = sum(a == s for _, a, _ in checks)
    nprod = sum(b == p for _, _, b in checks)
    ok = positive == distinct == 36 and nsum == nprod == 14
    print(f"Size 6x6. Positive numbers {positive}/36. Distinct numbers {distinct}/36.")
    print(f"Most frequent values S = {s}, P = {p}.")
    print(f"{'Line':<12} {'Sum':>10} {'= S':>5} {'Product':>24} {'= P':>5}")
    for name, a, b in checks:
        print(f"{name:<12} {a:>10} {('yes' if a == s else 'no'):>5} "
              f"{b:>24} {('yes' if b == p else 'no'):>5}")
    print(f"Sums {nsum}/14. Products {nprod}/14. Total {nsum+nprod}/28.")
    print("The conditions of 6a hold." if ok else "The conditions of 6a do not hold.")
    return ok


if __name__ == "__main__":
    try:
        if len(sys.argv) > 2:
            raise ValueError("Usage: python3 verify.py [file]")
        data = Path(sys.argv[1]).read_text() if len(sys.argv) == 2 else sys.stdin.read()
        valid = check([list(map(int, row.split())) for row in data.splitlines() if row.strip()])
    except (OSError, ValueError) as error:
        sys.exit(str(error))
    sys.exit(0 if valid else 1)
