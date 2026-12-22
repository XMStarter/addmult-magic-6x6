# Arithmetic check for product5

For B = 5·10⁹ and S₀ = 550 we have U = ⌊B/253000⌋+140 = 19902 and the upper bound 3317 for each of the 30 reduced divisors. The product of five such divisors takes at most 59 bits. Before each multiplication of the 256-bit accumulator its value does not exceed B⁶. The upper estimate of the next result, B⁶·3317⁵, takes 252 bits. The carry in Big fits into 128 bits. The largest trial factor p is at most 3314, and a trial product before the comparison with B is at most B·3314. The indexing depth of E, Q is determined by the number of distinct primes, and the product of the first ten primes, 6 469 693 230, already exceeds B. The sum of all exponents is at most 32.

In tighten2 the logarithm value of a single number does not exceed 15·2²⁰, and 33·2²⁰ suffices for P. With the correction for the error, 6·(33·2²⁰+64) < 2³¹. The budget is multiplied by the difference of two values in a signed 64-bit type. For x ≤ 19950 the step of the logarithm on this scale exceeds 75. For the roots, 512⁵ ≥ 3125·B and 1024⁴ ≥ 256·B/4 hold.

In gen the upper bound for q equals 54 545 454. Direct summation of the lengths of the inner loop before the last filters, in count.cpp, gives at most 1 635 874 017 5-sets in total. The maxima of the fields a,b,c,d,e,t over the same loops are 33, 84, 300, 3014, 19891, 19901. They fit into the corresponding 6, 7, 9, 12, 16, 16 bits. The lists with equal q,t partition the original array, so the record counters fit into signed 32 bits even before the sieving. For fixed P, different x correspond to different q = P/x. Consequently, in the lists of one pair (P,S) no record is repeated for different x.

The actual upper end of the sum for the final search is 15240. In blocks.hpp a product of up to nine factors is at most 15240⁹, which takes 126 bits. This estimate must not be carried over to all S ≤ 19902 without checking. The auxiliary multiplications in feasible have an overflow check. For m=2 and a non-negative discriminant the result is at most (9·15240)², so signed 64 bits suffice. The fields id and hist contain 19951 elements. In extra.hpp all eight words of the mask, the transitions between bits, the comparison of masks and the branching with 512 active labels, including indices above 15000, were checked. In masks.cpp the value P=0 is set artificially for the combinatorial test. The numbers of this test do not form an additive-multiplicative square.

## Control commands

    g++ -O3 -std=c++17 count.cpp -o count
    ./count
    g++ -O3 -std=c++17 validate.cpp -lgmp -o validate
    ./validate ../{products.dat,ranges.dat}
    g++ -std=c++20 -O1 -march=native -fno-strict-aliasing --param ggc-min-expand=8 --param ggc-min-heapsize=16384 masks.cpp -o masks
    ./masks

In validate.cpp the numbers from products.dat are checked with GMP arithmetic over all divisors, separately for Smax and Smax+1. The records of ranges.dat are checked for being nested in the admissible bounds for each P, for their mutual order and for their lengths. This is a check of the stored records. It does not separately establish that the generator has no omissions.
