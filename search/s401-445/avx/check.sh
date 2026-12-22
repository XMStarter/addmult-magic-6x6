set -eu
g++ -std=c++20 -O3 -march=native -fno-strict-aliasing test.cpp -o test
python3 test.py >test.log
g++ -std=c++20 -O3 -march=native -fno-strict-aliasing audit2.cpp -o audit
./audit >audit.log
