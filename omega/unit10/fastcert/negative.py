"""Small differential checks against checkfilter.py and invalid-stream tests."""
from pathlib import Path
from collections import Counter
import copy
import importlib.util
import itertools
import json
import random
import subprocess
import sys
import tempfile
assert __debug__
sys.dont_write_bytecode=True
here=Path(__file__).resolve().parent
data=Path(sys.argv[1]).resolve()
exe=here/('fastcert10' if len(sys.argv)<3 else sys.argv[2])
spec=importlib.util.spec_from_file_location('reference',data/'checkfilter.py')
ref=importlib.util.module_from_spec(spec)
spec.loader.exec_module(ref)
rng=random.Random(6311560)
stats=Counter()

def test(board,order,proof,left,ok,label,expect=None):
    for file,value in zip(files,[board,order,proof,left]):
        file.write_text(value)
    p=subprocess.run([exe,*files],capture_output=True,text=True)
    assert p.returncode==int(not ok),(p.returncode,p.stdout,p.stderr,label,board,order,proof[:256])
    if ok:
        assert p.stdout.endswith(' OK\n') and not p.stderr
        if expect: assert expect in p.stdout
    else:
        assert not p.stdout and p.stderr.startswith('ERROR '),p.stderr
        stats[p.stderr.rstrip().split(': ',1)[1]]+=1
    stats['accepted' if ok else 'rejected']+=1

def encode(node):
    return json.dumps(node,separators=(',',':'))+'\n'
def weights(node,f):
    if len(node)==12:return [f(z) for z in node]
    return [*node[:2],weights(node[2],f),weights(node[3],f)]
def first_leaf(node):
    while len(node)==4:node=node[2]
    return node

def trial(board,perm,node,label):
    cells=next(ref.boards([board]))
    order='1 10 '+' '.join(map(str,perm))+'\n'
    try:
        split=ref.analyse(cells,perm,node)
    except AssertionError:
        test(board,order,encode(node),'',False,label)
    else:
        expect='direct=0 split=1' if split else 'direct=1 split=0'
        test(board,order,encode(node),'',True,label,expect)

def one_profile(code):
    with (data/('g'+code)).open() as stream:
        boards=list(itertools.islice(stream,3000))
    with (data/('o'+code)).open() as orders,(data/('p'+code)).open() as proofs:
        records=[]
        for o,p in itertools.islice(zip(orders,proofs),3000):
            k,d,*perm=map(int,o.split())
            cert=json.loads(p)
            if k<=len(boards) and cert is not None:
                records.append((boards[k-1],perm,cert))
    for board,perm,cert in rng.sample(records,80):
        trial(board,perm,cert,'normal')
        trial(board,perm,weights(cert,lambda z:z*10**150),'huge')
        trial(board,perm,weights(cert,lambda z:-z),'negated')
        trial(board,rng.sample(range(10),10),cert,'new permutation')
        alt=copy.deepcopy(cert)
        first_leaf(alt)[rng.randrange(12)]+=rng.choice([-10,-1,1,7,10**33])
        trial(board,perm,alt,'perturbed')
    for board,perm,cert in rng.sample([r for r in records if len(r[2])==4],20):
        trial(board,perm,[*cert[:2],cert[3],cert[2]],'reversed')
        trial(board,perm,[*cert[:2],cert[2],[0]*12],'bad right branch')
    return next(t for t in records if len(t[2])==12)

with tempfile.TemporaryDirectory(dir=here) as dest:
    files=[Path(dest)/c for c in 'gopl']
    board,perm,leaf=one_profile('4433')
    one_profile('4333')
    for profile in ('3333','33333','333333','43333'):
        with (data/('g'+profile)).open() as src:
            for g in itertools.islice(src,40):
                trial(g,rng.sample(range(10),10),[rng.randrange(-2,3) for _ in range(12)],'other profiles')
    order='1 10 '+' '.join(map(str,perm))+'\n'
    proof=encode(leaf)
    at_limit=1000000//max(map(abs,leaf))
    for value in (1,at_limit,at_limit+1,1000000,1000001,10**210):
        good=weights(leaf,lambda z:z*value)
        branch=good
        for i in range(17):
            branch=[i%2,(i+1)%2,branch,good]
            if i in (0,8,9,10,16):trial(board,perm,branch,'depth boundary')
        branch[3]=[0]*12
        trial(board,perm,branch,'deep bad branch')
    test(board,order,' null \n',order,True,'null','left=1')
    test(board,'','','',True,'no orders','orders=0')
    test(board*2,order.replace('1 10 ','2 10 '),proof,'',True,'skip board','boards=2')
    test(board,order+order,proof+proof,'',True,'repeated index','orders=2')
    for bad in ['[0,0,'+proof.strip()+','+proof.strip()+']',
                '[0,10,'+proof.strip()+','+proof.strip()+']','null 0','true','0',
                '[]','[0,1,null,null]',proof.strip()+'xxx',proof.strip()[:-1],
                '[true,'+proof.split(',',1)[1],'[1.0,'+proof.split(',',1)[1],
                '[1e0,'+proof.split(',',1)[1],'[01,'+proof.split(',',1)[1]]:
        test(board,order,bad+'\n','',False,'invalid JSON or node')
    for g,o,p,l in [
       (board,order,'',''),(board,order,proof+proof,''),(board,order,proof,order),
       (board,order,'null\n',''),(board,order,'null\n',order.replace('1 10 ','2 10 ')),
       ('',order,proof,''),(board+'10 _\n',order,proof,''),(board,order+'1\n',proof,''),
       (board,order.replace('1 10 ','0 10 '),proof,''),(board,'1 10 '+'0 '*10+'\n',proof,''),
       (board.replace(' _ ',' 99999 '),order,proof,''),(board.replace(' _ ',' a '),order,proof,''),
       (board.replace(' _ ',' '+board.split()[1]+' '),order,proof,''),
       (board*2,order.replace('1 10 ','2 10 ')+order,proof*2,''),
       (board.replace(' _ ',' 7777 '),order,proof,'')]:
        test(g,o,p,l,False,'streams')
assert min(stats[k] for k in ('negative upper set','constant is not positive','negative linear term','negative quadratic term'))>0
print('accepted',stats['accepted'],'rejected',stats['rejected'])
for name,count in sorted(stats.items()):
    if name not in ('accepted','rejected'): print(count,name)
