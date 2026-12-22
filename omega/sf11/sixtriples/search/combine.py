from pathlib import Path
import sys,json
tag=sys.argv[1]
a=open(tag+'.shift');b=open(tag+'.cut');c=open(tag+'.lift')
q={}
for line in open(tag+'.compact'):
    i,v=line.split()
    rows=[[0]*12 for _ in range(12)]
    used=set()
    for j,*w in json.loads(v):
        assert len(w)==12 and 0<=j<12 and j not in used
        used.add(j)
        rows[j]=w
    q[int(i)]=json.dumps([7,rows],separators=(',',':'))+'\n'
k=0
with open(tag+'.second','w')as f:
    for s in a:
        if s.startswith('null'):
            s=next(b)
            if not s.startswith('null'):
                v=json.loads(s)
                if len(v)==4:s='[6,'+s.strip()+']\n'
                else:
                    assert len(v)==12
                    s=json.dumps([1,[-sum(v),*v[:10],0,*v[10:]]],separators=(',',':'))+'\n'
        if s.startswith('null'):s=next(c)
        if s.startswith('null'):
            k+=1
            s=q.get(k,s)
        f.write(s)
assert not b.readline() and not c.readline() and max(q,default=0)<=k
