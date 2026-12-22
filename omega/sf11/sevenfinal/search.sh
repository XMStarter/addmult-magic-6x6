#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"
bash build.sh order cert accelerate compact
g++ -std=c++20 -shared -fPIC -O3 -march=native -mprefer-vector-width=512 -fopenmp-simd inverse.cpp -o inverse.so
mkdir -p rediscovery
cp grids profile rediscovery/
cd rediscovery
../order <grids >orders 2>order.log
../accelerate grids proof2 1 <orders >left
../cert grids orders proof2 left
gzip -n -3 -c left >left.gz
gzip -n -3 -c proof2 >proof2.gz
../compact grids <left >trial
../compact grids refine trial <left >refined
cat refined >>trial
if test "$(wc -l <trial)" -ne "$(wc -l <left)"; then
   python3 -B ../adapt.py trial
fi
sort --buffer-size=24M --parallel=1 -nk1 trial -o trial
gzip -n -3 -c trial >proof.gz
python3 -B ../check.py
