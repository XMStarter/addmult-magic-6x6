#!/bin/sh
set -eu
cd "$(dirname "$0")"
tmp=$(mktemp -d)
trap 'rm -f "$tmp/anchor" "$tmp/p" "$tmp/s"; rmdir "$tmp"' EXIT
g++ -std=c++20 -O3 -march=native anchor.cpp -o "$tmp/anchor" -lgmpxx -lgmp
"$tmp/anchor" >"$tmp/p" 2>results18.log
"$tmp/anchor" 50000 >"$tmp/s" 2>results50k.log
test ! -s "$tmp/p"
test ! -s "$tmp/s"
python3 control.py
python3 small.py
