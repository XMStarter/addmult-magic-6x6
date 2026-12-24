"""The lattice W of relations between the 14 lines of a 6x6 square is saturated (exact integer arithmetic).

W is spanned by the differences of the indicators of the lines. The program checks that its rank is 12 and finds
12 differences and 12 cells whose 12x12 determinant is +1 or -1. It prints the 24 remaining cells: arbitrary integers
in them extend in exactly one way to an integer matrix whose 14 line sums are equal.
"""
from fractions import Fraction

N = range(6)
LINES = [[6 * i + j for j in N] for i in N] + [[6 * i + j for i in N] for j in N] + [[7 * i for i in N], [5 * i + 5 for i in N]]


def differences():
    return [[(c in line) - (c in LINES[0]) for c in range(36)] for line in LINES[1:]]


def reduce_rows():
    """Integer row reduction with pivots +1 or -1 only. Returns the reduced rows and the pivot cells."""
    rows, pivots = differences(), []
    for r in range(len(rows)):
        found = next(((i, c) for i in range(r, len(rows)) for c in range(36) if abs(rows[i][c]) == 1), None)
        if found is None:
            break
        i, c = found
        rows[r], rows[i] = rows[i], rows[r]
        sign = rows[r][c]
        rows[r] = [sign * x for x in rows[r]]
        for k in range(len(rows)):
            if k != r and rows[k][c]:
                f = rows[k][c]
                rows[k] = [x - f * y for x, y in zip(rows[k], rows[r])]
        pivots.append(c)
    return rows, pivots


def extend(values):
    """The integer matrix with equal line sums that has the given values {cell: integer} in the 24 free cells."""
    rows, pivots = reduce_rows()
    m = [values.get(c, 0) for c in range(36)]
    for row, c in zip(rows, pivots):
        m[c] = -sum(row[k] * m[k] for k in range(36) if k != c)
    assert len({sum(m[c] for c in line) for line in LINES}) == 1
    return m


def determinant(m):
    m, d = [[Fraction(x) for x in r] for r in m], Fraction(1)
    for c in range(len(m)):
        p = next((i for i in range(c, len(m)) if m[i][c]), None)
        if p is None:
            return 0
        if p != c:
            m[c], m[p], d = m[p], m[c], -d
        d *= m[c][c]
        for i in range(c + 1, len(m)):
            f = m[i][c] / m[c][c]
            m[i] = [x - f * y for x, y in zip(m[i], m[c])]
    return d


if __name__ == "__main__":
    rows, pivots = reduce_rows()
    if len(pivots) != 12 or any(any(r) for r in rows[12:]):
        raise SystemExit("unexpected rank")
    minors = [(k, determinant([[r[c] for c in pivots] for i, r in enumerate(differences()) if i != k])) for k in range(13)]
    good = [(k, d) for k, d in minors if abs(d) == 1]
    if not good:
        raise SystemExit("no unimodular minor")
    names = lambda cells: " ".join(f"({c // 6 + 1},{c % 6 + 1})" for c in sorted(cells))
    print("rank 12; determinant", good[0][1], "for all differences except number", good[0][0] + 1, "in the cells", names(pivots))
    print("free cells:", names(set(range(36)) - set(pivots)))
    for c in set(range(36)) - set(pivots):
        extend({c: 1})
    print("each of the 24 free cells gives an integer matrix with equal line sums")
