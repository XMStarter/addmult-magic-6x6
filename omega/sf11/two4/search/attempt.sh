#!/bin/bash
# Optional. Run after ../run.sh.
set -euo pipefail
cd "$(dirname "$0")/.."
export OPENBLAS_NUM_THREADS=1 OMP_NUM_THREADS=1
for t in 4433 44333; do
    echo "$t"
    for src in fast shiftfast liftfast affine; do
        g++ -std=c++20 -O3 -march=native --param ggc-min-expand=15 --param ggc-min-heapsize=4096 -DPROFILE="$t" "search/$src.cpp" -o "$src"
    done
    ./fast "$t.raw" <"$t.orders" >"$t.proof"
    ./intcheck "$t.raw" "$t.orders" <"$t.proof" >"$t.rest"
    ./shiftfast "$t.raw" <"$t.rest" >"$t.shift"
    awk 'NR==FNR{if($1=="null")p[NR]=1;next}FNR in p' "$t.shift" "$t.rest" >"$t.leftover"
    ./liftfast "$t.raw" <"$t.leftover" >"$t.lift"
    awk 'NR==FNR{if($1=="null")p[NR]=1;next}FNR in p' "$t.lift" "$t.leftover" >"$t.last"
    ./affine "$t.raw" <"$t.last" >"$t.aff"
    python3 -B search/combine.py "$t"
    ./second "$t.raw" "$t.rest" <"$t.second" >"$t.final"
    python3 -B search/repair.py "$t"
    python3 -B search/last.py "$t"
    python3 -B search/more.py "$t"
    cp "$t.raw" "$t.new.grids"
    cp "$t.final" "$t.new.orders"
    gzip -c "$t.more" >"$t.new.gz"
    python3 -B validate.py "$t.new"
done
