"""Exact feasibility check for systems of linear inequalities with integer coefficients.

A system is given by rows r of length N. A row means r·(x,1) >= 0, or r·(x,1) = 0 for an equality,
where x is a rational vector of length N-1. All computations are done in Python integers.

Every answer comes with a check that does not depend on the run of the simplex method:
* "feasible": an integer vector pi is found with pi[N-1] > 0 and pi·r >= 0 for every row
  (pi·r = 0 for equalities). Then x = pi[:N-1]/pi[N-1] is a point of the system;
* "infeasible": multipliers y_k are found (y_k >= 0 for inequalities) with
  sum y_k r_k = (0,…,0,-d), d > 0. At any point of the system the left-hand side is nonnegative and the right-hand side equals -d.
Hence an error in the pivoting rules cannot give a wrong answer: it would make an assert fail.
"""

class Cone:
    """Immutable state: a system of rows and an optimal basis of the auxiliary problem.
    add() returns a new state with one more row, continuing from the basis of the parent."""
    __slots__ = ('N', 'cols', 'rows', 'basis', 'inv', 'den', 'feasible', 'point')

    def __init__(self, N):
        self.N = N
        self.cols = []    # columns of the auxiliary problem: (column M_k, index of the row of the system, sign)
        self.rows = []    # rows of the system: (r, eq)
        self.basis = [-(i + 1) for i in range(N)]   # negative indices are artificial variables
        self.inv = [[int(i == j) for j in range(N)] for i in range(N)]   # den * B^{-1}
        self.den = 1
        self.feasible = True
        self.point = [0] * (N - 1) + [1]   # pi: a system without rows is feasible

    def add(self, r, eq=False):
        r = [int(t) for t in r]
        assert len(r) == self.N
        c = Cone.__new__(Cone)
        c.N = self.N
        c.rows = self.rows + [(r, eq)]
        if not self.feasible:
            # the multipliers of the parent also work for the extended system
            c.cols = self.cols; c.basis = self.basis; c.inv = self.inv; c.den = self.den
            c.feasible = False; c.point = None
            return c
        k = len(self.rows)
        m = r[:-1] + [-r[-1]]
        c.cols = self.cols + [(m, k, 1)]
        if eq: c.cols = c.cols + [([-t for t in m], k, -1)]
        c.basis = list(self.basis); c.inv = [list(row) for row in self.inv]; c.den = self.den
        c._solve(len(self.cols))
        return c

    def _price(self):
        """pi (scaled by den): the sum of the rows of B^{-1} that belong to the artificial basic variables, with a minus sign
        in the first N-1 coordinates. Then pi·r_k = -(reduced price of column k)."""
        N = self.N
        s = [0] * N
        for i, b in enumerate(self.basis):
            if b < 0:
                row = self.inv[i]
                for j in range(N): s[j] += row[j]
        return s

    def _solve(self, start):
        N = self.N; cols = self.cols; inv = self.inv; basis = self.basis
        first = start   # the columns before start had a nonnegative price at the basis of the parent
        while True:
            s = self._price()
            enter = None
            for k in range(first, len(cols)):
                m = cols[k][0]
                d = 0
                for j in range(N):
                    if m[j]: d += s[j] * m[j]
                if d > 0:   # reduced price -d < 0 (Bland's rule: the smallest index)
                    enter = k; break
            if enter is None: break
            first = 0
            m = cols[enter][0]
            u = [0] * N
            for i in range(N):
                row = inv[i]; t = 0
                for j in range(N):
                    if m[j]: t += row[j] * m[j]
                u[i] = t
            # right-hand sides: B^{-1} e_N is the last column of inv
            best = None
            for i in range(N):
                if u[i] > 0:
                    if best is None: best = i; continue
                    a = inv[i][N - 1] * u[best]; b = inv[best][N - 1] * u[i]
                    if a < b or (a == b and basis[i] < basis[best]): best = i
            assert best is not None, 'the auxiliary problem cannot be unbounded'
            p = u[best]; old = self.den; prow = inv[best]
            for i in range(N):
                if i != best and u[i]:
                    ui = u[i]; row = inv[i]
                    inv[i] = [(row[j] * p - ui * prow[j]) // old for j in range(N)]
                elif i != best and p != old:
                    row = inv[i]
                    inv[i] = [(row[j] * p) // old for j in range(N)]
            self.den = p
            basis[best] = enter
        # the basis is optimal: the value of the problem equals the sum of the artificial basic variables
        value = sum(inv[i][N - 1] for i, b in enumerate(basis) if b < 0)
        if value > 0:
            pi = [-t for t in s[:-1]] + [s[-1]]
            assert pi[-1] > 0
            for r, eq in self.rows:
                d = sum(a * b for a, b in zip(pi, r))
                assert d >= 0 and not (eq and d), 'the point failed the check'
            self.feasible = True; self.point = pi
        else:
            assert value == 0
            y = {}
            for i, b in enumerate(basis):
                if b >= 0 and inv[i][N - 1]:
                    _, k, sg = cols[b]
                    y[k] = y.get(k, 0) + sg * inv[i][N - 1]
            tot = [0] * N
            for k, w in y.items():
                r, eq = self.rows[k]
                assert eq or w > 0, 'negative multiplier'
                for j in range(N): tot[j] += w * r[j]
            assert not any(tot[:-1]) and tot[-1] < 0, 'the multipliers failed the check'
            self.feasible = False; self.point = None


def cone(N, cons):
    c = Cone(N)
    for r, eq in cons: c = c.add(r, eq)
    return c
