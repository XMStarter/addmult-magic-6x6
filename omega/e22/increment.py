"""Incremental search for integer certificates. Every returned combination is checked with cert.check."""
from repair import *
from pathlib import Path
from collections import deque
def matrix0(W):
    a=np.asarray(list(W.values()),dtype=np.int32)
    return a
def cached(W0,old):
    if not old:return None
    cols=np.asarray([h[0][1] for h in old],dtype=np.int64)
    if np.max(np.abs(cols))>10**12:return None
    q=W0@cols.T
    z=np.flatnonzero((q.min(axis=0)>=0)&(q.max(axis=0)>0))
    return old[z[0]] if len(z) else None
def quick(W,t):
    e=list(combinations_with_replacement(range(9),t))
    xx=matrix0(W)
    v=(xx[:,1:]-xx[:,:1])
    if t:
        V={}
        a=[]
        for i,k in enumerate(e):
            a.append([V.setdefault(tuple(sorted(m+k)),len(V)) for m in W])
        z=np.zeros((len(V),len(e),13),dtype=np.int32)
        z[np.asarray(a),np.arange(len(e))[:,None]]=v
        v=z.reshape(len(V),-1)
    v=v[np.any(v,axis=1)]
    T=v.sum(axis=0)
    r=linprog(-T,A_ub=csr_matrix(-v.astype(float)),b_ub=np.zeros(len(v)),bounds=(-1,1),method='highs',options={'threads':1,'time_limit':4})
    if not r.success or r.fun>=-1.e-6:return
    q=[Fraction(float(x)).limit_denominator(100000) for x in r.x]
    d=lcm(*(x.denominator for x in q))
    if d>10**12:return
    z=[int(x*d) for x in q]
    return [[m,[-sum(c)]+c] for j,m in enumerate(e) if any(c:=z[13*j:13*j+13])]
if __name__=='__main__':
    target=Path(sys.argv[1])
    stop=int(sys.argv[2])
    start=0
    if target.exists():
        with target.open() as f:
            for v in f:json.loads(v);start+=1
    print('start',start,stop,flush=True)
    t=time.process_time();h=Counter();prev=None;old=deque(maxlen=32)
    with target.open('a') as f:
        for i,(k,g,o) in enumerate(variants(),1):
            if i<=start:continue
            if i>stop:break
            if prev!=k:old.clear();prev=k
            W=build(g,o)
            r=cached(matrix0(W),old)
            if r:
                check(g,o,r);h['reuse']+=1
            else:
                for u,method in ((0,''),(1,''),(1,'highs-ds'),(1,'highs-ipm'),(2,'highs-ds')):
                    r=quick(W,u) if not method else repair(W,u,method)
                    if r:
                       try:check(g,o,r)
                       except AssertionError:
                           r=None
                           continue
                       h[u]+=1
                       if not u:old.append(r)
                       break
                if not r:h[-1]+=1;print('miss',i,k,flush=True)
            print(json.dumps(r,separators=(',',':')),file=f,flush=True)
            if i%500==0:print(i,h,time.process_time()-t,flush=True)
        print('end',h,time.process_time()-t,flush=True)
