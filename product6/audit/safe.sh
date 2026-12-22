set -eu
ulimit -v 480000
sed -n '/^inline W pw/,/^inline bool checkBlock/{ /^inline bool checkBlock/!p; }' ../blocks.hpp >feasible.inc
g++ -std=c++20 -O3 safe.cpp -lgmp -o safe
./safe
