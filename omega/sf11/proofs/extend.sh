#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
python3 -B runner.py
g++ -std=c++20 -O3 -march=native order.cpp -o order
chart_source="${1:-../../square11/chart.cpp}"
g++ -std=c++20 -O3 -march=native "$chart_source" -o chart
for t in three plus; do
    ./chart "$(wc -l < "$t.raw")" <"$t.raw" >"$t.actual" 2>"$t.l3"
    cmp "$t.left" "$t.actual"
    awk 'NR==FNR{take[$1]=1;next}FNR in take{print 11,$0}' "$t.left" "$t.raw" >"$t.grids"
    ./order <"$t.grids" >"$t.orders" 2>"$t.ll"
    python3 -B verify.py "$t"
done
