"""Verify the reduction to 2,494 rows against the upstream seven-triple result."""
import sys
from pathlib import Path
if not __debug__:
    raise RuntimeError('Python -O disables assertions')
if len(sys.argv)!=2:
    raise SystemExit('python3 -B source.py SEVEN')
src=Path(sys.argv[1])
rows=(src/'input').read_text().splitlines()
ids=list(map(int,(src/'joint.ids').read_text().split()))
assert len(rows)==7402 and len(ids)==2494 and ids==sorted(set(ids))
assert 1<=ids[0]<=ids[-1]<=len(rows)
data=Path('grids').read_text().splitlines()
assert data==['11 '+rows[i-1]for i in ids]
print('Input mapping verified',len(data))
