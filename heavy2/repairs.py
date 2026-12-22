from split import *
from check import verify
import os

def patch(k,target,cachename):
    data=[parse(l) for l in open('g%d'%k)]
    pre=[raw(r) for r in data]
    D={}
    if os.path.exists(cachename):
        D={int(l.split()[0]):l.split()[1] for l in open(cachename)}
    with open(cachename,'a') as f,open('proof%d'%k,'w') as proof:
        for i,(l,c) in enumerate(zip(open('p%d'%k),open(target)),1):
            if c.startswith('null'):
                j,*o=map(int,l.split())
                if i not in D:
                    w=split(build(pre[j-1],o),k)
                    if w:verify(data[j-1],o,w)
                    D[i]=json.dumps(w,separators=(',',':'))
                    print(i,D[i],file=f,flush=True)
                    print(i,'split',w[:2] if w else 'failed',time.process_time(),flush=True)
                c=D[i]+'\n'
            proof.write(c)
if __name__=='__main__':patch(int(sys.argv[1]),sys.argv[2],sys.argv[3])
