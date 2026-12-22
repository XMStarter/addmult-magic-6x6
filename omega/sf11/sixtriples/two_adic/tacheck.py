"""2-adic exclusion of one scheme with eleven distinct primes: check of the certificate.

Usage: python3 -B tacheck.py bNN_J.json.gz
Prints "OK <row of the scheme> | …" or fails on an assert. Only standard Python 3 is needed:
all computations are exact (integers and fractions), there are no numerical solvers.

A certificate contains the row of the scheme and the splitting trees. The program builds everything else itself:
the equations from the row of the scheme, the full enumeration of the masks, the closing of masks by a single equation, cases A and B,
the near and far pieces, the check of every node of the tree and the lemma for one leaf of scheme b43 no. 72.
The justification is in README.md of this folder.
"""
import sys, json, gzip, itertools, time
from fractions import Fraction
from collections import defaultdict
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent))
from exactlp import Cone, cone
if not __debug__: raise RuntimeError('No python -O')

n = 11
LINES = [list(range(6 * i, 6 * i + 6)) for i in range(6)] + [list(range(i, 36, 6)) for i in range(6)] \
        + [list(range(0, 36, 7)), list(range(5, 31, 5))]
LP = [0]   # number of systems of inequalities solved

# ---------- polynomials: dictionary {sorted tuple of variable indices: integer coefficient} ----------
def padd(p, q, s=1):
    r = dict(p)
    for k, v in q.items():
        t = r.get(k, 0) + s * v
        if t: r[k] = t
        else: r.pop(k, None)
    return r

def pmul(p, q):
    r = defaultdict(int)
    for a, x in p.items():
        for b, y in q.items(): r[tuple(sorted(a + b))] += x * y
    return {k: v for k, v in r.items() if v}

def cells_of_line(line):
    toks = line.split()
    assert len(toks) == 37 and toks[0] == '11'
    cells = [tuple(int(a, 11) for a in t if a != '_') for t in toks[1:]]
    assert all(len(set(c)) == len(c) for c in cells)
    for ln in LINES:   # on every line each of the eleven symbols occurs exactly once
        assert sorted(s for k in ln for s in cells[k]) == list(range(n))
    return cells

def equations(cells):
    """D_k = L_k - L_0, k = 1..13, where L is the sum over the cells of a line of the products (1 + z_s), z_s = p_s - 1."""
    def cellpoly(c):
        p = {(): 1}
        for s in c: p = pmul(p, {(): 1, (s,): 1})
        return p
    L = []
    for ln in LINES:
        p = {}
        for k in ln: p = padd(p, cellpoly(cells[k]))
        L.append(p)
    D = [padd(L[k], L[0], -1) for k in range(1, 14)]
    assert all(len(m) >= 2 and len(set(m)) == len(m) for d in D for m in d)
    return D

def v2(a):
    assert type(a) == int and a
    a = abs(a)
    return (a & -a).bit_length() - 1

def neg(z):
    """Negation of z·(v,1) >= 0 in integers: -z·(v,1) - 1 >= 0."""
    return [-t for t in z[:-1]] + [-z[-1] - 1]

def add(c, r, eq=False):
    LP[0] += 1
    return c.add(r, eq)

# ---------- exact linear span over Q ----------
class Span:
    def __init__(self, gens):
        self.basis = []   # pairs (leading monomial, row with coefficient one at it)
        for g in gens:
            r = self.reduce({k: Fraction(v) for k, v in g.items()})
            if r:
                p = min(r); c = r[p]
                self.basis.append((p, {k: v / c for k, v in r.items()}))
    def reduce(self, r):
        r = dict(r)
        for p, b in self.basis:
            c = r.get(p)
            if c:
                for k, v in b.items():
                    t = r.get(k, 0) - c * v
                    if t: r[k] = t
                    else: r.pop(k, None)
        return r
    def contains(self, row):
        return not self.reduce({k: Fraction(v) for k, v in row.items()})

# ---------- systems ----------
def lin_sub(D, exprs):
    """Substitution z_i = exprs[i] (an affine expression in the new variables) into all equations."""
    out = []
    for d in D:
        acc = {}
        for m, c in d.items():
            p = {(): c}
            for i in m: p = pmul(p, exprs[i])
            acc = padd(acc, p)
        out.append(acc)
    return out

def build(D, edges, T, asg, groups, caseA, far=None):
    """The number of variables f, the equations G in the new variables y and the conditions on the valuations v(y) as rows (r, eq).
    asg None: y_i = z_i, the conditions of the mask T (and all x_i >= 2 if caseA).
    asg from {0,1,2}: a leaf of case B; z_i = 1 for 0, z_i = -2 + y_i for 1, z_i = y_i for 2; v(y_i) >= 2.
    groups = [[b, [m…]], …]: a near piece, z_m = a_m + y_b + y_m, v(y_m) >= v(y_b) + 1.
    far = (m, b, s): the system without groups, with the condition v(y_m) - v(y_b) >= 1 for s = 1 or v(y_b) - v(y_m) >= 1 for s = -1."""
    V = [i for i in range(n) if asg is None or asg[i] != 0]
    pos = {i: k for k, i in enumerate(V)}; f = len(V); N = f + 1
    a = [0 if asg is None else (-2 if asg[i] == 1 else 0) for i in range(n)]
    exprs = []
    for i in range(n):
        if asg is not None and asg[i] == 0: exprs.append({(): 1}); continue
        e = {(pos[i],): 1}
        if a[i]: e[()] = a[i]
        exprs.append(e)
    xmap = dict(pos)   # the coordinate that carries v(z_i)
    gl = groups if far is None else []
    seen = set()
    for b, mem in gl:
        assert b in pos and b not in seen
        seen.add(b)
        for m in mem:
            assert m in pos and m not in seen and a[m] == a[b]
            seen.add(m)
            e = {(pos[b],): 1, (pos[m],): 1}
            if a[m]: e[()] = a[m]
            exprs[m] = e; xmap[m] = pos[b]
    G = lin_sub(D, exprs)
    cons = []
    def xvec(coef, cc):
        v = [0] * N
        for i, t in coef.items(): v[xmap[i]] += t
        v[-1] = cc; return v
    if asg is None:
        for i in range(n): cons.append((xvec({i: 1}, 0), False))
        e0 = T[0]
        def diff(e, cc):
            cf = defaultdict(int)
            for i in e: cf[i] += 1
            for i in e0: cf[i] -= 1
            return xvec(cf, cc)
        for e in T[1:]: cons.append((diff(e, 0), True))
        cons.append((xvec({e0[0]: 1, e0[1]: 1}, -1), False))
        Ts = set(T)
        for e in edges:
            if e not in Ts: cons.append((diff(e, -1), False))
        if caseA:
            for i in range(n): cons.append((xvec({i: 1}, -2), False))
    else:
        for i in V:
            v = [0] * N; v[pos[i]] = 1; v[-1] = -2; cons.append((v, False))
    for b, mem in gl:
        for m in mem:
            v = [0] * N; v[pos[m]] += 1; v[pos[b]] -= 1; v[-1] = -1; cons.append((v, False))
    if far is not None:
        m, b, s = far
        assert s in (1, -1) and m in pos and b in pos and m != b
        v = [0] * N; v[pos[m]] += s; v[pos[b]] -= s; v[-1] = -1; cons.append((v, False))
    return f, G, cons

def multipliers(G, f):
    return G + [{tuple(sorted(m + (j,))): c for m, c in g.items()} for j in range(f) for g in G]

# ---------- check of the tree ----------
def check_tree(span, f, cur, tree, stats):
    N = f + 1
    assert type(tree) == list
    if tree[0] == 'E':
        assert len(tree) == 1 and not cur.feasible, 'the node is declared empty but the system is feasible'
        stats['empty'] += 1; return
    kind, rowl, M, S0, alts, children = tree
    assert kind == 'N'
    row = {}
    for m, c in rowl:
        m = tuple(m)
        assert all(type(i) == int and 0 <= i < f for i in m) and m == tuple(sorted(m)) and m not in row
        assert type(c) == int and c
        row[m] = c
    M = tuple(M); S0 = [tuple(s) for s in S0]
    assert span.contains(row), 'the row is not in the span of the equations'
    assert M in S0 and len(set(S0)) == len(S0) and all(s in row for s in S0)
    stats['nodes'] += 1
    assert len(children) <= len(alts)
    for z in alts: assert len(z) == N and all(type(t) == int for t in z)
    for z, ch in zip(alts, children):
        check_tree(span, f, add(cur, z), ch, stats)
        cur = add(cur, neg(z))
    if len(children) < len(alts):
        assert not cur.feasible, 'the analysis stops here but the remainder is feasible'
        return
    if not cur.feasible: return
    assert len(S0) % 2 == 1, 'even number of minimal terms'
    def wv(K):
        v = [0] * N
        for i in K: v[i] += 1
        v[-1] = v2(row[K]); return v
    wM = wv(M); inS0 = set(S0)
    for K in row:
        if K == M: continue
        d = [p - q for p, q in zip(wv(K), wM)]   # weight of K minus weight of M
        if K in inS0:
            if not any(d): continue
            assert not add(cur, d[:-1] + [d[-1] - 1]).feasible, 'a term of S0 may be heavier'
            assert not add(cur, neg(d)).feasible, 'a term of S0 may be lighter'
        else:
            assert not add(cur, [-t for t in d]).feasible, 'a term outside S0 may fail to exceed the minimum'

# ---------- enumeration of the masks ----------
def masks(D, edges):
    """All sets T of edges with the least sum of valuations m that are compatible with x >= 0, m >= 1.
    Returns their number and the list of those that are not closed by a single equation."""
    NN = n + 2   # x_0..x_10, m, 1
    def ev(e, mcoef, cc):
        v = [0] * NN
        for i in e: v[i] += 1
        v[n] = mcoef; v[-1] = cc; return v
    c0 = Cone(NN)
    for i in range(n): c0 = add(c0, ev((i,), 0, 0))
    c0 = add(c0, ev((), 1, -1))
    assert c0.feasible
    total = [0]; need = []
    def closed(T, c):
        Ts = set(T)
        for d in D:
            if sum(1 for m, a in d.items() if m in Ts and a % 2) % 2 == 0: continue
            # pairs outside T and pairs of T with an even coefficient have weight at least m + 1; the terms of degree three remain
            if all(not add(c, [-t for t in ev(K, -1, v2(a))]).feasible for K, a in d.items() if len(K) != 2):
                return True
        return False
    def dfs(k, T, c):
        if k == len(edges):
            if T:
                total[0] += 1
                if not closed(T, c): need.append(list(T))
            return
        e = edges[k]
        c2 = add(c, ev(e, -1, 0), True)
        if c2.feasible: dfs(k + 1, T + [e], c2)
        c2 = add(c, ev(e, -1, -1))
        if c2.feasible: dfs(k + 1, T, c2)
    dfs(0, [], c0)
    return total[0], need

def assignments(D, edges, T):
    """All assignments x_i from {0, 1, >=2} compatible with the mask: at most one zero, not all >= 2."""
    f, G, cons = build(D, edges, T, None, [], False)
    out = []
    def dfs(i, c, a):
        if not c.feasible: return
        if i == n:
            if any(v != 2 for v in a): out.append(a)
            return
        for v in (0, 1, 2):
            if v == 0 and 0 in a: continue
            u = [int(q == i) for q in range(n)]
            dfs(i + 1, add(c, u + [-v], v != 2), a + [v])
    c = cone(n + 1, cons); LP[0] += len(cons)
    dfs(0, c, [])
    return out

# ---------- lemma for the leaf of scheme b43 no. 72 ----------
LEMMA_T = [[0, 4], [0, 5], [4, 5], [4, 6], [5, 6]]
LEMMA_ASG = [1 if i in (0, 4, 5, 6) else 2 for i in range(n)]

def det(Mx):
    """Exact determinant of an integer matrix (Bareiss algorithm)."""
    M = [list(r) for r in Mx]; nn = len(M); prev = 1; sign = 1
    for k in range(nn - 1):
        if M[k][k] == 0:
            sw = next((i for i in range(k + 1, nn) if M[i][k] != 0), None)
            if sw is None: return 0
            M[k], M[sw] = M[sw], M[k]; sign = -sign
        for i in range(k + 1, nn):
            for j in range(k + 1, nn):
                M[i][j] = (M[i][j] * M[k][k] - M[i][k] * M[k][j]) // prev
        prev = M[k][k]
    return sign * M[-1][-1]

def lemma(D):
    """Leaf x_0 = x_4 = x_5 = x_6 = 1, the other x_i >= 2. y_i = z_i + 2 for i in {0,4,5,6}, otherwise y_i = z_i.
    All v2(y_i) >= 2 and y_i != 0. t = y_8, w is the other ten, k = min v2(w_i) >= 2.
    Returns the statistics of the lifting of residues."""
    a = [-2 if i in (0, 4, 5, 6) else 0 for i in range(n)]
    G = lin_sub(D, [({(i,): 1, (): a[i]} if a[i] else {(i,): 1}) for i in range(n)])
    TV = 8; WV = [i for i in range(n) if i != TV]
    for g in G:
        assert all(len(set(m)) == len(m) for m in g)            # degree at most 1 in every variable
        assert not any(all(i == TV for i in m) for m in g)      # G(w = 0, t) = 0 for every t
    # (a) k >= 13. G = J(t) w + R, all terms of R have degree >= 2 in w, hence v2(R) >= 2k.
    # If a 10x10 minor of the matrix J(t) has v2 <= E, then J w = -R gives k + E >= 2k by Cramer's rule.
    J = [[defaultdict(int) for _ in WV] for _ in G]
    for r, g in enumerate(G):
        for m, c in g.items():
            ws = [i for i in m if i != TV]
            if len(ws) == 1: J[r][WV.index(ws[0])][len(m) - 1] += c
    E = 12; MOD = 1 << (E + 1)
    subsets = list(itertools.combinations(range(13), 10))
    for t in range(0, MOD, 4):   # a minor modulo 2^13 depends only on t mod 2^13
        Jt = [[sum(c * t**e for e, c in J[r][q].items()) for q in range(10)] for r in range(13)]
        assert any(det([Jt[r] for r in S]) % MOD for S in subsets), ('no minor with v2 <= 12', t)
    # (b) k = 2..E. w = 2^k w', w' is primitive, H = G(2^k w', t) / 2^k. Lifting of the solutions of H = 0 modulo 2^(j+1).
    stat = []
    for k in range(2, E + 1):
        H = []
        for g in G:
            h = []
            for m, c in g.items():
                dw = sum(1 for i in m if i != TV); cc = c << (k * dw)
                assert dw >= 1 and cc % (1 << k) == 0
                h.append((m, cc >> k))
            H.append(h)
        def value(h, Y, mod):
            s = 0
            for m, c in h:
                p = c
                for i in m: p = p * Y[i] % mod
                s += p
            return s % mod
        # level 0: enumeration of all nonzero assignments of the low bits of w'; the low bit of t is zero
        states = []
        for u in range(1, 1 << 10):
            Y = [0] * n
            for q, i in enumerate(WV): Y[i] = (u >> q) & 1
            if all(value(h, Y, 2) == 0 for h in H): states.append(Y)
        j = 0; total = len(states)
        while states:
            j += 1
            assert j < 30
            mod = 1 << (j + 1); new = []
            free = WV + ([TV] if j >= 2 else [])   # t = 0 mod 4
            for Y in states:
                # H(Y + 2^j u) = H(Y) + 2^j sum_i u_i dH/dy_i(Y) (mod 2^(j+1)) for j >= 1
                rows = []
                for h in H:
                    val = value(h, Y, mod)
                    assert val % (1 << j) == 0
                    bits = val >> j   # the right-hand side in the top bit of the mask
                    mask = 0
                    for q, i in enumerate(free):
                        g = 0
                        for m, c in h:
                            if i in m and c % 2:
                                p = 1
                                for l in m:
                                    if l != i: p &= Y[l]
                                g ^= p & 1
                        mask |= g << q
                    rows.append(mask | (bits << len(free)))
                for u in gf2_solutions(rows, len(free)):
                    Z = list(Y)
                    for q, i in enumerate(free):
                        if (u >> q) & 1: Z[i] += 1 << j
                    assert all(value(h, Z, mod) == 0 for h in H)
                    new.append(Z)
            states = new; total += len(states)
            assert len(states) <= 100000
        stat.append((k, j, total))
    return stat

def gf2_solutions(rows, nv):
    """All solutions of a system over GF(2): in every row bits 0..nv-1 are the coefficients and bit nv is the right-hand side."""
    piv = []   # (index of the pivot variable, row)
    for r in rows:
        for q, b in piv:
            if (r >> q) & 1: r ^= b
        low = r & ((1 << nv) - 1)
        if low == 0:
            if r: return []
            continue
        q = (low & -low).bit_length() - 1
        piv = [(q2, b ^ r if (b >> q) & 1 else b) for q2, b in piv] + [(q, r)]
    pv = {q for q, _ in piv}
    fr = [q for q in range(nv) if q not in pv]
    out = []
    for bits in range(1 << len(fr)):
        u = 0
        for t, q in enumerate(fr):
            if (bits >> t) & 1: u |= 1 << q
        for q, b in piv:
            par = (b >> nv) & 1
            for q2 in fr:
                if (b >> q2) & 1 and (u >> q2) & 1: par ^= 1
            if par: u |= 1 << q
        out.append(u)
    return out

# ---------- check of the certificate ----------
def verify(cert, log=None):
    line = ' '.join(cert['line'].split())
    D = equations(cells_of_line(line))
    edges = sorted({m for d in D for m in d if len(m) == 2})
    key = lambda T: json.dumps(sorted([list(e) for e in T]))
    stats = {'nodes': 0, 'empty': 0, 'systems': 0, 'lemma': None}
    def tree(T, asg, groups, caseA, far, t):
        f, G, cons = build(D, edges, T, asg, groups, caseA, far)
        LP[0] += len(cons); stats['systems'] += 1
        check_tree(Span(multipliers(G, f)), f, cone(f + 1, cons), t, stats)
    def piece(T, asg, caseA, pc):
        assert type(pc) == dict
        if 'tree' in pc: tree(T, asg, [], caseA, None, pc['tree']); return
        if 'lemma' in pc:
            assert key(T) == key(LEMMA_T) and asg == LEMMA_ASG and not caseA
            if stats['lemma'] is None: stats['lemma'] = lemma(D)
            return
        g = pc['groups']
        assert all(type(b) == int and all(type(m) == int for m in mem) for b, mem in g)
        tree(T, asg, g, caseA, None, pc['near'])
        far = {(m, b, s): t for m, b, s, t in pc['far']}
        for b, mem in g:
            for m in mem:
                for s in (1, -1): tree(T, asg, g, caseA, (m, b, s), far[(m, b, s)])
    total, need = masks(D, edges)
    if log: print('masks', total, 'need', len(need), 'LP', LP[0], file=log, flush=True)
    for T in need:
        T = [tuple(e) for e in T]; k = key(T)
        if k in cert['plain']:
            tree(T, None, [], False, None, cert['plain'][k])
        else:
            st = cert['stuck'][k]
            piece(T, None, True, st['A'])                       # case A: all x_i >= 2
            for a in assignments(D, edges, T):                  # case B: leaves with x_i <= 1
                piece(T, a, False, st['B'][json.dumps(a)])
        if log: print('mask', k, stats['nodes'], stats['empty'], file=log, flush=True)
    return line, total, len(need), stats

if __name__ == '__main__':
    t0 = time.time()
    sys.setrecursionlimit(100000)
    with gzip.open(sys.argv[1], 'rt') as fh: cert = json.load(fh)
    line, total, need, st = verify(cert, sys.stderr if len(sys.argv) > 2 else None)
    print('OK', line, '| masks', total, 'certified', need, 'systems', st['systems'], 'nodes', st['nodes'],
          'empty', st['empty'], 'lemma', st['lemma'], 'LP', LP[0], 'sec', round(time.time() - t0), flush=True)
