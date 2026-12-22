#!/bin/bash
set -euo pipefail
ulimit -v 190000
data="$(realpath "$1")"
cd "$(dirname "$0")"
g++ -std=c++20 -O1 -fsanitize=undefined -fno-sanitize-recover=all --param ggc-min-expand=12 --param ggc-min-heapsize=4096 fastcert10.cpp -lgmpxx -lgmp -o sanitized
CHECKER=sanitized python3 -B compare.py "$data" 4433 4333
python3 -B negative.py "$data" sanitized
