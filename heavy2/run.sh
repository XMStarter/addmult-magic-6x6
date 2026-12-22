#!/bin/sh
set -eu
cd "$(dirname "$0")"
base=$(pwd)
tmp=$(mktemp -d)
trap 'rm -f "$tmp"/cover "$tmp"/repeat "$tmp"/order "$tmp"/found "$tmp"/rcases "$tmp"/types "$tmp"/masks "$tmp"/singles "$tmp"/g9 "$tmp"/g10 "$tmp"/g11 "$tmp"/p9 "$tmp"/p10 "$tmp"/p11; rmdir "$tmp"' EXIT
cd "$tmp"
python3 -B "$base/setup.py"
for p in cover repeat order; do
    g++ -std=c++20 -O3 -march=native "$base/$p.cpp" -o "$p"
done
./cover <types >found
./repeat <singles >rcases
python3 -B "$base/fill.py"
for k in 9 10 11; do
    cmp "g$k" "$base/g$k"
    if test "$k" = 11 && ! test -f "$base/proof11"; then
        continue
    fi
    ./order <"g$k" >"p$k"
    cmp "p$k" "$base/p$k"
    (cd "$base"; python3 -B fastcheck.py "$k")
done
