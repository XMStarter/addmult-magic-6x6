#!/bin/bash
# Re-runs the checks of the proof of Omega(P) >= 12 in a scratch copy of the folders
# omega, howell, heavier and heavy2.
#
#   bash verify_all.sh SOURCE_TREE WORK_DIR [JOBS]      run all checks, JOBS in parallel (default 4)
#   bash verify_all.sh SOURCE_TREE WORK_DIR one NAME    run one check
#
# SOURCE_TREE is the root of the repository; nothing is written to it. A check passes if its
# commands finish with exit code 0; the commands themselves compare regenerated lists with the
# stored ones and verify every certificate in integer arithmetic. No search for certificates is
# repeated. Results: WORK_DIR/logs/NAME.log and WORK_DIR/logs/NAME.rc ("exit code, seconds").
# A check that already has an .rc file is skipped, so an interrupted run can be resumed.
# Requirements: bash, g++ with C++20, GMP with C++ headers, Python 3.10+, xz, gzip, awk, cmp.
# Several enumeration programs need AVX-512 (F, BW, VL, VPOPCNTDQ) and BMI2.
set -euo pipefail
SRC=$(realpath "$1"); WORK=$2; MODE=${3:-4}
CXX20="g++ -std=c++20 -O3 -march=native"

job() {  # runs inside $WORK/tree
case "$1" in
howell)   (cd howell && sh run.sh) ;;
heavier)  (cd heavier && sh run.sh) ;;
heavy2)   (cd heavy2 && sh run.sh && python3 -B primebounds/verify.py) ;;
omega)    (cd omega && python3 count.py >count.chk && cmp count.log count.chk && sh run.sh) ;;
e32)      (cd omega/e32 && cp all.out all.ref && sh run.sh order && cmp all.out all.ref) ;;
e3)       (cd omega/e3 && $CXX20 run.cpp -o run && ./run >grids.chk 2>run.chk && cmp grids grids.chk \
           && python3 check.py >check.chk \
           && $CXX20 -fno-strict-aliasing orders.cpp -o orders && ./orders <grids >again 2>again.log \
           && cmp again survive && python3 -B cert.py) ;;
e22)      (cd omega/e22 && $CXX20 fast.cpp -o fast && ./fast >grids.chk 2>run.chk && cmp grids grids.chk \
           && python3 check.py >check.chk \
           && $CXX20 saturate.cpp -o sat && ./sat 7 110 <grids >left2.chk 2>sat.chk && cmp left2 left2.chk \
           && bash three/run.sh && bash three/run-tight.sh \
           && bash orders.sh && python3 -B cert.py \
           && cd audit && g++ -std=c++20 -O3 invariants.cpp -o invariants && ./invariants <../grids \
           && g++ -std=c++20 -O2 -Wno-return-type -I../three basis.cpp -o basis && ./basis) ;;
repeated) (cd omega/repeated && bash run.sh) ;;
squarefree) (cd omega/squarefree && bash run.sh) ;;
tenbound) (cd omega/tenbound && g++ -std=c++17 -O3 -march=native bound.cpp -o bound \
           && ./bound 1300 2 >sol13.chk 2>log13.chk && test ! -s sol13.chk \
           && ./bound 1900 2 >sol19.chk 2>log19.chk && test ! -s sol19.chk \
           && for n in 13 19; do sed 's/ CPU=.*$//' log$n >a.$n; sed 's/ CPU=.*$//' log$n.chk >b.$n; cmp a.$n b.$n || exit 1; done) ;;
ten)      (cd omega/ten && sh run.sh) ;;
ten2)     (cd omega/ten2 && python3 select.py <../ten/grids >again && cmp again input \
           && $CXX20 -fno-strict-aliasing order.cpp -o order && ./order <input >orders2 && cmp orders orders2 \
           && python3 verify.py) ;;
ten3)     (cd omega/ten3 && awk '{n=0;for(i=2;i<=NF;i++)if(length($i)==3)n++;if(n==3)print $0}' ../ten/h3 >again \
           && cmp again input \
           && $CXX20 -fno-strict-aliasing ../ten2/order.cpp -o order && ./order <input >orders2 && cmp orders orders2 \
           && python3 -B checkextra.py --all) ;;
no1)      (cd omega/no1 && awk '($0!~/_/) {s="";for(i=2;i<=NF;i++)if(length($i)>2)s=s length($i); if(s=="3333")print}' ../ten/grids >again \
           && cmp again input \
           && $CXX20 -fno-strict-aliasing ../ten2/order.cpp -o order && ./order <input >orders2 && cmp orders orders2 \
           && python3 -B check.py) ;;
o10high)  (cd omega/o10high && sh run.sh) ;;
compare10) (cd omega/compare10 && bash run.sh) ;;
unit10)   (cp -r omega/unit10 omega/unit10w && cd omega/unit10w \
           && for k in 4433 4333 3333; do bash run.sh $k || exit 1; done \
           && for k in 43333 33333; do bash fast.sh $k || exit 1; done \
           && bash packed.sh 333333 \
           && for k in 4433 4333 3333 43333 33333 333333; do cmp l$k ../unit10/l$k || exit 1; cmp check$k ../unit10/check$k || exit 1; done) ;;
final3333|final33333|final333333|final4333|final43333|final4433) (cd omega/$1 && python3 -B check.py) ;;
two_adic) (cd omega/two_adic && python3 -B solve.py ../unit10/g33333) ;;
square11) (cd omega/square11 && python3 init.py <catalog >grids.chk && cmp grids grids.chk \
           && $CXX20 saturate.cpp -o sat && ./sat 7 110 <grids >left2.chk 2>sat.chk && cmp left2 left2.chk \
           && $CXX20 chart.cpp -o chart && ./chart 61931 <grids >left3.chk 2>log3.chk && cmp left3 left3.chk) ;;
sf11)     (cd omega/sf11 && bash run.sh) ;;
proofs)   (cd omega/sf11/proofs && bash run.sh) ;;
triples)  (cd omega/sf11/triples && bash run.sh) ;;
433)      (cd omega/sf11/433 && sh run.sh) ;;
noone)    (cd omega/sf11/noone && bash run.sh) ;;
two4)     (cd omega/sf11/two4 && bash run.sh) ;;
one4)     (cd omega/sf11/one4 && bash run.sh) ;;
one4plus) (cd omega/sf11/one4plus && bash run.sh) ;;
one4last) (cd omega/sf11/one4last && bash run.sh) ;;
many3-3333)  (cp -r omega/sf11/many3 omega/sf11/many3a && cd omega/sf11/many3a && bash run.sh 3333) ;;
many3-33333) (cp -r omega/sf11/many3 omega/sf11/many3b && cd omega/sf11/many3b && bash run.sh 33333) ;;
seven)    (cd omega/sf11/seven && sh run.sh ../../square11/grids) ;;
sevenfinal) (cd omega/sf11/sevenfinal && bash run.sh) ;;
sixtriples) (cd omega/sf11/sixtriples && bash run.sh) ;;
*) echo "unknown job $1"; return 2 ;;
esac
}

# longest first
ALL="sevenfinal many3-33333 unit10 sixtriples one4plus one4last one4 final333333 final33333 many3-3333 e3 e22 seven two4 noone 433 triples proofs sf11 square11 ten ten2 ten3 no1 o10high compare10 final43333 final4333 final3333 final4433 two_adic e32 omega heavy2 heavier howell repeated squarefree tenbound"

mkdir -p "$WORK/logs"
if [ ! -d "$WORK/tree" ]; then
    rm -rf "$WORK/tree.tmp"; mkdir -p "$WORK/tree.tmp"
    for d in omega howell heavier heavy2; do cp -r "$SRC/$d" "$WORK/tree.tmp/$d"; done
    mv "$WORK/tree.tmp" "$WORK/tree"
fi

if [ "$MODE" = one ]; then
    name=$4
    cd "$WORK/tree"
    start=$(date +%s)
    set +e
    ( set -euo pipefail; job "$name" ) >"$WORK/logs/$name.log" 2>&1
    rc=$?
    set -e
    echo "$rc $(( $(date +%s) - start ))s" >"$WORK/logs/$name.rc"
    echo "$name rc=$rc $(( $(date +%s) - start ))s"
    exit 0
fi

for name in $ALL; do [ -f "$WORK/logs/$name.rc" ] || echo "$name"; done |
    xargs -P "$MODE" -I{} bash "$0" "$SRC" "$WORK" one {}
echo "--- summary"
fail=0
for name in $ALL; do
    r=$(cat "$WORK/logs/$name.rc" 2>/dev/null || echo "missing")
    echo "$name $r"
    case "$r" in "0 "*) ;; *) fail=1 ;; esac
done
exit $fail
