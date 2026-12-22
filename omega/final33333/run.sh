#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
g=../unit10/g33333
l=../unit10/l33333
g++ -std=c++20 -O3 -march=native ../final4333/speed.cpp -lgmpxx -lgmp -o speed
g++ -std=c++20 -O3 -march=native -mprefer-vector-width=512 -fopenmp-simd compact.cpp -lgmpxx -lgmp -o compact
: >empty
./speed "$g" empty <"$l" >trial
python3 -B finish.py trial
python3 -B extra.py trial
./compact "$g" deep trial <"$l" >deep
cat deep >>trial
python3 -B scaled.py trial
sort --buffer-size=24M --parallel=1 -nk1 trial -o trial
gzip -n -3 -c trial >trial.gz
sed 's/proof\.gz/trial.gz/' check.py | python3
