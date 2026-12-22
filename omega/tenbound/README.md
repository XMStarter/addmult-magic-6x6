# A stronger restriction on the sum for Ω(P)=11

**Result.** For Ω(P)=11, ω(P)=10 there is no solution with S≤1900. Combined with the [exclusion of nine or fewer distinct primes](../README.md) and the [check of a squarefree product](../squarefree/README.md), this gives the general condition **S≤1900 ⇒ Ω(P)≥12**. This bound on the sum was later superseded: the cases ω(P)=10 and ω(P)=11 are excluded for every S, see the [main description](../README.md).

The [search with one doubled prime](../repeated/README.md) is used. If the number 1 is present, the minimum equals 1. Otherwise the number of cells that are primes is at least nine by the [bound on the excess degree](../../heavy2/README.md). They divide P. Hence with ten distinct primes the minimum does not exceed the second smallest prime divisor of P.

In [bound.cpp](bound.cpp), after the two smallest single primes are chosen, we combine them with the known doubled prime and obtain this second divisor t as the middle one of the three. On a line through the minimal cell m, by the inequality between the arithmetic and the geometric mean,

    P ≤ m ((S−m)/5)⁵ ≤ t ((S−t)/5)⁵   for 6t≤S.

Indeed, the right-hand side as a function of m increases up to S/6. For 6t>S the bound P≤(S/6)⁶ is used. The prime t itself is not required to be a cell. Using the earlier restriction in minQ does not change the rest of the algorithm. Each of the six rows contains the largest of the nine single primes once. The cofactors of these six cells are distinct, and through each of them there must exist two disjoint 5-sets. The full algorithm of the intersections with the two diagonals is described at the link above.

For L=1900 we have B=⌊L⁶/6⁶⌋=1 008 356 502 914 951 and 3125B=3 151 114 071 609 221 875 < 2⁶³. Before the division the sixth power of L and the numerator in smallcap are computed in 128 bits. The multiplications in the construction of the divisors are bounded by the product, the sums in the arrays do not exceed 1900, and the codes of the cells do not exceed 1791.

    g++ -std=c++17 -O3 -march=native bound.cpp -o bound
    ./bound 1300 2 >sol13 2>log13
    ./bound 1900 2 >sol19 2>log19

[The smaller run](log13) kept the earlier number of 2651 cases passed to the intersection check. In [the larger run](log19) 7 812 751 products were checked. After the selection by 5-sets 20 230 684 pairs (S,P) remained. Of these, 8128 passed to the intersection check. The maximal length of a list is 187, and nothing was skipped because of overflow. The file sol19 is empty, and the program finished with exit code 0.
