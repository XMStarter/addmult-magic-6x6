#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
g=../unit10/g333333
l=../unit10/l333333
g++ -std=c++20 -O3 -march=native -mprefer-vector-width=512 -fopenmp-simd ../final33333/compact.cpp -lgmpxx -lgmp -o compact
./compact "$g" <"$l" >trial
./compact "$g" refine trial <"$l" >refined
cat refined >>trial
python3 -B scaled.py trial
python3 -B finish.py trial
sort --buffer-size=24M --parallel=1 -nk1 trial -o trial
gzip -n -3 -c trial >trial.gz
sed 's/proof\.gz/trial.gz/' check.py | python3
