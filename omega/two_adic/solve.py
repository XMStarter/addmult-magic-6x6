from first import first, graph
from pivot import *
from math import prod
from itertools import product
from collections import Counter

def dot(a, b):
    return sum((i * j for i, j in zip(a, b)))

def diff(a, b, d=0):
    return tuple((i - j for i, j in zip(a[:-1], b[:-1]))) + (a[-1] - b[-1] + d,)

def vec(m, d=0):
    return tuple((m.count(i) for i in F)) + (d,)

def opp(a, c=0):
    return diff(vec((), c), a)

def start():
    return [(tuple((int(i == j) for i in range(11))), 2047 ^ 1 << j) for j in range(11)]

def cut(C, a, eq=False):
    if not C:
        return []
    plus = []
    minus = []
    zero = []
    bit = 1 << max((t.bit_length() for r, t in C))
    for r, t in C:
        v = dot(r, a)
        if v > 0:
            plus.append((r, t, v))
        elif v < 0:
            minus.append((r, t, v))
        else:
            zero.append((r, t | bit))
    if not minus and (not eq):
        return C
    out = zero if eq else zero + [(r, t) for r, t, v in plus]
    for r, t, v in plus:
        for s, u, w in minus:
            m = t & u
            if any((b != t and b != u and (b & m == m) for _, b in C)):
                continue
            y = tuple((v * z - w * x for x, z in zip(r, s)))
            g = gcd(*y)
            out.append((tuple((x // g for x in y)), m | bit))
    return out if any((r[-1] for r, t in out)) else []

def possible(C, a):
    return any(((d := dot(r, a)) > 0 or (d == 0 and r[-1]) for r, t in C))

def signed(A):
    a = [0, 0, -2, 0, -2, -2, -2, 0, -2, -2]
    R = []
    for r in A:
        E = Counter()
        for m, t in r.items():
            for n in range(1 << len(m)):
                k = tuple((i for j, i in enumerate(m) if n >> j & 1))
                E[k] += t * prod((a[i] for j, i in enumerate(m) if n >> j & 1 == 0))
        assert not E[()]
        assert all((not E[i,] % 2 for i in F))
        R.append(E)
    B = [[r[i,] // 2 for i in F] for r in R]
    im = Counter((tuple((dot(v, x) % 2 for v in B)) for x in product(range(2), repeat=10)))
    r = [-x // 2 for x in a]
    assert im[(0,) * 12] == 2 and all((dot(v, r) % 2 == 0 for v in B))
    for d in [0, 1]:
        h = tuple(((dot(v, r) // 2 + d * sum((t * prod((r[i] for i in m)) for m, t in R[j].items() if len(m) == 2))) % 2 for j, v in enumerate(B)))
        assert h not in im

def run(s, j, limit=10000):
    C0 = [tuple((int(i) for i in m.strip('_'))) for m in s.split()[1:]]
    assert len(C0) == 36 and len(set(C0)) == 36 and all((tuple(sorted(m)) == m and len(m) <= 3 for m in C0))
    assert all((sorted((i for j in l for i in C0[j])) == F + [9] for l in L))
    A = rows(s)
    W = A + [mul(v, (i,)) for i in F for v in A]
    VV = [{k for r in R for k in r} for R in [A, W]]
    E = graph(s)
    part = first(s)
    for it, T in enumerate(part):
        count = Counter()

        def go(C):
            if not C:
                return
            if sum(count.values()) > limit:
                raise RuntimeError('limit')
            x = tuple(map(sum, zip(*(r for r, t in C))))
            for R, V in zip([A, W], VV):
                w = {m: sum((x[i] for i in m)) for m in V}
                c = x[-1]
                P = pivot(R, w, c)
                bad = []
                for m, a in P.items():
                    low = w[m] + c * val(a[m])
                    assert low == min((w[k] + c * val(t) for k, t in a.items()))
                    if sum((w[k] + c * val(t) == low for k, t in a.items())) % 2:
                        bad.append((m, a))
                if bad:
                    break
            else:
                raise RuntimeError('remaining', x)
            count[len(R)] += 1
            best = None
            for m, a in sorted(bad, key=lambda r: len(r[1])):
                options = set()
                for k, t in a.items():
                    if k == m:
                        continue
                    h = diff(vec(m), vec(k), val(a[m]) - val(t))
                    assert dot(h, x) <= 0
                    if dot(h, x) < 0:
                        U = [h]
                    else:
                        U = [opp(h, -1), diff(h, vec((), 1))]
                    options.update((z for z in U if possible(C, z)))
                    if best is not None and len(options) >= len(best):
                        break
                if not options:
                    return
                if best is None or len(options) < len(best):
                    best = options
            for z in sorted(best):
                go(cut(C, z))
                C = cut(C, opp(z, -1))
                if not C:
                    return
        C = start()
        M = vec(T[0])
        for m in T[1:]:
            C = cut(C, diff(vec(m), M), True)
        if any((i != k for i, k in T)):
            C = cut(C, diff(M, vec((), 1)))
        for m in E:
            if m not in T:
                C = cut(C, diff(vec(m), M, -1))
        if j == 139609 and len(T) == 14:
            signed(A)
            for i in [2, 4, 5, 6, 8, 9]:
                assert all((r[2] == r[i] for r, t in C))
            for i in [0, 1, 3, 7]:
                assert all((r[i] >= r[2] + r[-1] for r, t in C))
            C = cut(C, vec((2,), -2))
        t = time.process_time()
        go(C)
        print(j, it, count, round(time.process_time() - t, 4), flush=True)
if __name__ == '__main__':
    t = time.process_time()
    if not __debug__:
        raise RuntimeError('Run without -O')
    data = Path('six').read_text().splitlines()
    if len(sys.argv) > 1:
        path = Path(sys.argv[1])
        with path.open() as fd:
            assert data == [line.strip() for j, line in enumerate(fd, 1) if j in KEY]
    for i in range(len(KEY)):
        run(data[i], KEY[i])
    print('OK', KEY)
    print('time', time.process_time() - t)
