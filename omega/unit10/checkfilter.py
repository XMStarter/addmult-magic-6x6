"""Check of the certificates in integers only, without an LP solver."""
import json
import sys
from math import prod

assert __debug__
D = range(10)
B = (19,17,15,13,11,9,7,5,3,2)
profile = list('01234567899')
def boards(src):
    for line in src:
        k, *cells = line.split()
        assert k == '10' and len(cells) == 36
        cells = [tuple(sorted(map(int, c))) if c!='_' else () for c in cells]
        assert len(set(cells)) == 36
        assert max(map(len,cells)) <= 4
        for line_num in range(14):
            assert sorted(str(i) for pos,c in enumerate(cells)
                          if line_num in inc[pos] for i in c) == profile
        yield cells

def check(node, coeffs, upper, path=()):
    assert type(node) is list
    if len(node)==4:
        i,j,x,y = node
        assert type(i) is type(j) is int and i in D and j in D and i!=j
        check(x, coeffs, upper, path+((i,j),))
        check(y, coeffs, upper, path+((j,i),))
        return 1
    assert len(node)==12 and all(type(z) is int for z in node)
    weights = [-sum(node),*node[:10],0,*node[10:]]
    mult = [sum(weights[j] for j in lines) for lines in inc]
    for group in upper:
        assert sum(mult[pos] for pos in group)>=0
    const = 0
    linear = [0]*10
    quad = [[0]*10 for r in D]
    for z, (c, l, q) in zip(mult, coeffs):
        if not z: continue
        const += z*c
        for r,v in l: linear[r] += z*v
        for r,s,v in q: quad[r][s] += z*v
    assert const>0
    # y_i=u_i+...+u_9 is set up by the successive substitutions
    # y_i -> u_i+y_(i+1). Then additional splittings are introduced.
    for i,j in ordinary+path:
        linear[j]+=linear[i]
        a,b = quad[j],quad[i]
        for r in D: a[r]+=b[r]
        for a in quad: a[j]+=a[i]
    assert min(linear)>=0
    for i in D:
        for j in range(i+1):
            assert quad[i][j]+quad[j][i]>=0
    return 0

def analyse(cells, ranking, node):
    # Ranks are counted from the largest prime.
    all_terms = []
    top = {}
    for pos,c in enumerate(cells):
        r = tuple(sorted(ranking.index(v) for v in c))
        f = prod(B[j] for j in r)
        lin = [(i,f//B[i]) for i in r]
        quad = [(i,j,f//B[i]//B[j]) for u,i in enumerate(r) for j in r[u+1:]]
        all_terms.append((f,lin,quad))
        if len(r)>2: top[pos] = r
    # Every upper set is a union of principal upper sets.
    upper = {frozenset()}
    for a in top.values():
        principal = frozenset(i for i,b in top.items()
                     if len(b)>=len(a) and all(t<=s for s,t in zip(a,b)))
        upper |= {p|principal for p in upper}
    return check(node, all_terms, upper)

inc=[]
for i in range(6):
    for j in range(6):
        lines=[i,6+j]
        if i==j: lines.append(12)
        if i+j==5: lines.append(13)
        inc.append(lines)
ordinary = tuple((i,i+1) for i in range(9))
def main():
    _,g,o,p,l = sys.argv
    source = boards(open(g))
    left = open(l)
    num = direct = split = unresolved = 0
    for raw,encoded in zip(open(o),open(p),strict=True):
        k,d,*ranking = map(int,raw.split())
        assert d==10 and sorted(ranking)==list(D) and k>=max(1,num)
        while num<k:
            cells = next(source)
            num+=1
        node = json.loads(encoded)
        if node is None:
            assert list(map(int,next(left).split()))==[k,d,*ranking]
            unresolved+=1
        elif analyse(cells,ranking,node):
            split+=1
        else:
            direct+=1
    assert next(left,None) is None
    for _ in source: num+=1
    print(f'boards={num} orders={direct+split+unresolved} direct={direct} split={split} left={unresolved} OK')
if __name__=='__main__': main()
