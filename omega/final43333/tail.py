"""Completion of the hard cases after two passes of speed.cpp."""
import os,sys
from pathlib import Path
os.environ['PROFILE']='43333'
sys.path.insert(1,str(Path(__file__).resolve().parent.parent/'final4333'))
from seek import *
from check import verify
def hunt(i,L,b,depth):
    j,k,*o=orders[i]
    if L<10 and b[-1]==2 and o[-1]==9:
        parity={sum(9 in g[j-1][pos]for pos in line)%2 for line in lines}
        if len(parity)>1:return ['parity']
    for d in [4,3,2]:
        z=solve(i,L,b,degree=d,modes=(1,0,2))
        if z:return z
    if depth<=0 or L==0:return
    # The first branch fixes the smallest remaining prime.
    lo=hunt(i,L-1,b,depth-1)
    if not lo:return
    p=b[L-1]+1
    while any(p%v==0 for v in range(2,p)):p+=1
    newb=tuple(range(p+2*L-2,p-1,-2))+b[L:]
    hi=hunt(i,L,newb,depth-1)
    if hi:return ['min',lo,hi]
if __name__=='__main__':
    out=Path(sys.argv[1])
    known={int(l.split()[0])for l in out.open()}
    solved=left=0
    with out.open('a')as f:
        for i,(j,k,*o) in enumerate(orders):
            if i+1 in known:continue
            z=hunt(i,10,B,int(sys.argv[2]))
            if z:
                verify(g[j-1],o,z)
                print(i+1,json.dumps(z,separators=(',',':')),file=f,flush=True)
                solved+=1
            else:
                print('open',i+1,j,time.process_time(),flush=True)
                left+=1
            if time.process_time()>float(sys.argv[3]):break
    print('solved',solved,'left',left,time.process_time())
