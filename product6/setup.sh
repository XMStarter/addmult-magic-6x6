#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
g++ -std=c++20 -O3 candidates.cpp -o candidates
g++ -std=c++20 -O3 tighten2.cpp -o tighten2
./candidates 6000000000 556 2>candidate.log | awk '$1>5000000000' > products.dat
./tighten2 556 <products.dat >ranges.dat 2>range.log
wc -l products.dat ranges.dat
