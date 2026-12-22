#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"
if (($#)); then python3 -B source.py "$1"; fi
bash build.sh order cert affinecheck
./order <grids >orders 2>orders.now
gzip -dc proof2.gz >proof2
gzip -dc left.gz >left
./cert grids orders proof2 left |tee checked2.now
cmp checked2.now checked2
gzip -dc proof.gz >completed
./affinecheck grids left completed extra |tee checked.affine.now
cmp checked.affine.now checked.affine
python3 -B extra.py |tee checked.extra.now
cmp checked.extra.now checked.extra
