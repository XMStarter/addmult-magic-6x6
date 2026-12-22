#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
python3 -B extract.py
g++ -std=c++20 -O3 -march=native ../proofs/order.cpp -o order
g++ -std=c++20 -O3 -march=native intcheck.cpp -o intcheck
g++ -std=c++20 -O3 -march=native second.cpp -o second
test "$(wc -l <counts)" = 3
while read -r t n a b c; do
    echo "$t"
    test "$(wc -l <"$t.raw")" = "$n"
    ./order <"$t.raw" >"$t.orders" 2>"$t.log"
    test "$(wc -l <"$t.orders")" = "$a"
    gzip -dc "$t.proof.gz" >"$t.check"
    ./intcheck "$t.raw" "$t.orders" <"$t.check" >"$t.rest"
    test "$(wc -l <"$t.rest")" = "$b"
    gzip -dc "$t.second.gz" >"$t.check"
    ./second "$t.raw" "$t.rest" <"$t.check" >"$t.fin.orders"
    test "$(wc -l <"$t.fin.orders")" = "$c"
    cp "$t.raw" "$t.fin.grids"
    python3 -B validate.py "$t.fin"
done <counts
