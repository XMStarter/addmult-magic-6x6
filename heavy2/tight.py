from quartic import *
from split import moved,half

def cone(W,timeout=2):
    W=W[np.any(W,axis=1)]
    B=csr_matrix(-W.astype(float))
    m,n=W.shape
    for algo in ('highs-ds','highs-ipm'):
        r=linprog(np.zeros(n),A_ub=B,b_ub=-np.ones(m),bounds=(None,None),method=algo,options={'threads':1,'time_limit':timeout})
        if r.success:
            z=exact(W,r.x,[])
            if z:return z
    A=hstack([B,eye(m)],format='csr')
    r=linprog(np.r_[np.zeros(n),-np.ones(m)],A_ub=A,b_ub=np.zeros(m),bounds=[(None,None)]*n+[(0,1)]*m,method='highs-ipm',options={'threads':1,'time_limit':timeout})
    if not r.success or r.fun>-.5:return
    x=r.x[:n]
    zero=np.flatnonzero(W@x<0.5)
    print('forced zero rows',len(zero),'max',np.max(abs(x)),flush=True)
    if len(zero)<180:return exact(W,x,zero)

def one(data,order):
    k=11
    A=build(raw(data),order)
    opt=[]
    for i,j in combinations(range(k),2):
        x=half(A,k,i,j,2)
        y=half(A,k,j,i,2)
        opt.append((i,j,x,y))
    for ix,(i,j,x,y) in enumerate(opt):
        if not x and not y:
            x=half(A,k,i,j,3)
            if not x:y=half(A,k,j,i,3)
            opt[ix]=i,j,x,y
    opt.sort(key=lambda t:len(t[2]or t[3]or [0]*100))
    print('one side',sum(bool(x or y)for i,j,x,y in opt),flush=True)
    for i,j,x,y in opt:
        print(i,j,bool(x),bool(y),time.process_time(),flush=True)
        if not x:x=cone(matrix(moved(A,k,i,j),k,4))
        if not x:continue
        if not y:y=cone(matrix(moved(A,k,j,i),k,4))
        if not y:continue
        c=[i,j,x,y]
        try:verify(data,order,c)
        except AssertionError:continue
        return c
if __name__=='__main__':
    data=[parse(l) for l in open('g11')]
    P=open('p11').readlines()
    for i in [83949,104999,112749]:
        j,*o=map(int,P[i-1].split())
        print('start',i,j,time.process_time(),flush=True)
        w=one(data[j-1],o)
        if w: print(i,json.dumps(w,separators=(',',':')),file=open('xt'+str(i),'w'))
        print(i,'fixed'if w else 'open',time.process_time(),flush=True)
