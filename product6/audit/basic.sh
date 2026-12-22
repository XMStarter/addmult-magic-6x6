set -eu
ulimit -v 480000
time g++ -O3 -std=c++17 count.cpp -o count
./count
time g++ -O3 -std=c++17 validate.cpp -lgmp -o validate
time ./validate ../products.dat ../ranges.dat
time g++ -std=c++20 -O1 -march=native -fno-strict-aliasing --param ggc-min-expand=8 --param ggc-min-heapsize=16384 masks.cpp -o masks
time ./masks
