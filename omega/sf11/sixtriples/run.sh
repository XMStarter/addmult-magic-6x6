#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
mkdir -p work
python3 -B extract.py
test "$(wc -l <work/three)" = 4600
test "$(wc -l <work/two)" = "$(wc -l <two.ids)"
g++ -std=c++20 -O3 -march=native --param ggc-min-expand=12 --param ggc-min-heapsize=1024 ../../square11/chart.cpp -o chart
./chart 4600 <work/three >work/three.log
test "$(cat work/three.log)" = 4600
echo '4599 ternary exclusions OK'
g++ -std=c++20 -O3 -march=native --param ggc-min-expand=12 --param ggc-min-heapsize=1024 deep.cpp -o deep
n2=$(wc -l <two.ids)
./deep "$n2" 1300 12 <work/two >work/two.log
awk -v n="$n2" 'NF!=7||$1!=NR||$2!=-1||$3!=0{bad=1} END{exit bad||NR!=n}' work/two.log
echo "$n2 binary exclusions OK"
bash two_adic/run.sh
test "$(wc -l <work/two_adic.ok)" = 6
echo '6 two-adic exclusions OK'

for src in order frontcheck second; do
    g++ -std=c++20 -O3 -march=native --param ggc-min-expand=12 --param ggc-min-heapsize=1024 "$src.cpp" -lgmpxx -lgmp -o "${src##*/}"
done
test "$(wc -l <counts)" = 80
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
    xz -dc "$tag.front.xz" >"$s.check"
    ./frontcheck "$raw" "$s.orders" <"$s.check" >"$s.rest"
    test "$(wc -l <"$s.rest")" = "$b"
    xz -dc "$tag.second.xz" >"$s.check"
    ./second "$raw" "$s.rest" <"$s.check" >"$s.last.orders"
    test "$(wc -l <"$s.last.orders")" = "$c"
    cp "$raw" "$s.last.grids"
    cp "$tag.fin.xz" "$s.last.xz"
    python3 -B validate.py "$s.last"
done <counts
test "$k" = 80
