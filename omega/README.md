# Prime factors of the common product

**Result: Ω(P) ≥ 12 for every S.** No bound on the sum, on the product or on the largest cell is used. The proof excludes Ω(P) ≤ 10 by a counting argument and then excludes Ω(P) = 11 by cases, according to the number of distinct primes and to the factorisation types of the cells. The last case, eleven distinct primes with six cells that are products of three primes, is closed in [sf11/sixtriples](sf11/sixtriples/README.md).

Let Ω(x) be the number of prime factors of x counted with multiplicity and ω(x) the number of distinct prime divisors. In particular Ω(1)=ω(1)=0. The numbers must be positive integers and the 36 values must be **distinct**. All statements of this section use exactly these conditions. The degree of a cell x means Ω(x).

## Ω(P) ≥ 11 is necessary

Since the product of all cells equals P⁶, their total degree is 6Ω(P). Among the 36 cells there are at most one cell equal to 1 and at most ω(P) primes. Therefore

    6Ω(P) ≥ 2(36−1)−ω(P) ≥ 70−Ω(P).

If Ω(P) = 10, all inequalities become equalities. The board must contain the number 1, ten distinct primes and 25 cells with exactly two factors. Pad the factorisation of every cell with ones up to two factors. Then every one of the 14 lines carries the same multiset of ten primes and two ones. By the [theorem on pairwise products](../howell/README.md) such a square necessarily has a repeated value. Hence Ω(P) ≥ 11.

## Preliminary bound for Ω(P) = 11

At least eight distinct primes are needed. Indeed, with six or fewer primes there are at most 1+6+21=28 distinct numbers of degree at most two. So at least eight cells have degree at least three, and the total degree is at least 70−6+8=72, whereas 66 is required.

For seven primes we take all exponent vectors of the divisors of P, writing e for the exponent vector of P. For any positive weights w the sum of the 36 smallest weights of divisors must not exceed 6(w·e). In [count.py](count.py) unit weights suffice for the first four variants with seven primes. For the type (2,2,2,2,1,1,1) the weights (2,2,2,2,3,3,3) give 153 > 150. With eight primes the type (4,1,1,1,1,1,1,1) is excluded by the weights (1,2,2,2,2,2,2,2), with the result 113 > 108. [The log](count.log) contains all partitions of 11 into seven or more positive parts. The mark OK means only that this filter is passed.

[A separate proof](e32/README.md) excludes the type (3,2,1,1,1,1,1,1). There 16 cell sets reduce to ten arrangements with correct products, and all ten are excluded by the sums. Some cases with nine distinct primes are treated in the same place.

## Three doubled and five single factors

The generator [sets.py](sets.py) considers P = a²b²c²p₁p₂p₃p₄p₅. The symbols 12345 stand for p₁,…,p₅ and a hyphen stands for the empty product. Let z be one if the number 1 is present and zero otherwise. Let m₀ and m₁ be the numbers of missing single cells among a,b,c and among the other five primes respectively. For the cells of degree at least three the sum of the excesses of the degree over two is

    H = 66−72+2z+(8−m₀−m₁) = 2+2z−m₀−m₁.

These cells carry at most 3H occurrences of factors. Each of a,b,c has at most ten occurrences in cells of degree one and two, and at most nine without the corresponding prime cell itself. Twelve occurrences of each are required. Hence 3H ≥ 6+m₀ and m₀+m₁ ≤ 2. In total at most 3H−6−m₀ occurrences are left for the other five primes in cells of degree three or more.

The generator chooses the missing single cells up to permutations of the primes of each multiplicity. It then builds distinct cells of degrees three to six, in increasing order of degree and lexicographically within one degree. The stabiliser of the cells already chosen makes it possible to keep the lexicographically first variant at every step. For the full list of possible pairs of the eight primes, with the three allowed squares, the excess degrees are computed. The procedure miss enumerates the set of removed pairs, processing the labels in order and subtracting the double contribution of a square. Choosing a canonical representative leaves [32 779 cell sets](boards2). Their numbers start from one.

For every cell set, [pair.cpp](pair.cpp) builds all lines with the required product. Four bits are reserved for every exponent in the subtraction; the top bit signals a deficit, since the initial componentwise bound is two. A crossing row and column are chosen through the label with the fewest variants. Both diagonals are obligatory already at this point. For every next line the label with the fewest variants is chosen among those belonging to already chosen lines of one direction only. In the other direction it will necessarily be used. Rows and columns are checked for being disjoint from the lines of their own direction and for meeting each crossing line in exactly one cell. The lists of diagonals are narrowed at every choice. For short lists the future lines are additionally filtered by the union of the admissible disjoint pairs of diagonals. In a finished board the bijections of rows onto columns given by the two diagonals must differ by an involution without fixed points. The program prints only arrangements with correct products; the sums are to be checked separately.

Reproduction from this folder under Linux with GCC and AVX-512 support, including VPOPCNTDQ.

```sh
python3 count.py >count.log
python3 sets.py >boards2 2>setlog2
g++ -std=c++20 -O3 -march=native -fno-strict-aliasing pair.cpp -o pair
./pair 5 6 1 32779 <boards2 >multi5 2>log5
./pair 4 4 1 32779 <boards2 >multi4 2>log4
./pair 3 3 1 3000 <boards2 >sample3 2>partial3
sed /^CPU=/d partial3 >samplelog3
python3 compare.py
```

[A squarefree product](squarefree/README.md) requires S ≥ 1901 whatever the number of prime divisors.

## Exclusion of the type (2,2,2,1,1,1,1,1) by strict inequalities

**Result for Ω(P) = 11: at least nine distinct prime divisors of P are necessary.** There are no restrictions on the sizes of the primes or on the sum here. The proof uses the [theorem on pairwise products](../howell/README.md), the bounds above, the [type with a cube and a square](e32/README.md) and the following result.

[An independent algorithm](independent/README.md) enumerates the positions of the five single primes on all 14 lines. Of the six occurrences of each, exactly two must lie on the two diagonals, one on each. The doubled primes are fitted by means of 14 763 masks and a comparison with the 32 779 admissible cell sets. The script [run.sh](run.sh) reproduces this branch, which is the main one for the proof. The enumeration by pair.cpp and the 2-adic filter are not needed for it. [The list](independent/solutions) contains 11 131 arrangements with equal products from 5634 cell sets, including repetitions under symmetries. It suffices to prove that the sums are incompatible for every arrangement. [The comparison](compare.py) matches the completed parts of the first enumeration against the second one by the coincidence of unnumbered rows, columns and diagonals up to transposition.

### Positive variables

For each of the 8! orders of the primes write them as r₀ < … < r₇. Introduce the strictly positive variables

    d₀ = r₀−1,   dᵢ = rᵢ−rᵢ₋₁ (i>0),   Xᵢ = rᵢ−1 = d₀+…+dᵢ.

In every cell expand the product of the factors (1+Xᵢ), with repetitions. The constant term of the sum of a line equals 6, and the linear part is the same for all lines because the multiplicities are fixed. All other terms have degrees from 2 to 4, since no arrangement has a cell of higher degree. Every single sum polynomial has nonnegative integer coefficients.

### Fast comparisons

[orders.cpp](orders.cpp) checks all 11 131 · 40 320 orders. The symbols corresponding to the variables 0 to 7 in the input are abc12345. A permutation in [survive](survive) is written in **decreasing** order, together with the number of the arrangement and the number of the cell set, counted from one. In the code kord gives the ranks in increasing order.

For two upper segments U ⊆ V of the order we count, for every line, the number of ordered pairs of occurrences inside one cell such that the first belongs to U and the second to V. Different positions in a cell are counted, also when they carry the same letter. If U and V consist of the letters of rank at least i and j respectively, i ≥ j, this is the coefficient of dᵢdⱼ in the quadratic part for i>j and twice the coefficient for i=j. The mask cmp[U][V] contains the relation "not less than" on the 14 lines for this number. The masks are intersected as the order is chosen. On a complete order the pairs of lines remain in which the first dominates the second in all quadratic terms.

If every cell of degree at least three of the second line also occurs in the first, then all terms of higher degree of the first are not smaller either. The mask fast implements this condition. In the check strong the common cells are removed and we try to assign to every remaining high-degree cell of the second line a separate cell of the first with at least as many factors. For this the ranks of its factors, in decreasing order, must be at least the corresponding ranks of the original cell. Then every term of degree three or more in the expansion of the original cell can also be obtained in the assigned one by choosing the same positions. All other terms are nonnegative. The greedy matching is used only when it succeeds.

In both cases the inequality is strict in at least one coefficient. Indeed, different lines give different sums of formal monomials in the independent rᵢ, since the board has 36 distinct monomials. The affine change to the dᵢ is invertible, and the constant and linear parts are equal after it. Hence under these checks the sums of the two lines cannot be equal.

### The remaining 8068 orders

Every record in [proof](proof) corresponds to a line of the file [survive](survive). It contains a list of pairs consisting of a monomial in d and 14 integer coefficients with zero sum. A monomial is given by a list of indices; the empty list denotes 1. The linear combination of the sums of the rows, columns and diagonals is multiplied by this monomial, and the results are added over the record. The resulting polynomial must vanish if all 14 sums are equal.

[cert.py](cert.py) expands all nonlinear terms again with integer coefficients. The constant and linear parts of the combinations are identically zero. We check that all coefficients are nonnegative and that at least one is strictly positive, which is incompatible with a zero value for positive d. This succeeded in all 8068 cases. Constant coefficients were sufficient in 7643 records, and 425 records also needed coefficients of the first degree. [Log of the check](verified). The search for the combinations in find.py and repair.py used numerical optimisation. The repeated check by the command `python3 cert.py` is independent of the numerical solver and uses only the Python standard library. For a full reproduction, from the generation of the cell sets to the check of the certificates, run `sh run.sh`, keeping the asserts enabled in Python and C++.

An additional [condition on the degrees of two cells](../heavier/README.md) applies to an arbitrary P.

Together with the [check for nine and ten distinct primes](repeated/README.md) and the [case without repetitions](squarefree/README.md), this gave Ω(P) ≥ 12 for S ≤ 1300.

**One more restriction for Ω(P)=11.** The case of [one tripled prime and eight single ones](e3/README.md) is excluded independently of S. Consequently only three exponent types remain: (2,2,1⁷), (2,1⁹) and (1¹¹).

## Refinement for Ω(P)=11

[The check of two doubled and seven single primes](e22/README.md) closed the last case of nine distinct factors. Now **ω(P) ≥ 10** is required, that is, only (2,1⁹) and (1¹¹) are possible.

Every cell has at most four prime factors counted with multiplicity. Indeed, the [bound by 5-sets](LOCAL.md) first gives the upper bound five, and the [computation for one doubled prime](ten/README.md) and the [computation for all single primes](sf11/proofs/README.md) excluded all cases of degree five.

There must be at least three cells of degree three or more. By the [exclusion of a single higher cell](../heavier/README.md) there are at least two such cells. With exactly two, and with the restriction on the maximal degree, the profiles 33, 43 and 44 remain. The first is excluded [for all variants](../heavy2/README.md). The profiles 43 and 44 are excluded for [ten distinct primes](ten2/README.md) and for [eleven distinct primes](sf11/proofs/README.md).

[A stronger bound by the second prime](tenbound/README.md) excluded S≤1900 for the remaining case ω(P)=10. For ω(P)=11 this had been done earlier. As a result, **Ω(P)≥12 was necessary for S≤1900**. The branch ω(P)=10 is closed completely below, and the branch ω(P)=11 is closed completely in [sf11/sixtriples](sf11/sixtriples/README.md); therefore Ω(P)≥12 is necessary for every S.

## The number of prime cells

Let z be 1 if the number 1 is present and zero otherwise, and let f be the number of primes among the 36 cells. For Ω(P)=11 the sum of Ω(x) over the cells is 66. Hence the quantity h=Σₓ max(Ω(x)−2,0) equals 2z+f−6.

It was shown above that at least three cells have Ω(x)≥3. If h=3, exactly three of them have degree three. All such cases were checked separately for [10](ten3/README.md) and [11](sf11/triples/README.md) distinct primes. In the first case 6693 schemes led to 102 232 orders; in the second case 831 schemes led, after the ternary check and the comparisons, to 734 710 orders. All are excluded, with an exact check of the certificates.

Thus h≥4 and f≥10−2z. In particular, eight prime cells are needed if the number 1 is present and ten if it is not. For ten distinct primes [all the other variants of three cells of higher degree](o10high/README.md) are excluded as well.

## The number of cells with three or four prime factors

In addition, for Ω(P)=ω(P)=11 the profiles [444 and 443](sf11/proofs/README.md) and [433](sf11/433/README.md) are excluded. Together with the profile 333 this exhausts all variants of exactly three cells of higher degree. For ten primes the same profiles were treated above. Hence for Ω(P)=11 **at least four different cells** contain three or four prime factors counted with multiplicity.

[For ω(P)=10 the presence of the number 1 is proved](no1/README.md) when Ω(P)=11. This conclusion takes into account the exact check of a further 1870 schemes with four cells of degree three and without the number 1.

## The number 1 for Ω(P)=11

If ω(P)=11 and z=0, we get 4≤h=f−6≤5. So the remaining possibilities were four cells of degree three, five cells of degree three, or three cells of degree three and one of degree four. [The three profiles without the number 1](sf11/noone/README.md) are excluded, with both diagonals taken into account. Hence for Ω(P)=11, whatever the number of primes, the 36 numbers include the number 1, at least eight primes and at least four numbers of degree three or four. These bounds do not depend on a bound for the maximum.

## The case of one doubled prime

For ω(P)=10 and Ω(P)=11 the [three profiles with four higher cells](unit10/README.md) are excluded. Now at least five cells with three or four factors and at least nine separate prime cells are needed. In this case h≤6, so at most one cell of degree four is possible. The profiles 43333, 33333 and 333333 remained.

Then [the 46 689 schemes of the profile 43333 were excluded](unit10/README.md), with a final check of 18 655 orders. Consequently, with one doubled prime there are no cells of degree four at all, and 33333 and 333333 remain.

For eleven distinct primes [4433 and 44333 are excluded](sf11/two4/README.md): 1 204 schemes and 2 386 779 orders. Hence for Ω(P)=11 in general at most one cell with four prime factors is possible.

For 11 distinct primes and one cell with four factors the [profile 4333 with the number 1](sf11/one4/README.md) is excluded. All of the 3 852 866 orders in 2 739 schemes are rejected. Hence for Ω(P)=11, if there is a cell of degree four, at least four cells of degree three and ten prime cells are needed in addition. Without a cell of degree four and with multiplicities the necessary number of cells of degree three is smaller.

With one doubled prime the [profile 33333 is excluded](final33333/README.md). Only 333333 remains, that is, exactly the number 1, 10 prime cells, 19 cells with two factors and 6 with three. For six schemes of the profile 33333 the proof obtained can be compared with an [independent exclusion of all orders at once](two_adic/README.md).

For the only remaining profile with one doubled prime and six cells of degree three, [139 125 schemes and 16 090 566 orders were checked](unit10/README.md). The contradiction for the last [87 311 orders](final333333/README.md) is confirmed by a repeated integer check. Consequently ω(P)=10 is impossible for Ω(P)=11.

## The case of eleven distinct primes

For Ω(P)=ω(P)=11 the [last profile with a cell of degree four](sf11/one4last/README.md) is excluded. Of its 4 693 schemes, 1 324 are discarded by the powers of three and a further 1 745 by the powers of two. For the other 1 624 schemes 9 333 131 orders of the primes were checked. Together with the exclusion of [four cells of degree three](sf11/many3/README.md) this gives the following necessary conditions. If Ω(P)=11, the cells are 1, exactly t+4 primes, 31−2t products of two primes and t products of three primes, where t=5, 6 or 7. All primes in the product of one cell are distinct.

The variant t=7 is excluded completely. After the [checks by moduli](sf11/seven/README.md) 2 494 schemes remained. [The final check](sf11/sevenfinal/README.md) excluded the 29 795 391 orders that reached the comparison of the sums. This leaves t=5 and t=6.

[Five cells of degree three are excluded as well](sf11/many3/README.md). This leaves t=6, that is, the number 1, ten primes, 19 pairs and six triples.

[The last profile, 333333 with the number 1](sf11/sixtriples/README.md), is excluded for all 18 265 schemes: 4 599 by the powers of three, 7 088 by the powers of two, and the remaining 6 578 by integer certificates for 39 386 075 orders of the primes, apart from six schemes excluded as a whole by 2-adic certificates. Consequently Ω(P)=11 is impossible and **Ω(P) ≥ 12**.
