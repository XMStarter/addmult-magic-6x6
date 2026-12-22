#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
test "$(wc -l <orders)" = 102232
test "$(wc -l <proof)" = 102232
export OPENBLAS_NUM_THREADS=1 OMP_NUM_THREADS=1
python3 -B special.py >finalmix.log
python3 -B fixes.py >finalfix.log
python3 -B complete.py >full3.log
python3 -B last.py
python3 -B checkextra.py --all >checked
cat checked
