#!/usr/bin/env bash
# Search for new proofs, a separate subfolder for each profile.
set -euo pipefail
cd "$(dirname "$0")"
p="${1:?profile 3333 or 33333 required}"
case "$p" in 3333|33333) ;; *) exit 2 ;; esac
cxx=(g++ -std=c++20 -O3 -march=native -fopenmp-simd --param ggc-min-expand=25 --param ggc-min-heapsize=32768)
"${cxx[@]}" ../one4/order.cpp -o order
"${cxx[@]}" cert.cpp -lgmpxx -lgmp -o cert
if [[ "$p" == 3333 ]]; then src=filter.cpp; else src=accelerate.cpp; fi
"${cxx[@]}" "$src" -o filter
"${cxx[@]}" compact.cpp -lgmpxx -lgmp -o compact
mkdir -p "search$p"
cd "search$p"
echo "$p" >profile
source ../prepare.sh
../filter grids proof2 1 <"$source_orders" >left
../cert grids "$source_orders" proof2 left
gzip -n -3 -c left >left.gz
gzip -n -3 -c proof2 >proof2.gz
../compact grids <left >trial
../compact grids refine trial <left >refined
cat refined >>trial
if [[ "$p" == 33333 ]]; then
    # A faster search is possible in SciPy builds with HiGHS built in.
    "${cxx[@]}" -shared -fPIC ../inverse.cpp -o ../inverse.so
    python3 -B ../warm3.py trial 7 || true
    python3 -B ../adapt.py trial || true
    python3 -B ../eliminate.py trial
fi
python3 -B ../scaled.py trial
python3 -B ../finish.py trial
sort --buffer-size=24M --parallel=1 -nk1 trial -o trial
gzip -n -3 -c trial >proof.gz
python3 -B ../check.py
