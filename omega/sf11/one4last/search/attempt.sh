#!/bin/bash
# Optional. Run after ../run.sh.
set -euo pipefail
cd "$(dirname "$0")/.."
export OPENBLAS_NUM_THREADS=1 OMP_NUM_THREADS=1 MALLOC_ARENA_MAX=1
for prog in fast shiftfast liftfast affine bound; do
    g++ -std=c++20 -O3 -march=native --param ggc-min-expand=15 --param ggc-min-heapsize=4096 "search/$prog.cpp" -o "$prog"
done
g++ -std=c++20 -O3 -march=native --param ggc-min-expand=12 --param ggc-min-heapsize=1024 search/mixplus.cpp -lgmpxx -lgmp -o mixplus
s=work/attempt
parts=()
while read -r tag n a b c; do
    echo "$tag"
    t=work/$tag
    ./order <"$t.raw" >"$s.orders" 2>"$t.order.log"
    ./fast "$t.raw" <"$s.orders" >"$s.proof"
    ./intcheck "$t.raw" "$s.orders" <"$s.proof" >"$s.rest"
    ./shiftfast "$t.raw" <"$s.rest" >"$s.shift"
    awk 'NR==FNR{if($1=="null")p[NR]=1;next}FNR in p' "$s.shift" "$s.rest" >"$s.leftover"
    ./liftfast "$t.raw" <"$s.leftover" >"$s.lift"
    awk 'NR==FNR{if($1=="null")p[NR]=1;next}FNR in p' "$s.lift" "$s.leftover" >"$s.last"
    ./affine "$t.raw" <"$s.last" >"$s.aff"
    python3 -B search/combine.py "$s"
    ./second "$t.raw" "$s.rest" <"$s.second" >"$t.final"
    xz -T1 -4c "$s.proof" >"$t.proof.xz"
    xz -T1 -4c "$s.second" >"$t.second.xz"
    parts+=("$t")
done <counts
python3 -B search/prefilter.py "${parts[@]}"
python3 -B search/finish.py --more "${parts[@]}"
