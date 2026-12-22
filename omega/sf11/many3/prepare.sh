# Common preparation for the search and the check. Called from the subfolder of a profile.
set -euo pipefail
p=$(cat profile)
case "$p" in
    3333)
        python3 -B ../extract.py "$p" ../../catalog >grids
        ;;
    33333)
        python3 -B ../pre.py ../../catalog ../../../square11 >grids
        ;;
    *) exit 2 ;;
esac
../order <grids >orders 2>order.log
source_orders=orders
if [[ "$p" == 33333 ]]; then
    cxx=(g++ -std=c++20 -O3 -march=native --param ggc-min-expand=12 --param ggc-min-heapsize=1024)
    "${cxx[@]}" ../../seven/deep.cpp -o deep
    "${cxx[@]}" ../reduce.cpp -o reduce
    python3 -B ../pick.py >input2
    ./deep 11144 1300 12 <input2 >v2.log
    python3 -B ../pick.py v2.log | tee v2count.now
    ./reduce <orders >residual
    source_orders=residual
fi
