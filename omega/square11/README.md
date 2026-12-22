# Residual filters for 11 distinct primes

This section contains partial results. A negative answer of a filter excludes a scheme. A positive answer only means that an additional check is necessary.

The original catalogue contains 61 931 schemes up to symmetries and permutations of the primes. init.py checks on every scheme that the 36 monomials are distinct and that all 14 exponent vectors are equal. The symbols 0123456789A denote the primes, and an underscore denotes the number 1. The bound 5 on the length of a word is proved in the [rule for a single cell](../LOCAL.md).

For the binary check the [method of nine labels](../e22/DYADIC.md) is applied with 11 variables. All primes enter P once, so the prime two does not occur twice in one cell. The exponents are represented in 128 bits with seven bits per exponent, 12 variables in total including the scale. With n≤11 groups the degree after the division does not exceed 5(2n+3)−(2n+2)≤101. There cannot be more than seven cells of degree greater than two. Even if each of the 36 cells is given one nonlinear term and nine terms are added for every unit of excess of the degree over two, at most 99 terms result before the 13 equations are processed. The check [excluded 20 of the 61 931 schemes](sat.log).

For the ternary check the [lifting method](../e22/three/README.md) is applied for 11 single primes. The growth of the rank is determined modulo 2³¹−1. Every integer entry of the tangent matrix is bounded by two in absolute value. By Hadamard's inequality the absolute value of a determinant is at most 11^(11/2)·2¹¹ < 2³¹−1. Two sums of products of residues in the elimination fit into signed 64 bits.

    python3 init.py <catalog >grids
    g++ -std=c++20 -O3 -march=native saturate.cpp -o sat
    ./sat 7 110 <grids >left2 2>sat.log
    g++ -std=c++20 -O3 -march=native chart.cpp -o chart
    ./chart 61931 <grids >left3 2>log3

The list of the remaining schemes may be used as input for further exclusion only if the corresponding program has run to completion.

In the full run the ternary filter excluded 15 080 schemes and kept 46 851 of the 61 931. [Log](log3). These numbers do not take the additional comparison of the sums into account. The combinatorial construction of the original schemes and the complete proofs for the individual profiles are given [separately](../sf11/README.md).
