#!/bin/bash
set -eu
cd "$(dirname "$0")"
g++ -std=c++20 -O3 -march=native -fno-strict-aliasing full.cpp -o full
./full 0 143884 >sol2000 2>log2000
