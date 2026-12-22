#!/bin/bash
set -eu
cd "$(dirname "$0")"
source flags.sh
dir=$(mktemp -d)
cp sum.cpp blocks.hpp solve.hpp order.hpp local.hpp "$dir/"
(
 cd "$dir"
 build(){ g++ "${flags[@]}" "$@" sum.cpp -o wide; }
 build -fprofile-generate
 NTHR=${NTHR:-4} ./wide --training 573 240 0 >before_grid 2>train
 test ! -s before_grid
 grep -q '^TRAINING=573 ' train
 build -fprofile-use -fprofile-correction -Werror=missing-profile
 NTHR=${NTHR:-4} ./wide --training 573 240 0 >after_grid 2>after
 test ! -s after_grid
 grep -q '^TRAINING=573 ' after
 diff -u <(grep -v '^PART ' train|tail -2|sed 's/ cpu=.*//') <(grep -v '^PART ' after|tail -2|sed 's/ cpu=.*//')
)
mv "$dir"/{wide,before_grid,after_grid,train,after} .
