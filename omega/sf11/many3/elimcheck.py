"""Elimination of q₀ and q₁ from two pairs of lines and check of the integer coefficients."""
from collections import defaultdict

def check_elimination(cells,order,z,lines,base):
    # The key stores the exponents of the variables u₂,...,u₁₀ in base 8.
    # Before the elimination the degree is ≤3; after multiplying by both denominators
    # in this scheme it is ≤5. With an affine weight the degree is ≤6.
    def add(acc,p,w=1):
        for i,k in p.items():acc[i]+=k*w
    def times(a,b):
        ans=defaultdict(int)
        for i,x in a.items():
            for j,y in b.items():ans[i+j]+=x*y
        return ans
    def sub(a,b):
        v=defaultdict(int)
        add(v,a)
        add(v,b,-1)
        return v
    def gap(j):return 8**(j-2)
    assert len(z)==2 and z[0]=='elim'
    v=z[1]
    assert len(v)==120 and all(type(w)is int for w in v)
    # Every sum is written as U + q₀ V + q₁ W.
    data=[]
    for cell in cells:
        ranks=[order.index(p)for p in cell]
        assert len(set(ranks))==len(ranks)<=3
        assert not (0 in ranks and 1 in ranks)
        kind=1 if 0 in ranks else 2 if 1 in ranks else 0
        poly={0:1}
        for r in ranks:
            if r>=2:
                poly=times(poly,{0:base[r],**{gap(j):1 for j in range(r,11)}})
        data.append((kind,poly))
    F=[]
    for line in lines:
        abc=[defaultdict(int)for _ in range(3)]
        for p in line:
            k,t=data[p]
            add(abc[k],t)
        F.append(abc)
    # Each of the two differences involves only one of the eliminated
    # variables. The denominators are obtained directly from these differences.
    def quotient(l,r,k):
        assert not any(sub(F[l][3-k],F[r][3-k]).values())
        den=sub(F[r][k],F[l][k])
        assert den[0]>0 and min(den.values())>=0
        assert all(j==0 or j in {gap(t)for t in range(2,11)} for j,c in den.items()if c)
        return sub(F[l][0],F[r][0]),den
    A,D=quotient(1,13,1)
    B,E=quotient(8,0,2)
    factors=(times(D,E),times(A,E),times(D,B))
    # The multiplied sums are joined with the original integer weights.
    total=defaultdict(int)
    for ell,parts in enumerate(F):
        w={}
        for i in range(10):
            block=v[12*i:12*i+12]
            lineweights=[-sum(block),*block[:10],0,*block[10:]]
            if lineweights[ell]:
                w[gap(i+1) if i else 0]=lineweights[ell]
        if not w:continue
        for p,d in zip(parts,factors):add(total,times(w,times(p,d)))
    assert total[0]>0 and min(total.values())>=0
    return total[0],sum(1 for c in total.values()if c>0)
