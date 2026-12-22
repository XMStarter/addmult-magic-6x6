#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
g=../unit10/g4333
l=../unit10/l4333
g++ -std=c++20 -O3 -march=native speed.cpp -lgmpxx -lgmp -o speed
./speed "$g" <"$l" >trial
python3 seek.py 2 trial 120
./speed "$g" trial <"$l" >lifted
cat lifted >>trial
python3 seek.py 3 trial 120
python3 seek.py 4 trial 120
python3 odd.py trial
sort -nk1 trial | gzip -n -9 >trial.gz
sed 's/proof\.gz/trial.gz/' check.py | python3
