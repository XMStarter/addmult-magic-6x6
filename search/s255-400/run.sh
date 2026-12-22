#!/bin/sh
set -eu
g++ -std=c++20 -O3 -march=native sum.cpp -o sum
g++ -std=c++20 -O3 -march=native test.cpp -o test
g++ -std=c++20 -O3 -march=native audit.cpp -o audit
python3 test.py
./audit
./sum 255 350 240 0
./sum 351 370 240 0
./sum 371 380 240 0
./sum 381 390 240 0
./sum 391 394 240 0
./sum 395 397 240 0
./sum 398 400 240 0
