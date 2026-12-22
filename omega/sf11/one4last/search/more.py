"""Check of the additional products with the last and the last but one gap."""
from last import *
import last
high=list(combinations_with_replacement(range(12),deg+2))
key={t:i for i,t in enumerate(high)}
ix2=np.array([[key[tuple(sorted(t+(j,)))]for t in four]for j in range(12)])
def find(spec,o,s):
    W=mat(spec,o)
    v=np.zeros((len(high),156+143*len(s)),dtype=np.int32)
    v[ix2[0],:156]=W
    for i,j in enumerate(s):
        v[ix2[j],156+143*i:156+143*(i+1)]=W[:,13:]
    W=v[np.any(v,axis=1)]
    m,n=W.shape
    A=csr_matrix(-W.astype(float))
    for k in range(3):
        c=np.zeros(n)
        b=np.ones(m)if k==0 else np.r_[1,np.zeros(m-1)]
        if k==2:c=-W[0].astype(float);b=np.zeros(m)
        r=linprog(c,A_ub=A,b_ub=-b,bounds=(None,None)if k!=2 else (-1,1),method='highs',options={'threads':1,'time_limit':4})
        if not r.success or k==2 and r.fun>-1e-8:continue
        z=exact(W,r.x,np.einsum('ij,j->i',W,r.x),n)
        if z and sum(int(c)*y for c,y in zip(W[0],z))>0:
            rows=[[-sum(z[j:j+13]),*z[j:j+13]]for j in range(0,n,13)]
            return ['more',s,rows]
if __name__=='__main__':
    tag=sys.argv[1]
    data=[parse(l)for l in open(tag+'.raw')]
    with open(tag+'.ans')as f,open(tag+'.more','w')as out:
        for i,(l,k)in enumerate(zip(open(tag+'.final'),f),1):
            if k.startswith('null'):
                j,*o=map(int,l.split())
                for s in ([11],[11,10]):
                    if (last.L,last.BASE)!=(11,tuple(range(20,0,-2))+(1,)):
                        last.L=11
                        last.BASE=tuple(range(20,0,-2))+(1,)
                        last.expand.cache_clear()
                    c=find(data[j-1],o,s)
                    if not c and len(s)==2:c=last.search(data[j-1],o)
                    print(i,j,s,'ok' if c else 'open',time.process_time(),flush=True)
                    if c:
                        k=json.dumps(c,separators=(',',':'))+'\n'
                        break
            out.write(k)
