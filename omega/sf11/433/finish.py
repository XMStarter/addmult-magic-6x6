"""Merging of the certificates and completion of the remaining cases."""
from repair import *
from pathlib import Path
import gzip

def run():
    data=[parse(l) for l in open('input')]
    orders=Path('orders').read_text().splitlines()
    proof=Path('fastproof').read_text().splitlines()
    assert len(orders)==len(proof)
    for path in ['sproof','deep.out']:
        for line in open(path):
            p,s=line.split()
            assert proof[int(p)-1]=='null'
            proof[int(p)-1]=s
    for line,s in zip(open('nolow'),open('liftproof'),strict=True):
        if s.strip()=='null':continue
        pos=int(line.split()[0])
        assert proof[pos-1]=='null'
        proof[pos-1]=s.strip()
    extra=Path('extra')
    if extra.exists():
        for l in extra.read_text().splitlines():
            p,s=l.split();proof[int(p)-1]=s
    more=Path('more')
    if more.exists():
        for l in more.read_text().splitlines():
            p,s=l.split();proof[int(p)-1]=s
    print(len(data),len(proof),'remaining',proof.count('null'),flush=True)
    stats=Counter()
    prev=None
    last=0
    with extra.open('a') as log:
        for i,s in enumerate(proof):
            if s!='null':continue
            g,k,*order=map(int,orders[i].split())
            cells=data[g-1]
            cert=None
            if prev and g==last:
                try:
                    verify(cells,order,prev)
                    cert=prev
                except AssertionError:pass
            if not cert:cert=solve(cells,order)
            if not cert:cert=repair(cells,order)
            stats[len(cert or [])]+=1
            if cert:
                verify(cells,order,cert)
                proof[i]=json.dumps(cert,separators=(',',':'))
                print(i+1,proof[i],file=log,flush=True)
                prev=cert;last=g
            else:print('open',i+1,g,flush=True)
            if sum(stats.values())%25==0:print(i+1,g,stats,time.process_time(),flush=True)
    print(stats,time.process_time())
    with gzip.open('proof.gz','wt') as out:
        for s in proof:print(s,file=out)

if __name__=='__main__':run()
