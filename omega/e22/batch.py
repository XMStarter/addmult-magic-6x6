"""Look for integer certificates only. The independent proof checker uses cert.py."""
from repair import *
from pathlib import Path
import os
if __name__=='__main__':
    stop=int(sys.argv[1])
    target=Path('proof')
    if target.exists():
        entries=target.read_text().splitlines()
        for v in entries: json.loads(v)
    else:entries=[]
    print('start',len(entries),stop,flush=True)
    t=time.process_time();h=Counter()
    with target.open('a') as f:
        for i,(k,g,o) in enumerate(variants(),1):
            if i<=len(entries):continue
            if i>stop:break
            W=build(g,o)
            r=None
            for u,method in ((0,''),(1,''),(1,'highs-ds'),(1,'highs-ipm'),(2,'highs-ds')):
                r=lp(W,u) if not method else repair(W,u,method)
                if r:
                   try:check(g,o,r)
                   except AssertionError:
                       r=None
                       continue
                   h[u]+=1;break
            if not r:
                h[-1]+=1;print('miss',i,k,flush=True)
            print(json.dumps(r,separators=(',',':')),file=f,flush=True)
            if i%500==0:print(i,h,time.process_time()-t,flush=True)
        print('end',h,time.process_time()-t,flush=True)
