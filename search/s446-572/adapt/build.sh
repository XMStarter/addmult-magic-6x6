#!/bin/bash
set -eu
cd "$(dirname "$0")"
source flags.sh
dir=$(mktemp -d)
cp sum.cpp blocks.hpp solve.hpp order.hpp "$dir/"
(
 cd "$dir"
 build(){ g++ "${flags[@]}" "$@" sum.cpp -o wide; }
 build -fprofile-generate
 ./wide --training 478 240 0 >before_grid 2>train
 test ! -s before_grid
 grep -q '^TRAINING=478 ' train
 build -fprofile-use -fprofile-correction -Werror=missing-profile
 ./wide --training 478 240 0 >after_grid 2>after
 test ! -s after_grid
 grep -q '^TRAINING=478 ' after
 diff -u <(tail -2 train|sed 's/ cpu=.*//') <(tail -2 after|sed 's/ cpu=.*//')
)
mv "$dir"/{wide,before_grid,after_grid,train,after} .
