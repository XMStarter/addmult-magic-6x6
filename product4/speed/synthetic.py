"""Incidence test. Integers serve as labels only. No arithmetic validity claimed."""
import random,struct,subprocess
rng=random.Random(310547)
total=0
for n in range(24):
 cells=rng.sample(range(1,501),36)
 A=[cells[j:j+6] for j in range(0,36,6)]
 lines=A+list(zip(*A))+[[A[i][i] for i in range(6)],[A[i][5-i] for i in range(6)]]
 lines=sorted([sorted(line) for line in lines],key=lambda t:t[-1])
 msg=struct.pack('=iQi',547,0,len(lines))+b''.join(struct.pack('=6H',*line) for line in lines)
 for binary in ('base','fast'):
  run=subprocess.run(['./'+binary,'0'],input=msg,capture_output=True,check=True)
  assert run.stdout.startswith(b'SOLVED S=')
  result=[int(x) for line in run.stdout.decode().splitlines()[1:] for x in line.split()]
  assert sorted(result)==sorted(cells)
  total+=1
print(total,'incidence tests passed')
