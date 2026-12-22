set -eu
ulimit -v 480000
sed '/#include "glue.hpp"/,$d' ../full.cpp >encoding.inc
time g++ -I.. -O3 -march=native -std=c++20 quint.cpp -o quint
time ./quint ../ranges.dat
