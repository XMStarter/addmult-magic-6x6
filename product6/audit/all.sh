#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
ulimit -v 480000
bash basic.sh 2>&1 | tee report
g++ -std=c++20 -O3 -march=native allproducts.cpp -lgmp -o allproducts
./allproducts ../products.dat | tee allproducts.log
g++ -std=c++20 -O3 -march=native intervals.cpp -o intervals
./intervals ../products.dat ../ranges.dat 2>&1 | tee interval.log
bash quint.sh 2>&1 | tee quint.log
bash safe.sh | tee safe.log
