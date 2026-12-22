from itertools import combinations as pairs
from collections import defaultdict, Counter
n = 10
L = [list(range(i * 6, i * 6 + 6)) for i in range(6)] + [list(range(j, 36, 6)) for j in range(6)] + [list(range(0, 36, 7)), list(range(5, 31, 5))]
F = list(range(n))

def graph(s):
    E = defaultdict(int)
    C = [list(map(int, k.strip('_'))) for k in s.split()[1:]]
    for i, l in enumerate(L):
        for k in l:
            for a, b in pairs(C[k], 2):
                E[a, b] ^= 1 << i
    E = {k: q ^ (16383 if q & 1 else 0) for k, q in E.items()}
    return E

def first(s):
    E = graph(s)
    I = []
    answers = set()
    for v in range(1, 1 << n):
        t = 0
        ok = True
        for (a, b), c in E.items():
            if v >> a & v >> b & 1:
                t ^= c
                ok = False
        if ok:
            I.append([z for z in F if v >> z & 1])
        elif not t:
            answers.add(tuple(sorted(((i, j) for i, j in E if v >> i & v >> j & 1))))
    from itertools import product
    for low in I:
        nb = {i: [j for j in low if (min(i, j), max(i, j)) in E] for i in F if i not in low}
        high = [k for k, g in nb.items() if g]
        mid = [k for k, g in nb.items() if not g]
        H = set()
        for seq in product(range(len(low)), repeat=len(low)):
            if max(seq) + 1 != len(set(seq)):
                continue
            d = dict(zip(low, seq))
            q = tuple((tuple(((min(i, j), max(i, j)) for j in nb[i] if d[j] == min((d[k] for k in nb[i])))) for i in high))
            H.add(q)

        def sets(M):
            for v in range(1 << len(M)):
                yield [x for i, x in enumerate(M) if v >> i & 1]
        for T in sets(mid):
            A = [(i, j) for i, j in E if i in T and j in T]
            for q in H:
                for v in sets(q):
                    B = A + sum(map(list, v), [])
                    if not B:
                        continue
                    t = 0
                    for a, b in B:
                        t ^= E[a, b]
                    if not t:
                        answers.add(tuple(sorted(B)))
    return sorted(answers)
