#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
g++ -std=c++20 -O3 -march=native enumer.cpp -o enumer
g++ -std=c++20 -O3 -march=native classes.cpp -o classes
./enumer 0 >noempty 2>log-noempty
./enumer 1 >empty 2>log-empty
cat noempty empty | ./classes >actual 2>profile.actual
cmp actual catalog
sed '/^Total/s/ CPU.*$//' profile >expected.stats
sed '/^Total/s/ CPU.*$//' profile.actual >actual.stats
cmp actual.stats expected.stats
python3 check.py
echo OK
