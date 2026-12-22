#!/bin/sh
set -eu
cd "$(dirname "$0")"
tmp=$(mktemp -d)
trap 'rm -f "$tmp"/sets "$tmp"/join "$tmp"/solutions "$tmp"/orders "$tmp"/survive; rmdir "$tmp"' EXIT
python3 sets.py >"$tmp/sets"
cmp "$tmp/sets" boards2
g++ -std=c++20 -O3 -march=native independent/join.cpp -o "$tmp/join"
"$tmp/join" <boards2 >"$tmp/solutions"
cmp "$tmp/solutions" independent/solutions
g++ -std=c++20 -O3 -march=native -fno-strict-aliasing orders.cpp -o "$tmp/orders"
"$tmp/orders" 1 11131 <independent/solutions >"$tmp/survive"
cmp "$tmp/survive" survive
python3 -B cert.py
