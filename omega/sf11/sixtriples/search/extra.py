"""Further search with all pairwise products of the gaps."""
import gzip,json,shutil,subprocess,sys
from pathlib import Path
root=Path(__file__).resolve().parents[1]
sys.path.insert(0,str(root))
from hard import verify
from validate import check
import clean
def finish(tag):
    new=tag+'.cert'
    if Path(new+'.gz').is_file():return
    rows=Path(tag+'.more').read_text().splitlines()
    orders=Path(tag+'.final').read_text().splitlines()
    assert len(rows)==len(orders)
    grids=[tuple(tuple(int(c,11)for c in a.replace('_',''))for a in line.split()[1:]) for line in open(tag+'.raw')]
    clean.g.clear()
    clean.g.update(enumerate(grids))
    unresolved=[i for i,t in enumerate(rows)if t=='null']
    print('extra',tag,len(unresolved),flush=True)
    mask=Path(tag+'.mask')
    mask.write_text(''.join(f'{i+1} x\n'for i,v in enumerate(rows)if v!='null'))
    run=subprocess.run([root/'compact',tag+'.raw','refine',mask],input=Path(tag+'.final').read_text(),capture_output=True,check=True,text=True)
    direct={int(j)-1:json.loads(s)for j,s in (l.split()for l in run.stdout.splitlines())}
    clean.orders.clear()
    for i in unresolved:
        clean.orders[i]=list(map(int,orders[i].split()))
        j,*o=clean.orders[i]
        z=direct.get(i)
        if z is None:z=clean.branch(i,11,clean.B)
        print('extra result',tag,i+1,bool(z),flush=True)
        if z:
            verify(grids[j-1],o,z)
            rows[i]=json.dumps(['dense',z],separators=(',',':'))
            Path(tag+'.extra').write_text('\n'.join(rows)+'\n')
    if 'null' in rows:
        print('unresolved',tag,[i+1 for i,t in enumerate(rows)if t=='null'],flush=True)
        return
    shutil.copyfile(tag+'.raw',new+'.grids')
    shutil.copyfile(tag+'.final',new+'.orders')
    with gzip.open(new+'.gz','wt',compresslevel=5)as out:
        out.write('\n'.join(rows)+'\n')
    check(new)
if __name__=='__main__':
    for t in sys.argv[1:]:finish(t)
