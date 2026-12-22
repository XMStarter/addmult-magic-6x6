# Eleven prime factors and nine or ten distinct primes

**Statement.** Suppose a 6×6 square contains 36 pairwise distinct positive integers. All six rows, six columns and two diagonals have sum S and product P. If Ω(P) = 11 and ω(P) equals 9 or 10, then S ≥ 1301. Here Ω counts prime factors with repetitions and ω without.

Three exponent types are considered. The labels 2, 3, 22 of the program correspond to the types (2,1⁹), (3,1⁸), (2,2,1⁷). The [theorem on pairwise products](../../howell/README.md) and the [exclusion of the product of 2³ and eight distinct odd primes](../e32/README.md) are used. In the latter case the program skips the tripled prime two. All additional restrictions are listed below.

## The smallest cell

Call a cell of degree Ω(x) ≥ 3 high. Let z be 1 if there is a cell with value 1 and zero otherwise. Let f be the number of cells that contain a prime. From the total degree 6·11 over the six rows we get

    h = Σ max(0, Ω(x)−2) = 2z + f − 6.

If h = 0, pad every cell with ones up to two factors. All 14 lines then carry the same multiset of factors. The theorem on pairwise products excludes this possibility. For z = 0 this leaves f ≥ 7. Hence for ω(P) = 10 there is a cell not exceeding the fourth smallest prime divisor of P, and for ω(P) = 9 one not exceeding the third. If z = 1, both bounds hold automatically.

**The exponent of two equals two.** By the parity of S, every line contains either one cell with exponent 2 or two cells with exponent 1. In the first case replace every occurrence of 2² by one formal symbol 4. All cells still have different factorisations, since coincidence of formal factorisations implies equality of the numbers. Every line now carries 10 symbols counted with repetitions. If the number of different symbols is m ≤ 10, every cell, except at most one empty cell and m one-symbol cells, has length at least two. The total length 60 is at least 70−m, so m = 10 and the length of every cell is at most two. The theorem on pairwise products applies again. From now on there are no cells divisible by 4.

If in addition ω(P) = 9 and z = 0, at most nine of the 12 even cells have degree ≤ 2. These are the prime two itself and its products with the eight odd primes. Hence h ≥ 3, whence f ≥ 9. All nine primes occur separately, and the smallest cell equals 2.

**One prime p occurs three times.** For z = 0 we have h ≤ 3. Of the 18 occurrences of p at most 11 can lie in cells of degree ≤ 2. These are p, two occurrences in p² and eight in products with other primes. Hence the high cells carry at least seven occurrences. Since the exponent of p in any cell is at most three, at least three high cells are necessary, and all three have total degree 3. Only one can contain p³; the others contain p at most twice. Therefore the high cells contain exactly seven occurrences of p, all the cells of degree ≤ 2 just named exist, and f = 9. The smallest cell does not exceed the smallest prime divisor of P.

If 2 is among the primes and p ≡ 3 (mod 4), then necessarily z = 1. Indeed, for z = 0 both cells 2 and 2p exist. Every line contains exactly one even cell 2c with c odd. The sum of the other five odd numbers is congruent to their product modulo 4. Consequently S ≡ 2 + P/(2c) (mod 4), and all c have the same residue modulo 4, which is impossible for 1 and p.

In the program, `minQ` finds an upper bound t for the smallest cell taking all these conditions into account. If t ≤ S/6, then by the arithmetic mean of the other five numbers

    3125P ≤ t(S−t)⁵.

Here we use that the function x(S−x)⁵ increases up to S/6. The inequality is first checked with L = 1300 instead of S, and then for every candidate S. In the second check rounding P/t down is allowed, which only weakens the requirement.

## Enumeration of the products

The primes with exponents greater than one are enumerated separately in increasing order, without restricting their position among the other primes. Each of them is at most L/3. For an odd prime r this follows from the fact that a line contains either a cell not smaller than r² ≥ 3r or two different cells divisible by r, with sum at least 3r. For 2 the restriction holds for L = 1300.

Let q be the largest prime with exponent exactly 1 and Q = P/q. The square contains exactly six different cells qc. None of them is divisible by 4. Among six different positive integers c at least one is not less than 7. Consequently q ≤ L/7. By the arithmetic mean of all six numbers P ≤ B = ⌊L⁶ / 6⁶⌋. Moreover, for 7q > L/6 the function x(L−x)⁵ decreases for x ≥ 7q. Hence the presence of a cell x ≥ 7q implies

    3125 Q ≤ 7(L−7q)⁵.

The upper bound `cap` for Q is the minimum of B/q and of the last restriction when it applies. It is a nonincreasing function of q. In `rec` it is checked that the set of primes can be continued to a complete one using the smallest available values. Every next variant can only increase the minimal product and decrease the admissible upper bound.

For every Q the primes with exponent 1 in Q are encoded by a bit mask s. The exponents of the repeated primes are written as one number e, equal to the exponent of the only repeated prime or to a+3b for two exponents a,b. The code of a divisor of Q is `base*s+e`, where base equals 3, 4 or 9 for the three exponent types respectively. In the case of divisibility the difference of the codes is the code of the quotient. The table X contains the numerical values of the divisors. The mark 1024 is added to the code when q is present.

## Enumeration of the lines

Fix a cell qc. The product of the other five cells equals Q/c. The function `gen` enumerates the partitions of its prime factors into five groups with strictly decreasing codes. Among the remaining factors the largest prime with exponent 1 in Q sets the top bit. If it exists, the next chosen code must contain this bit. After the next divisor is chosen, the remainder is computed by subtracting codes. The code 0 for the number 1 is admissible only as the last one. At least k−1 prime factors are necessary for k remaining cells, and Tᵏ ≥ kᵏR for the admissible sum T and product R of these cells. For fixed Q,c the partitions are kept in memory for the subsequent larger q, when the admissible sum L−qc no longer increases.

Through the cell qc there pass a row and a column with only one common cell. The two 5-sets of the same sum that complement qc must have no common codes. Hence, for a given sum, at least two different first codes and at least two different last codes must occur among all 5-sets. This necessary condition is applied in `record`.

For every S at least six different suitable c are needed. In `solve` the quantity `best+j+1` bounds from above the number attainable with j+1 values of c not yet considered. A value of the counter `num` of 10000 or more marks a sum already accepted. The number of different c itself cannot reach 10000, since the largest number of codes of divisors of Q is 768. When S is accepted, all lines are collected for it, including those that did not enter the preliminary counter.

## Check of the intersections

The check `verify` coincides with the check for squarefree P. Any two true lines meet in at most one cell, so all 14 lines are different. At least 36 cells occur in at least two lines and at least 12 in at least three. Rows with a cell that occurs only once are excluded.

From the candidates for rows and columns we successively remove the lines that lack five lines disjoint from them, or for which some cell has no intersection exactly in this cell. The true 12 rows and columns always survive. The diagonals are checked among all lines remaining after `verify`, regardless of whether they passed the check as rows and columns. At every point of a diagonal two intersections exactly at this point with candidates for rows or columns are needed.

Finally, we take the true line with the smallest index among the 12 rows and columns and regard it as a row. Five more rows and six columns must have larger indices. We enumerate six pairwise disjoint columns through different cells of this row. At every step at least five rows and two diagonals must remain that meet every column already chosen in exactly one point. The choice of six columns was never completed. If more than 1024 lines had been needed in some case, it would have been printed as unresolved.

## Result and reproduction

Under Linux with g++ and libstdc++ run `bash run.sh`. For bit sets of 1024 positions the method `_Find_first` of libstdc++ is used. The search by the single command `./fast 1300 2 3 22` took about 34 CPU seconds on the original machine. The output is empty. The script checks this and compares the log with the reference `flog1300` without the time field. All counters in the log are cumulative; the table gives their increments.

| Type of P | Products after the bounds | ≥6 cofactors before the check of 5-sets | Suitable pairs (P,S) after the check of 5-sets | Passed the intersection check of rows and columns |
|---|---:|---:|---:|---:|
| (2,1⁹) | 1 267 718 | 685 014 | 1 607 200 | 2 651 |
| (3,1⁸) | 434 917 | 294 606 | 1 245 232 | 693 |
| (2,2,1⁷) | 3 112 051 | 1 829 140 | 6 449 466 | 3 791 |
| Total | 4 814 686 | 2 808 760 | 9 301 898 | 7 135 |

In the worst case 183 lines entered the intersection check, and the capacity overflow counter `overflow` is zero. All essential arithmetic checks are in integers. For L = 1300 we have B = 103 455 268 347 050 and 3125B = 323 297 713 584 531 250, which is less than 2⁶³. The power L⁶, the fifth powers of sums and the products for `smallcap` and `cap` are computed in a 128-bit unsigned type. The code of any cell is at most 1791, and the sum of a line is at most 1300. The cumulative counters are 64-bit.

## Corollary for all products with eleven prime factors

[The restrictions on the number of distinct primes](../README.md) exclude ω(P) ≤ 8 for Ω(P) = 11. The cases ω(P) = 9 and 10 are treated above. For ω(P) = 11 the product is squarefree and the [stronger bound S ≥ 1901](../squarefree/README.md) applies. Thus **if Ω(P) = 11, then S ≥ 1301 is necessary**. Combined with the exclusion of Ω(P) ≤ 10 this gives Ω(P) ≥ 12 for any solution with S ≤ 1300. The statement of this folder does not cover arbitrary sums for Ω(P) = 11; those are excluded in the [main description](../README.md).
