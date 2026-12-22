#!/bin/bash
set -euo pipefail
ulimit -v 190000
data="$(realpath "$1")"
cd "$(dirname "$0")"
time bash build.sh
time python3 -B compare.py "$data" 4433 4333 | tee compare.log
time python3 -B negative.py "$data" | tee negative.log
time g++ -std=c++20 -O3 -march=native -DFASTCERT_GMP_ONLY --param ggc-min-expand=12 --param ggc-min-heapsize=4096 fastcert10.cpp -lgmpxx -lgmp -o exact
time CHECKER=exact python3 -B compare.py "$data" 4433 4333 | tee exact.log
