#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
mkdir -p work
python3 -B extract.py
for src in order intcheck second; do
    g++ -std=c++20 -O3 -march=native --param ggc-min-expand=12 --param ggc-min-heapsize=1024 "$src.cpp" -o "${src##*/}"
done
test "$(wc -l <counts)" = 24
k=0
s=work/part
while read -r tag n a b c; do
    test "$tag" = "$(printf 'b%02d' "$k")"
    k=$((k+1))
    echo "$tag"
    raw="work/$tag.raw"
    test "$(wc -l <"$raw")" = "$n"
    ./order <"$raw" >"$s.orders" 2>"work/$tag.order.log"
    test "$(wc -l <"$s.orders")" = "$a"
    gzip -dc "$tag.proof.gz" >"$s.check"
    ./intcheck "$raw" "$s.orders" <"$s.check" >"$s.rest"
    test "$(wc -l <"$s.rest")" = "$b"
    gzip -dc "$tag.second.gz" >"$s.check"
    ./second "$raw" "$s.rest" <"$s.check" >"$s.last.orders"
    test "$(wc -l <"$s.last.orders")" = "$c"
    cp "$raw" "$s.last.grids"
    cp "$tag.fin.gz" "$s.last.gz"
    python3 -B validate.py "$s.last"
done <counts
test "$k" = 24
