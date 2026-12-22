#!/bin/sh
set -eu
cd "$(dirname "$0")"
catalog=${1:-../catalog}
if [ ! -f "$catalog" ] && [ -f ../sf11/catalog ]; then catalog=../sf11/catalog; fi
python3 extract.py <"$catalog" |awk '{print 11,$0}' >input.check
cmp input input.check
g++ -std=c++20 -O3 -march=native -fno-strict-aliasing order.cpp -o order
./order <input.check >orders.check 2>order.check
cmp orders orders.check
python3 check.py
