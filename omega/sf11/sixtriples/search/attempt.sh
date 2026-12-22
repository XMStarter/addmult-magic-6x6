#!/bin/bash
# Optional. Run after ../run.sh.
set -euo pipefail
cd "$(dirname "$0")/.."
export OPENBLAS_NUM_THREADS=1 OMP_NUM_THREADS=1 MALLOC_ARENA_MAX=1
for prog in front shiftfast liftfast cut bound; do
    g++ -std=c++20 -O3 -march=native --param ggc-min-expand=15 --param ggc-min-heapsize=4096 "search/$prog.cpp" -o "$prog"
done
g++ -std=c++20 -O3 -march=native --param ggc-min-expand=12 --param ggc-min-heapsize=1024 search/mixplus.cpp -lgmpxx -lgmp -o mixplus
g++ -std=c++20 -O3 -march=native -mprefer-vector-width=512 -fopenmp-simd --param ggc-min-expand=12 --param ggc-min-heapsize=1024 search/compact.cpp -lgmpxx -lgmp -o compact
s=work/attempt
parts=()
while read -r tag n a b c; do
    echo "$tag"
    t=work/$tag
    ./order <"$t.raw" >"$s.orders" 2>"$t.order.log"
    time ./front "$t.raw" <"$s.orders" >"$s.front"
    time ./frontcheck "$t.raw" "$s.orders" <"$s.front" >"$s.rest"
    time ./shiftfast "$t.raw" <"$s.rest" >"$s.shift" 2>"$t.sh.log"
    awk 'NR==FNR{if($1=="null")p[NR]=1;next}FNR in p' "$s.shift" "$s.rest" >"$s.leftover"
    time ./cut "$t.raw" "$s.cut" 1 <"$s.leftover" >"$s.aftercut" 2>"$t.cut.log"
    time ./liftfast "$t.raw" <"$s.aftercut" >"$s.lift" 2>"$t.lift.log"
    awk 'NR==FNR{if($1=="null")p[NR]=1;next}FNR in p' "$s.lift" "$s.aftercut" >"$s.last"
    time ./compact "$t.raw" <"$s.last" >"$s.compact" 2>"$t.compact.log"
    python3 -B result/search/combine.py "$s"
    time ./second "$t.raw" "$s.rest" <"$s.second" >"$t.final"
    xz -T1 -2c "$s.front" >"$t.front.xz"
    xz -T1 -2c "$s.second" >"$t.second.xz"
    parts+=("$t")
done <counts
python3 -B search/prefilter.py "${parts[@]}"
python3 -B search/finish.py --more "${parts[@]}"
g++ -std=c++20 -shared -fPIC -O3 -march=native -fopenmp-simd search/inverse.cpp -o search/inverse.so
python3 -B search/extra.py "${parts[@]}"
