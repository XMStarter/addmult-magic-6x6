#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
k=${1:-4333}
test -s "g$k"
if [ ! -x order ]; then g++ -std=c++20 -O3 -march=native -fno-strict-aliasing ../ten2/order.cpp -o order;fi
if [ ! -x filter ]; then g++ -std=c++20 -O3 -march=native filter.cpp -o filter;fi
./order <"g$k" >"o$k" 2>"order$k.log"
./filter "g$k" "p$k" 2 300 <"o$k" >"l$k" 2>"f$k.log"
cat "f$k.log"
if [ ! -x fastcert/fastcert10 ];then (cd fastcert && bash build.sh);fi
fastcert/fastcert10 "g$k" "o$k" "p$k" "l$k" >"check$k"
cat "check$k"
