# Sums 401 ≤ S ≤ 445 with maximal entry ≥ 240

The complete search in this interval finished without solutions. Only the order 6, positivity and distinctness of the integers, the bounds on S and on the maximal entry, and the conditions of the problem are imposed. No upper bound on P and no list of prime divisors was prescribed separately.

## Arithmetic reduction

If x is the maximal cell, its row and its column without x give two disjoint 5-sets with the same sum t = S − x and product P/x. Hence 15 ≤ t ≤ S − 240. For every prime p dividing P the six rows need six **different** multiples of p. Hence 6p ≤ x ≤ S − 15. These two conditions make it possible to compile a short list of pairs (S,P) without searching over the 36 numbers.

For every pair the generator enumerates the 6-sets in increasing order. Having fixed the four smaller numbers, it knows the sum of the last two. The product of this pair grows up to the middle of the interval, and the loop ends once the largest admissible product is exceeded. The hash table compares the values of P in full. For S ≤ 445, 64 unsigned bits suffice for the products, since even 445⁶ is below 2⁶⁴.

## Two diagonals

The list of 6-sets must contain at least 36 numbers of multiplicity two or more and at least 12 of multiplicity three or more. The latter correspond to two disjoint diagonals. For every possible maximum x we work only with the 6-sets containing numbers ≤ x.

Take two lines R and C with the single common number x. They define the row and the column containing x. They can be swapped by transposition. We immediately build the set D of all 6-sets crossing R and C exactly once each. **D must contain a pair of disjoint 6-sets.** Both are taken into account as restrictions at once, but their choice can be postponed while there are many candidates. At every step it is checked whether at least one such pair remains after all intersections. One diagonal may contain x, or both may miss it.

The other five rows are indexed by the five remaining numbers of C. They cannot contain elements of R. The five columns are defined similarly. At every choice a row excludes all rows that intersect it, and every column and every diagonal must cross it in one number. The branching goes on the line with the fewest continuations. When all crossing intersections are determined, one diagonal is put on the main diagonal and the other must define an involution without fixed points. Exactly such permutations are conjugate to the reversal of the order of six indices. In all the new runs no complete grid remained, even with just two disjoint transversals of the required sum and product.

* The version sparse first removes the numbers that cannot occur both in a row and in a column. With five or fewer remaining diagonal candidates it enumerates the pairs explicitly and filters all remaining lines at once.
* The version avx builds two bit masks of neighbours for every 6-set. One contains the disjoint 6-sets, the other those with exactly one common element. This makes it possible to check both diagonals and to narrow the lists simultaneously for 512 bits. The diagonals are stored as a set of possible pairs, represented by the admissible vertices and the disjointness relation. In the variant small.hpp the numbers inside the 6-sets are encoded with 128 bits, in solve.hpp with 256 bits.

## Runs

| S | Log | Distinct (S,P) | Initial pairs R,C |
|---|---|---:|---:|
|401–405|sparse/log|617 507|11 327 662|
|406–418|avx/log2|1 993 326|43 194 923|
|419–427|avx/log3|1 748 957|45 548 390|
|428–435|avx/log4|1 844 692|55 025 066|
|436–437|avx/log5|509 581|16 386 413|
|438–441|avx/logw5|1 073 735|36 121 127|
|442–445|avx/logw6|1 155 746|41 385 920|
|**Total**| |**8 943 544**|**248 989 501**|

The values are cumulative within each log. The field goals counts the pairs (S,P), calls counts the initial pairs. The short version stopped at a protective check at S = 438, and a separate run from S = 442 stopped before its first finished value. Only finished sums enter the statistics. All unfinished stretches were recomputed with the 256-bit version. As a control, the vector version was additionally run for S = 401, log avx/log. It is not counted again in the total.

## Reproduction

Run `sh run.sh` from this directory. A GNU C++20 compiler is required and, for the vector part, a processor with AVX-512 including VPOPCNTDQ and VL. Use `-fno-strict-aliasing` and keep the assert checks enabled. The CPU time is not a counter to be verified.

In the directory avx the script `sh check.sh` checks the combinatorial part on 360 arrangements and compares the generation of the candidates P at eight points with an independent recursive enumeration of the 5-sets. The file test_wide.cpp adds extraneous 6-sets to check the transitions across the limits of 128 different numbers and of 512, 1024 and 1536 lines. It can be compiled instead of test.cpp from check.sh. The control labels need not give magic sums. The previous range and the reasons for relying on Morgenstern's published result are given in [s255-400](../s255-400/README.md).
