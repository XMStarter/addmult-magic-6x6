#!/usr/bin/env bash
# Check the stored proofs. Run bash run.sh 3333 or bash run.sh 33333.
set -euo pipefail
cd "$(dirname "$0")"
if (($#==0)); then set -- 3333 33333; fi
cxx=(g++ -std=c++20 -O3 -march=native --param ggc-min-expand=12 --param ggc-min-heapsize=1024)
"${cxx[@]}" ../one4/order.cpp -o order
"${cxx[@]}" cert.cpp -lgmpxx -lgmp -o cert
for p in "$@"; do
    case "$p" in 3333|33333) ;; *) exit 2 ;; esac
    (
        cd "$p"
        test "$(cat profile)" = "$p"
        source ../prepare.sh
        if [[ "$p" == 33333 ]]; then cmp v2count.now v2count; fi
        gzip -dc proof2.gz >proof2
        gzip -dc left.gz >left
        ../cert grids "$source_orders" proof2 left | tee checked2.now
        cmp checked2.now checked2
        if [[ "$p" == 3333 ]]; then
            python3 -B ../check.py | tee checked.now
        else
            "${cxx[@]}" ../affinecheck.cpp -lgmpxx -lgmp -o affinecheck
            gzip -dc proof.gz >trial
            ./affinecheck grids left trial extra | tee checked.now
            python3 -B ../extra.py | tee -a checked.now
        fi
        cmp checked.now checked
    )
done
