#!/usr/bin/env bash
set -euo pipefail
ulimit -v 250000
cxx=(g++ -std=c++20 -O3 -march=native -mprefer-vector-width=512 -fopenmp-simd --param ggc-min-expand=25 --param ggc-min-heapsize=32768)
for f in "$@"; do
    case "$f" in
      cert|compact|mix|affinecheck) "${cxx[@]}" "$f.cpp" -lgmpxx -lgmp -o "$f" ;;
      *) "${cxx[@]}" "$f.cpp" -o "$f" ;;
    esac
done
