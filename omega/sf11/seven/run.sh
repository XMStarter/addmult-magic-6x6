#!/bin/sh
set -eu
g++ -std=c++17 -O3 -march=native -Wall deep.cpp -o deep
./deep 7402 1300 12 <input >rerun.log
python3 -B check.py rerun.log "$@"
