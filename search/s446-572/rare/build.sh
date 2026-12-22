#!/bin/bash
set -eu
cd "$(dirname "$0")"
dir=$(mktemp -d)
trap 'rm -f "$dir/wide-sum.gcda" "$dir/wide" "$dir/blocks.hpp" "$dir/solve.hpp" "$dir/sum.cpp"; rmdir "$dir"' EXIT
cp sum.cpp blocks.hpp solve.hpp "$dir/"
(
 cd "$dir"
 build(){ g++ -std=c++20 -O3 -march=native -fno-strict-aliasing "$@" sum.cpp -o wide; }
 build -fprofile-generate
 ./wide --training 478 240 0 >before_grid 2>train
 build -fprofile-use -fprofile-correction -Werror=missing-profile
 ./wide --training 478 240 0 >after_grid 2>after
 diff -u <(tail -2 train|sed 's/ cpu=.*//') <(tail -2 after|sed 's/ cpu=.*//')
)
mv "$dir"/{wide,before_grid,after_grid,train,after} .
