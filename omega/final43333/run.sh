#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
g=../unit10/g43333
l=../unit10/l43333
g++ -std=c++20 -O3 -march=native ../final4333/speed.cpp -lgmpxx -lgmp -o speed
./speed "$g" <"$l" >trial
./speed "$g" trial <"$l" >second
cat second >>trial
python3 -B tail.py trial 3 180
python3 -B pair.py trial
sort -nk1 trial | gzip -n -9 >trial.gz
sed 's/proof\.gz/trial.gz/' check.py | python3
