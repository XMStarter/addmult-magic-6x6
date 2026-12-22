#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
file=${1:-../grids}
test "$(wc -l < "$file")" -eq 301225
test "$(wc -l < left3)" -eq 22387
g++ -std=c++20 -O2 -march=native tight.cpp -o tight
awk 'NR==FNR{x[$1]=1;next} FNR in x' left3 "$file" | ./tight 22387 >sub 2>actual-tight.log
awk 'NR==FNR{x[$1]=1;next} FNR in x' sub left3 >actual3t
cmp actual3t left3t
echo OK
