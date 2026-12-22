#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
python3 -B extract.py
g++ -std=c++20 -O3 -march=native order.cpp -o order
./order <two.grids >two.orders 2>two.log
python3 -B verify.py two
chart_source="${1:-../../square11/chart.cpp}"
g++ -std=c++20 -O3 -march=native "$chart_source" -o chart
./chart 40 <all40 >actual40 2>chart.log
cmp left40 actual40
awk 'NR==FNR{take[$1]=1;next}FNR in take{print 11,$0}' left40 all40 >five.grids
./order <five.grids >five.orders 2>five.log
python3 -B verify.py five
