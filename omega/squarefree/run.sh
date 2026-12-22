#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
g++ -std=c++17 -O3 -march=native wide.cpp -o wide
./wide 1900 >actual.txt 2>actual.log
test ! -s actual.txt
sed 's/ CPU=.*$//' actual.log >counts.actual
sed 's/ CPU=.*$//' log1900 >counts.reference
cmp counts.reference counts.actual
echo OK
