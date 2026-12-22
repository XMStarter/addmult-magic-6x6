"""Fresh reference check on the smaller profile, no call to order or filter."""
from pathlib import Path
import resource
import subprocess
import sys
assert __debug__
d=Path(sys.argv[1]).resolve()
k='4433'
args=[d/(c+k) for c in 'gopl']
proc=subprocess.run([sys.executable,'-B',d/'checkfilter.py',*args],check=True,stdout=subprocess.PIPE)
assert proc.stdout==(d/('check'+k)).read_bytes()
used=resource.getrusage(resource.RUSAGE_CHILDREN)
print(k,proc.stdout.decode().strip(),f'CPU={used.ru_utime+used.ru_stime:.3f}s RSS_max={used.ru_maxrss} KiB')
