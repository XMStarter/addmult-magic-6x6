#!/bin/sh
set -eu
cd sparse
g++ -std=c++20 -O3 -march=native sum.cpp -o run
./run 401 405 240 0
cd ../avx
# A separate file is used to reproduce the version with the short mask.
sed 's/"solve.hpp"/"small.hpp"/' sum.cpp >narrow.cpp
g++ -std=c++20 -O3 -march=native -fno-strict-aliasing narrow.cpp -o run
./run 406 418 240 0
./run 419 427 240 0
./run 428 435 240 0
./run 436 437 240 0
g++ -std=c++20 -O3 -march=native -fno-strict-aliasing sum.cpp -o wide
./wide 438 441 240 0
./wide 442 445 240 0
