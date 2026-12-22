#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")/.."
export OPENBLAS_NUM_THREADS=1 OMP_NUM_THREADS=1
g++ -std=c++20 -O3 -march=native search/fast.cpp -o fast
g++ -std=c++20 -O3 -march=native search/liftfast.cpp -o liftfast
./fast <all.orders >simple.new
./intcheck <simple.new >remaining.orders
./liftfast <remaining.orders >linear.out
python3 -B search/finish.py
python3 -B search/last.py
cp input finish.grids
cp remaining.orders finish.orders
python3 -B validate.py finish
