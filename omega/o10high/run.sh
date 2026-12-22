#!/bin/sh
set -eu
cd "$(dirname "$0")"
base=${1:-../ten}
python3 select.py <"$base/grids" >input.check
cmp input input.check
g++ -std=c++20 -O3 -march=native -fno-strict-aliasing "$base/order.cpp" -o order
./order <input.check >orders.check 2>order.check
cmp orders orders.check
python3 check.py
