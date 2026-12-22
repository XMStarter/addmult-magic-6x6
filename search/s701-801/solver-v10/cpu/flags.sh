flags=(-std=c++20 -O3 -march=native -fno-strict-aliasing)
if [ "${COMPACT_HEADERS:-0}" = 1 ]; then
    flags+=(-DCOMPACT_HEADERS --param ggc-min-expand=12 --param ggc-min-heapsize=4096)
fi
