"""Two variants of the search for weights before the general solver."""
import os,subprocess,sys
from pathlib import Path
def prefilter(tag):
    root=Path(__file__).resolve().parents[1]
    raw=Path(tag+'.raw')
    orders=Path(tag+'.final').read_text().splitlines(True)
    pos=list(range(len(orders)))
    ans=['null\n']*len(pos)
    print(tag,'total',len(pos),end=' ',flush=True)
    for name,args in [('bound',[]),('mixplus',['3'])]:
        if not pos:break
        exe=root/name
        text=''.join(orders[k]for k in pos)
        result=subprocess.run([exe,raw,*args],input=text,text=True,capture_output=True,check=True)
        proof=result.stdout.splitlines(True)
        assert len(proof)==len(pos)
        for k,r in zip(pos,proof):ans[k]=r
        pos=[k for k in pos if ans[k].startswith('null')]
        print(name,len(pos),end=' ',flush=True)
    print(flush=True)
    Path(tag+'.pref').write_text(''.join(ans))
if __name__=='__main__':
    for tag in sys.argv[1:]:prefilter(tag)
