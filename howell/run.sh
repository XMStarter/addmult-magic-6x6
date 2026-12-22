#!/bin/sh
set -eu
cd "$(dirname "$0")"
tmp=$(mktemp -d)
trap 'rm -f "$tmp/order" "$tmp/perm.txt" "$tmp/cases.h"; rmdir "$tmp"' EXIT
cp cases.h "$tmp/"
python3 -B designs.py
cmp "$tmp/cases.h" cases.h
g++ -std=c++20 -O3 -march=native order.cpp -o "$tmp/order"
"$tmp/order" >"$tmp/perm.txt"
cmp "$tmp/perm.txt" perm.txt
python3 -B check.py
