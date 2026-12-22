from repair import *
from pathlib import Path
import itertools
def hi(data,order):
    forms=problem(data,order)
    W,h,ix=matrix(forms,data)
    b=W.shape[1];labels=mapper(3)[0]
    for el in [list(range(10)),list(range(55))]:
        mult=[labels[i] for i in el] if len(el)==55 else [(i,i)for i in el]
        d={}
        Z=np.zeros((1000,len(mult),b),dtype=np.int32)
        for i,v in enumerate(mult):
            for j,u in enumerate(labels):
                key=tuple(sorted(v+u))
                Z[d.setdefault(key,len(d)),i]=W[j]
        V=Z[:len(d)].reshape(len(d),-1)
        print('size',V.shape,time.process_time(),flush=True)
        proof=find(V,b,len(mult))
        if proof:return [mult,proof]
if __name__=='__main__':
    grids=[parse(l)for l in open('input')]
    labels=Path('orders').read_text().splitlines()
    extra=Path('quart')
    known={int(l.split()[0])for l in extra.read_text().splitlines()}if extra.exists()else set()
    with extra.open('a') as f:
        for x in open('progress.log'):
            if not x.startswith('open '):continue
            p,i=map(int,x.split()[1:])
            if p in known or p==8871:continue
            j,k,*o=map(int,labels[p-1].split())
            assert i==j and k==10 and sorted(o)==list(range(10))
            out=hi(grids[i-1],o)
            if out:
                print(p,json.dumps(out,separators=(',',':')),file=f,flush=True)
                print('ok',p,time.process_time(),flush=True)
            else:print('open',p,time.process_time(),flush=True)
