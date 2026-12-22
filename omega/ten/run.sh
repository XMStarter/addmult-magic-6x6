#!/bin/sh
set -eu
cd "$(dirname "$0")"
g++ -std=c++20 -O3 -march=native full.cpp -o run
./run 1 1 >grids.check 2>catalogue.check
cmp grids grids.check
g++ -std=c++20 -O3 -march=native extract.cpp -o extract
./extract <grids.check >extract.check
cmp extract.log extract.check
python3 peakcheck.py
g++ -std=c++20 -O3 -march=native -fno-strict-aliasing order.cpp -o order
./order <peak >orders.check 2>order.check
cmp orders orders.check
python3 verify.py
