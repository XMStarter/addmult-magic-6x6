#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
ten="${1:-../ten}"
if [ ! -f "$ten/grids" ] && [ "$#" = 0 ]; then ten=../o10; fi
python3 sample.py "$ten/grids" >sample 2>profile
g++ -std=c++20 -O3 -march=native -fno-strict-aliasing "$ten/order.cpp" -o order
./order <sample >old 2>baseline
g++ -std=c++20 -O3 -march=native filter.cpp -o filter
./filter sample - 0 <old >left0 2>log0
./filter sample proof1 1 <old >left1 2>log1
./filter sample proof2 2 300 <old >left2 2>log2
cat log0 log1 log2
python3 checkfilter.py sample old proof1 left1 | tee verified1
python3 checkfilter.py sample old proof2 left2 | tee verified2
