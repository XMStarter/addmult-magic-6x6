set -eu
python3 ldata.py > lines.dat
g++ -std=c++20 -O3 -march=native boards.cpp -o boards
./boards < lines.dat >all.out 2>all.log
python3 check.py >check.log
if test "${1:-}" = order; then
    g++ -std=c++20 -O3 -march=native order.cpp -o order
    ./order >order.txt 2>order.log
fi
