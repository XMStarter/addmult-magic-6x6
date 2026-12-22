#!/bin/bash
set -eu
cd "$(dirname "$0")"
python3 pick.py three/left3 >both
test "$(wc -l <both)" -eq 17009
g++ -std=c++20 -O3 -march=native -fno-strict-aliasing fastorder.cpp -o fastorder
./fastorder <both >again 2>again.log
cmp again survive
