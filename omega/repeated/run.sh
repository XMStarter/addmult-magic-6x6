#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
g++ -std=c++17 -O3 -march=native fast.cpp -o fast
./fast 1300 2 3 22 >actual.txt 2>actual.log
test ! -s actual.txt
sed 's/ CPU=.*$//' actual.log >counts.actual
sed 's/ CPU=.*$//' flog1300 >counts.reference
cmp counts.reference counts.actual
echo OK
