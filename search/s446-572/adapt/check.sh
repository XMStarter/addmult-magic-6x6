#!/bin/bash
set -eu
cd "$(dirname "$0")"
source flags.sh
dir=$(mktemp -d)
cp sum.cpp solve.hpp order.hpp blocks.hpp test.py control.cpp test_wide.cpp example15311.txt check_main.cpp extra.py check_adapt.py "$dir/"
(
    cd "$dir"
    sed '1,3d;/weights(36);/d;s/^   assert(n==922);/   assert(n==922);return 0;/' control.cpp >real.inc
    sed '1,5d' test_wide.cpp >synthetic.inc
    grep -q '^int main' real.inc
    grep -q '^int main' synthetic.inc
    # In this temporary build, only the real 27/28 test uses a nonzero product.
    sed -i 's/s\*=2;/s*=2;s+=144;/' blocks.hpp
    sed -i 's/void start(int r,int c,int peak,B limit){/void start(int r,int c,int peak,B limit){assert(r>c\&\&codes[r].i[5]==peak\&\&codes[c].i[5]==peak);trial_pivot=val[peak];/;s/void solve(int sz,int n){/void solve(int sz,int n){trial_size=n;/;s/cout<<"SOLVED S="/cout<<"CONTROL lead="<<trial_pivot<<" n="<<trial_size<<" S="/' solve.hpp
    g++ "${flags[@]}" check_main.cpp -o test
    python3 -B test.py
    python3 -B extra.py
    python3 -B check_adapt.py
    ./test real <example15311.txt
    ./test real recover extra <example15311.txt
    ./test real recover <example15311.txt
) >test.log
cat test.log
python3 -B verify_control.py >verify.log
cat verify.log
