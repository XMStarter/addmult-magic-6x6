#!/bin/sh
set -eu
cd "$(dirname "$0")"
export OMP_NUM_THREADS=1 OPENBLAS_NUM_THREADS=1
for f in order fast split liftfast deep; do
    g++ -std=c++20 -O3 -march=native -fno-strict-aliasing "$f.cpp" -o "$f"
done
sh stages.sh
python3 -B finish.py >progress.log
if grep -q '^open ' progress.log; then
    python3 -B last.py >last.log
    python3 -B finish.py >final.log
fi
python3 -B check.py
