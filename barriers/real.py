"""Exact certificate for a real solution of all 28 conditions near the matrix of point.txt.

Twelve entries are fixed at the decimals of point.txt. The other 24 are the unknowns of 24 polynomial equations: 12
differences of line sums and 12 differences of line products (the last column is omitted, since its conditions follow
from the others). Krawczyk's test is carried out in rational arithmetic: with an approximate inverse Y of the Jacobian
and a box X around the centre y,
    K = y - Y f(y) + (I - Y f'(X)) (X - y)
lies in the interior of X. Hence X contains an exact solution. Floating point is not used for any conclusion.
"""
import sys
from fractions import Fraction as F
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent.parent / "relations"))
from lattice import LINES  # noqa: E402

RADIUS = F(1, 10**30)
USED = [k for k in range(1, 14) if k != 11]  # rows 2-6, columns 1-5, both diagonals; compared with row 1
text = (Path(__file__).parent / "point.txt").read_text().split()
y = [F(t) for t in text]
if len(y) != 36:
    raise SystemExit("point.txt must contain 36 numbers")


def product(cells, value):
    p = value[0] * 0 + 1
    for c in cells:
        p = p * value[c]
    return p


class I:
    """Closed intervals with positive or arbitrary rational ends."""

    def __init__(self, a, b=None):
        self.a, self.b = a, a if b is None else b

    def __add__(self, o):
        o = o if isinstance(o, I) else I(o)
        return I(self.a + o.a, self.b + o.b)

    def __mul__(self, o):
        o = o if isinstance(o, I) else I(o)
        t = (self.a * o.a, self.a * o.b, self.b * o.a, self.b * o.b)
        return I(min(t), max(t))

    def __neg__(self):
        return I(-self.b, -self.a)


def jacobian(value, cells, zero):
    rows = []
    for k in USED:
        rows.append([zero + ((c in LINES[k]) - (c in LINES[0])) for c in cells])
    for k in USED:
        row = []
        for c in cells:
            d = zero
            if c in LINES[k]:
                d = d + product([q for q in LINES[k] if q != c], value)
            if c in LINES[0]:
                d = d + -product([q for q in LINES[0] if q != c], value)
            row.append(d)
        rows.append(row)
    return rows


# choice of the 24 unknowns: greedy elimination with the largest pivot (only a heuristic choice)
work = [[float(x) for x in r] for r in jacobian(y, range(36), F(0))]
work = [[x / max(map(abs, r)) for x in r] for r in work]
unknown = []
for r in range(24):
    i, c = max(((i, c) for i in range(r, 24) for c in range(36)), key=lambda t: abs(work[t[0]][t[1]]))
    work[r], work[i] = work[i], work[r]
    for k in range(r + 1, 24):
        f = work[k][c] / work[r][c]
        work[k] = [a - f * b for a, b in zip(work[k], work[r])]
        work[k][c] = 0.0
    unknown.append(c)
unknown.sort()

# approximate inverse, rounded to rationals with bounded denominators
J = jacobian(y, unknown, F(0))
scale = [max(abs(x) for x in r) for r in J]
M = [[F(round(x / s * 10**60), 10**60) for x in r] + [F(int(i == j)) for j in range(24)] for i, (r, s) in enumerate(zip(J, scale))]
for c in range(24):
    p = max(range(c, 24), key=lambda i: abs(M[i][c]))
    M[c], M[p] = M[p], M[c]
    M[c] = [F(round(x / M[c][c] * 10**60), 10**60) for x in M[c]]
    for i in range(24):
        if i != c and M[i][c]:
            f = M[i][c]
            M[i] = [F(round((a - f * b) * 10**60), 10**60) for a, b in zip(M[i], M[c])]
Y = [[M[i][24 + j] / scale[j] for j in range(24)] for i in range(24)]

f = [sum(y[c] for c in LINES[k]) - sum(y[c] for c in LINES[0]) for k in USED]
f += [product(LINES[k], y) - product(LINES[0], y) for k in USED]
box = [I(v - RADIUS, v + RADIUS) if c in unknown else I(v) for c, v in enumerate(y)]
JX = jacobian(box, unknown, I(F(0)))
worst = F(0)
for i in range(24):
    shift = abs(sum(Y[i][j] * f[j] for j in range(24)))
    spread = F(0)
    for c in range(24):
        e = I(F(int(i == c)))
        for j in range(24):
            e = e + JX[j][c] * (-Y[i][j])
        spread += max(abs(e.a), abs(e.b)) * RADIUS
    worst = max(worst, shift + spread)
if not worst < RADIUS:
    raise SystemExit("Krawczyk's test failed")
v = sorted(y)
gap = min(b - a for a, b in zip(v, v[1:])) - 2 * RADIUS
top = sum(y[c] for c in LINES[0]) + 6 * RADIUS
if not (v[0] - RADIUS > F("8.2") and gap > 1 and top < F("337.12")):
    raise SystemExit("a stated bound fails")
print(f"exact real solution within {float(worst):.1e} of point.txt; fixed entries: {36 - len(unknown)}")
print(f"smallest entry > 8.2 ({float(v[0]):.6f}), smallest difference > 1 ({float(gap):.6f}), S < 337.12 ({float(top):.6f})")
