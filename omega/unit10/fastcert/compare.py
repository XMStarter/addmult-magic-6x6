"""Compare the C++ checker output against existing checkfilter.py reports."""
import os
import resource
import subprocess
import sys
from pathlib import Path
assert __debug__
exe = Path(__file__).with_name(os.getenv('CHECKER','fastcert10')).resolve()
directory = Path(sys.argv[1])
for k in sys.argv[2:]:
    expected = (directory / ('check' + k)).read_bytes()
    args = [directory / (name+k) for name in 'gopl']
    before = resource.getrusage(resource.RUSAGE_CHILDREN)
    result = subprocess.run([exe, *args], stdout=subprocess.PIPE, check=True)
    after = resource.getrusage(resource.RUSAGE_CHILDREN)
    assert result.stdout == expected, (result.stdout,expected)
    elapsed=after.ru_utime+after.ru_stime-before.ru_utime-before.ru_stime
    print(k,result.stdout.decode().strip(),f'CPU={elapsed:.3f}s RSS_max={after.ru_maxrss} KiB',flush=True)
