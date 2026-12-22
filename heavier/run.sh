#!/bin/sh
set -eu
cd "$(dirname "$0")"
base=$(pwd)
tmp=$(mktemp -d)
trap 'rm -f "$tmp"/cover "$tmp"/repeat "$tmp"/order "$tmp"/found "$tmp"/rcases "$tmp"/types "$tmp"/masks "$tmp"/singles "$tmp"/grids "$tmp"/perms; rmdir "$tmp"' EXIT
cd "$tmp"
python3 -B "$base/setup.py"
for program in cover repeat order; do
    g++ -std=c++20 -O3 -march=native "$base/$program.cpp" -o "$program"
done
./cover <types >found
./repeat <singles >rcases
python3 -B "$base/fill.py"
cmp grids "$base/grids"
./order <grids >perms
cmp perms "$base/perms"
cd "$base"
python3 -B check.py
