#!/bin/bash
# Check of the six 2-adic certificates. Result: ../work/two_adic.ok with the rows of the excluded schemes.
# TWO_ADIC_JOBS sets the number of parallel processes, one by default.
set -euo pipefail
cd "$(dirname "$0")"
mkdir -p ../work
rm -f ../work/two_adic.ok ../work/two_adic.log ../work/b??_*.json.gz.log
test "$(ls b??_*.json.gz|wc -l)" = 6
ls b??_*.json.gz|xargs -P "${TWO_ADIC_JOBS:-1}" -I{} sh -c 'python3 -B tacheck.py "$1" >"../work/$1.log"' _ {}
cat ../work/b??_*.json.gz.log >../work/two_adic.log
rm ../work/b??_*.json.gz.log
cat ../work/two_adic.log
test "$(wc -l <../work/two_adic.log)" = 6
test "$(grep -c '^OK 11 .* | masks ' ../work/two_adic.log)" = 6
sed -e 's/^OK //' -e 's/ | masks .*$//' ../work/two_adic.log >../work/two_adic.tmp
test "$(sort -u ../work/two_adic.tmp|wc -l)" = 6
mv ../work/two_adic.tmp ../work/two_adic.ok
