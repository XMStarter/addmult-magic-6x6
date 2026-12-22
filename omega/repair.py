from find import *
def repair(W,t,method):
    e=list(combinations_with_replacement(range(8),t))
    V={}
    for i,k in enumerate(e):
        for m,w in W.items():
            u=tuple(sorted(m+k))
            if u not in V:V[u]=[0]*(14*len(e))
            V[u][14*i:14*i+14]=w
    xx=np.asarray(list(V.values()),dtype=np.int32).reshape(len(V),len(e),14)
    v=(xx[:,:,1:]-xx[:,:,:1]).reshape(len(V),-1)
    v=np.unique(v,axis=0)
    T=v.sum(axis=0)
    r=linprog(np.zeros(v.shape[1]),A_ub=csr_matrix(-v.astype(float)),b_ub=np.zeros(len(v)),A_eq=np.array([T]),b_eq=[1.0],bounds=(None,None),method=method,options={'threads':1,'primal_feasibility_tolerance':1e-9})
    if not r.success:return
    q=[Fraction(float(x/max(abs(r.x)))).limit_denominator(100000) for x in r.x]
    d=lcm(*(x.denominator for x in q))
    z=[int(x*d) for x in q]
    if d>10**10 or (v@z).min()<0:
        import sympy as sp
        a=np.flatnonzero(abs(r.x)>1.e-10)
        w=v[abs(v@r.x)<1.e-10,:][:,a]
        m=sp.Matrix(w.tolist())
        ns=m.nullspace()
        if len(ns)!=1:return
        z=[0]*v.shape[1]
        l=lcm(*(int(x.q) for x in ns[0]))
        for j,h in zip(a,ns[0]):z[j]=int(l*h)
        if sum(int(x)*y for x,y in zip(T,z))<0:z=[-y for y in z]
    return [[m,[-sum(c)]+c] for j,m in enumerate(e) if any(c:=z[13*j:13*j+13])]
if __name__=='__main__':
    P=open('proof').readlines()
    for i,(k,g,o) in enumerate(variants(),1):
        if i>len(P):break
        if P[i-1].strip()!='null':continue
        W=build(g,o)
        for t in (1,2):
            for method in ('highs-ds','highs-ipm'):
                r=repair(W,t,method)
                if r:
                    try:check(g,o,r)
                    except AssertionError:continue
                    P[i-1]=json.dumps(r,separators=(',',':'))+'\n'
                    print('fixed',i,k,t,method,flush=True)
                    break
            else:continue
            break
        else: print('open',i,k,flush=True)
    open('repaired','w').writelines(P)
