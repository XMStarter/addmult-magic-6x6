"""Assembly of work/bNN.cert.{gz,grids,orders} for the parts in which work/bNN.more still has a null.
A null record is replaced by ["two_adic"] if the row of the scheme is in result/work/two_adic.ok.
Run from the sixtriples working directory: bash result/two_adic/run.sh && python3 -B result/two_adic/mkcert.py"""
import sys,gzip,shutil
from pathlib import Path
if not __debug__:raise RuntimeError('No python -O')
root=Path(__file__).resolve().parents[1]
sys.path.insert(0,str(root))
from validate import check,two_adic_ok
ok=two_adic_ok()
assert len(ok)==6
done=set()
for tag in ['b16','b25','b43','b57','b64','b78']:
    w='work/'+tag
    raw=Path(w+'.raw').read_text().splitlines()
    fin=Path(w+'.final').read_text().splitlines()
    more=Path(w+'.more').read_text().splitlines()
    assert len(fin)==len(more)==int(Path(w+'.count').read_text().split()[4])
    out=[];used=0
    for o,l in zip(fin,more):
        if l.strip()=='null':
            line=' '.join(raw[int(o.split()[0])-1].split())
            assert line in ok,(tag,o)
            done.add(line)
            l='["two_adic"]';used+=1
        out.append(l)
    assert used==1
    new=w+'.cert'
    shutil.copyfile(w+'.raw',new+'.grids')
    shutil.copyfile(w+'.final',new+'.orders')
    with gzip.open(new+'.gz','wb',compresslevel=5)as f:f.write(('\n'.join(out)+'\n').encode())
    check(new)
assert done==ok
