#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
mkdir -p work
python3 -B extract.py
test "$(wc -l <work/three)" = 1325
test "$(wc -l <work/two)" = "$(wc -l <two.ids)"
g++ -std=c++20 -O3 -march=native --param ggc-min-expand=12 --param ggc-min-heapsize=1024 ../../square11/chart.cpp -o chart
./chart 1325 <work/three >work/three.log
test "$(cat work/three.log)" = 1325
echo '1324 ternary exclusions OK'
g++ -std=c++20 -O3 -march=native --param ggc-min-expand=12 --param ggc-min-heapsize=1024 deep.cpp -o deep
n2=$(wc -l <two.ids)
./deep "$n2" 1300 12 <work/two >work/two.log
awk -v n="$n2" 'NF!=7||$1!=NR||$2!=-1||$3!=0{bad=1} END{exit bad||NR!=n}' work/two.log
echo "$n2 binary exclusions OK"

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
    xz -dc "$tag.proof.xz" >"$s.check"
    ./intcheck "$raw" "$s.orders" <"$s.check" >"$s.rest"
    test "$(wc -l <"$s.rest")" = "$b"
    xz -dc "$tag.second.xz" >"$s.check"
    ./second "$raw" "$s.rest" <"$s.check" >"$s.last.orders"
    test "$(wc -l <"$s.last.orders")" = "$c"
    cp "$raw" "$s.last.grids"
    cp "$tag.fin.xz" "$s.last.xz"
    python3 -B validate.py "$s.last"
done <counts
test "$k" = 24
