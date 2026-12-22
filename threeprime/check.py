"""Cross-check per-prime-triple counts and assignment of jobs."""
from pathlib import Path
import re
def parse(x):
 return {a:int(b) for a,b in re.findall(r'([A-Za-z0-9]+)=([0-9]+)',x)}
s=Path('stats.log').read_text().splitlines()
a=Path('audit.log').read_text().splitlines()
first=[x.split(' cpu=')[0] for x in a]
second=[x.split(' ',1)[1].split(' jobs=')[0] for x in s if x.startswith('support=')]+[next(x.split(' p1=')[0] for x in s if x.startswith('triples='))]
assert len(first)==52 and first==second
print('51 profiles match exactly')
jobs={parse(x)['support']:parse(x)['jobs'] for x in s if x.startswith('support=')}
wanted=parse(s[-1])
acc={k:0 for k in ('Ps','tuples','pairs','lines','p1','l1','p2','l2','p3','l3','calls','nodes','leaves')}
complete=set()
split=False
for k in ('3','2','1'):
 path=Path('log'+k)
 if not path.exists():continue
 assert not Path('sol'+k).read_text().strip()
 txt=path.read_text().splitlines()
 if not txt:continue
 if not txt[-1].startswith('triples='):
  print('checkpoint',path,txt[-1]);assert k=='1'
  split=True
  assert txt[0].startswith('support=1 ')
  assert txt[-1].split()[0] in ('progress','batch')
  start=int(txt[-1].split()[2])
  for extra in sorted(Path('.').glob('log1_part*')):
   assert not Path('sol'+extra.name[3:]).read_text().strip()
   block=extra.read_text().splitlines()
   assert block[0]==f'range={start}..{jobs[1]} (end excluded)'
   assert block[1].startswith('support=1 ')
   if block[-1].startswith('triples='):
    assert parse(block[-1])['leaves']==0
    assert block[-2].startswith(f'batch 1 {jobs[1]} of {jobs[1]} ')
    complete.add(1);start=jobs[1]
    print('tail complete',extra)
   else:
    assert block[-1].split()[0] in ('progress','batch')
    start=int(block[-1].split()[2])
    print('checkpoint',extra,block[-1])
  continue
 rec=parse(txt[-1])
 for key in acc:acc[key]+=rec[key]
 for x in txt:
  if x.startswith('support='):
   q=parse(x)
   assert q['jobs']==jobs[q['support']]
   if not q['jobs']:complete.add(q['support'])
  if x.startswith('batch '):
   _,i,t,_,z,*tail=x.split()
   i,t,z=map(int,(i,t,z));assert z==jobs[i]
   if t==z:
    assert i not in complete
    complete.add(i)
print('complete',len(complete),'out of',len(jobs))
if complete==jobs.keys():
 if not split:
  for k in ('Ps','tuples','pairs','lines','p1','l1','p2','l2','p3','l3'):assert acc[k]==wanted[k]
  print('full counts agree',acc)
 print('all jobs covered')
