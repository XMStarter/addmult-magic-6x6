#!/bin/bash
set -eu
cd "$(dirname "$0")"
g++ -std=c++20 -O3 -march=native -fno-strict-aliasing --param ggc-min-expand=12 --param ggc-min-heapsize=32768 run.cpp -o runner
g++ -std=c++20 -O3 audit.cpp -o audit
