import os,sys,json
from pathlib import Path
from verify import parse
from whole import convert
from importlib.util import spec_from_file_location,module_from_spec
base=Path('../sf11/proofs')
sys.path[:0]=[str(base),str(base/'search')]
spec=spec_from_file_location('symbol_check',base/'verify.py')
module=module_from_spec(spec);spec.loader.exec_module(module)
def data(g,o):
    cells=[tuple(map(int,c))for c in g]
    return (11,convert_numeric(cells),[c for c in cells if len(c)>2]),[10]+o
def convert_numeric(X):
    return [X[j:j+6] for j in range(0,36,6)]+[X[j::6]for j in range(6)]+[X[::7],X[5:31:5]]
def verify_special(g,o,w):
    system,v=data(g,o)
    assert w[0]=='mixed' and len(w)==3
    module.mixed(system,v,w[1],w[2])
if __name__=='__main__':
    import lift_lp
    from generate import reconstruct
    P=Path('more')
    known={int(l.split()[0])for l in P.read_text().splitlines()}if P.exists()else set()
    grids=[parse(l)for l in open('input')]
    labels=Path('orders').read_text().splitlines()
    with P.open('a') as f:
        for x in open('progress.log'):
            if not x.startswith('open '):continue
            p,i=map(int,x.split()[1:])
            if p in known:continue
            j,k,*o=map(int,labels[p-1].split())
            assert i==j and k==10 and sorted(o)==list(range(10))
            s,v=data(grids[i-1],o)
            cert=lift_lp.solve(s,v) or reconstruct(s,v)
            if cert:
                w=json.dumps(cert,separators=(',',':'))
                verify_special(grids[i-1],o,json.loads(w))
                print(p,w,file=f,flush=True)
                print('ok',p,flush=True)
            else:print('miss',p,flush=True)
