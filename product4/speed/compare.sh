set -eu
cd "$(dirname "$0")"
g++ -std=c++20 -O3 -march=native genbench.cpp -o genbench
./genbench 1 443 <cases >sample
./genbench 1 4 <hard.cases >hard.sample
python3 select.py
for src in base fast; do
 sed '/^ if(n<=512)/c\ assert(n<=1536);if(n<=512)go<1>(sz,n);else go<3>(sz,n);' "$src.hpp" >benchsolve.hpp
 g++ -std=c++20 -O3 -march=native -fno-strict-aliasing bench.cpp -o "$src"
done
for src in base fast fast base;do
 echo "$src"
 ./"$src" 0 <sample
 ./"$src" 0 <selection
done
