#!/bin/bash
set -eu
export OPENBLAS_NUM_THREADS=1 OMP_NUM_THREADS=1
python3 -B repairs.py 11 lp11 rp11 >repair11.log
python3 -B quartic.py 11 rp11 >quartic11.log
python3 -B repairs.py 11 lp11 rp11 >>repair11.log
if grep -q '^null' proof11; then grep -n '^null' proof11; exit 1;fi
python3 -B fastcheck.py 11 >verified11
