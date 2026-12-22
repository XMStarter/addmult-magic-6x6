#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
file=${1:-../grids}
test "$(wc -l < "$file")" -eq 301225
g++ -std=c++20 -O2 -march=native chart.cpp -o chart
./chart 301225 < "$file" >actual3 2>actual3.log
cmp actual3 left3
echo OK
