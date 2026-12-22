#!/bin/bash
set -eu
cd "$(dirname "$0")"
ulimit -v 190000
g++ -std=c++20 -O3 -march=native -Wall -Wextra -Wpedantic --param ggc-min-expand=12 --param ggc-min-heapsize=4096 fastcert10.cpp -lgmpxx -lgmp -o fastcert10
