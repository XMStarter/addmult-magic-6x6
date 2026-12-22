set -eu
for f in fast split liftfast deep;do
   g++ -std=c++20 -O3 -march=native "$f.cpp" -o "$f"
done
test "$(grep -c '^matched=' order.log)" -eq 1
./fast <orders >fastproof 2>fast.log
./split <orders >sproof 2>split.log
cat fast.log split.log
