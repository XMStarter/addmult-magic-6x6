"""Numbers 2^A * 3^B with exactly equal line products and almost equal line sums: python3 approx.py [R ...]

The logarithm of every entry of point.txt in one of the 24 free cells of relations/lattice.py is approximated by
alpha*log 2 + beta*log 3 with integers alpha, beta, |beta| <= R. The values alpha and beta extend uniquely to integer
matrices with equal line sums. All stated properties of the result are checked with exact integers.
"""
import sys
from decimal import Decimal, getcontext
from fractions import Fraction
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent.parent / "relations"))
from lattice import LINES, extend, reduce_rows  # noqa: E402

getcontext().prec = 60
x = [Decimal(t) for t in (Path(__file__).parent / "point.txt").read_text().split()]
l2, l3 = Decimal(2).ln(), Decimal(3).ln()
ratio = float(l3 / l2)
free = sorted(set(range(36)) - set(reduce_rows()[1]))

for R in map(int, sys.argv[1:] or ["2000", "100000"]):
    alpha, beta = {}, {}
    for c in free:
        t = float(x[c].ln() / l2)
        b = min(range(-R, R + 1), key=lambda k: abs((t - k * ratio + 0.5) % 1.0 - 0.5))
        beta[c], alpha[c] = b, int(((x[c].ln() - b * l3) / l2).to_integral_value())
    a, b = extend(alpha), extend(beta)
    a, b = [v - min(a) for v in a], [v - min(b) for v in b]
    if len(set(zip(a, b))) != 36 or any(len({sum(m[c] for c in line) for line in LINES}) != 1 for m in (a, b)):
        raise SystemExit("the matrices do not have the required properties")
    v = [2**i * 3**j for i, j in zip(a, b)]
    s = [sum(v[c] for c in line) for line in LINES]
    print(f"R = {R}: largest exponents {max(a)} and {max(b)}, largest divided by smallest entry {float(Fraction(max(v), min(v))):.2f}, "
          f"(largest - smallest line sum) / largest = {float(Fraction(max(s) - min(s), max(s))):.2e}")
