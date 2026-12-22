"""Completion of the set of integer certificates for one or several parts."""
from pathlib import Path
import sys,shutil,gzip,time,runpy,gc,resource
root=Path(__file__).resolve().parents[1]
sys.path.insert(0,str(root))
from validate import check
def stage(src,tag):
    sys.argv=[src,tag]
    runpy.run_path(str(root/'search'/(src+'.py')),run_name='__main__')
    gc.collect()
def lines(path):
    with open(path)as f:
        return sum(1 for _ in f)
def holes(path):
    with open(path)as f:
        return [i for i,l in enumerate(f,1)if l.startswith('null')]
def finish(tag,more=False):
    n=lines(tag+'.final')
    print('start',tag,n,time.process_time(),flush=True)
    stage('repair',tag)
    path=tag+'.rem1'
    if holes(path):
        stage('last',tag)
        path=tag+'.ans'
    if more and holes(path):
        stage('more',tag)
        path=tag+'.more'
    assert lines(path)==n
    if holes(path):
        print('open',tag,holes(path),time.process_time(),flush=True)
        return
    new=tag+'.cert'
    shutil.copyfile(tag+'.raw',new+'.grids')
    shutil.copyfile(tag+'.final',new+'.orders')
    with gzip.open(new+'.gz','wb',compresslevel=5)as out:
        out.write(Path(path).read_bytes())
    check(new)
    print('done',tag,n,time.process_time(),resource.getrusage(resource.RUSAGE_SELF).ru_maxrss,flush=True)
if __name__=='__main__':
    args=sys.argv[1:]
    for tag in args:
        if tag!='--more':finish(tag,'--more'in args)
