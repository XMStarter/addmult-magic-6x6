#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
python3 -B - <<'PY'
from pathlib import Path
C=Path('../catalog').read_text().splitlines()
V=[' '.join(l.split()[4:])for l in C if l.split()[0]=='333']
assert len(V)==831
Path('all.raw').write_text('\n'.join(V)+'\n')
PY
chart_source="${1:-../../square11/chart.cpp}"
g++ -std=c++20 -O3 -march=native "$chart_source" -o chart
./chart 831 <all.raw >actual.left 2>chart.log
cmp all.left actual.left
awk 'NR==FNR{take[$1]=1;next}FNR in take{print 11,$0}' all.left all.raw >input
g++ -std=c++20 -O3 -march=native ../proofs/order.cpp -o order
./order <input >all.orders 2>order.log
g++ -std=c++20 -O3 -march=native intcheck.cpp -o intcheck
gzip -dc all.gz | ./intcheck >left.orders
cp input left.grids
python3 -B validate.py left
