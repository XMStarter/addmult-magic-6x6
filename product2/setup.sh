#!/bin/bash
set -eu
cd "$(dirname "$0")"
g++ -std=c++20 -O3 candidates.cpp -o candidates
g++ -std=c++20 -O3 tighten2.cpp -o tighten2
./candidates 2000000000 547 2>candidate.log | awk '$1>1000000000' > products.dat
./tighten2 547 <products.dat >ranges.dat 2>range.log
wc -l products.dat ranges.dat
