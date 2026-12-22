# The profile 333333 with the number 1

The product P is squarefree and contains exactly 11 prime factors. Six cells contain three factors each (they are called triples), and the others at most two. The number 1 is on the board. All 14 lines are used, including both diagonals. No limits on the sum or on the product are imposed.

To reproduce, run `bash run.sh` in this folder. Bash, GCC with support for C++20 and `__int128`, the headers and libraries of GMP with C++ support, Python 3, XZ Utils and the neighbouring folders of the repository are needed. The `assert` checks must be enabled. The construction of `../catalog` can be reproduced separately by the command `(cd .. && bash run.sh)`.

## Partition of the schemes

The program `extract.py` extracts all 18 265 records of `../catalog` with the profile 333333. All 14 lines are checked in every scheme. On every line all eleven symbols occur once each, so the equality of the products is established before the sums are checked. Every scheme has one cell equal to 1, ten single primes, 19 pairs and six triples.

The schemes of this profile are numbered from one in the order of the catalogue. The list `three.ids` contains 4 599 schemes excluded by powers of three. The list `two.ids` contains 7 088 other schemes excluded by powers of two. The program checks that there are no repetitions or intersections and that all numbers belong to the range from 1 to 18 265. For the other schemes the number of orders of the primes to be checked is reduced by the comparison of the lines, and then integer certificates are applied.

## Divisibility checks

The ternary check uses `../../square11/chart.cpp`. The justification is given in `../../e22/three/README.md`, and the specifics for 11 different primes in `../../square11/README.md`. All 4 599 eliminations are confirmed anew on the corresponding schemes of the full catalogue. A control record from the group of the direct enumeration is appended at the end. The program must print only the number 4 600, which at the same time confirms that all input records were read. The control record itself is checked on a par with all schemes of the direct enumeration.

The binary check is described in [THEORY.md](THEORY.md) and [DEEP.md](DEEP.md). The implementation `deep.cpp` is adapted from `../seven/deep.cpp`. For an equal number of nonzero elements the rows are ordered by index. For every number of the group `two.ids` the program must return the code −1 and zero unresolved initial masks. No other code serves as a ground for excluding a scheme. The limits per mask are 1 300 nodes and 12 extended nodes. To build the lists, the general ternary result for the 61 931 schemes was first applied to the profile, and then `deep.cpp` was run on the remaining 13 666 schemes. Only the eliminations actually used are checked in the reproduction.

## Comparison of the lines

The remaining 6 578 schemes in the order of the catalogue are divided into 80 parts b00,…,b79 by the remainder of the number of the scheme in the reduced list modulo 80, starting from zero. For every part the file `counts` gives the number of schemes and three numbers of orders, those remaining in succession after the comparison of the lines and after the two modules that check the certificates. The working files with the full list of orders and the unpacked certificates are reused for every next part.

The enumeration of the orders in decreasing order of the primes in `order.cpp` follows the proof in `../proofs/README.md`. The original implementation is given there too. Here the computation of the signs of the differences is accelerated. For every pair of lines and every subset U the differences ΔH(U) of the number of pairs in the cells and ΔW(U) of the number of factors of the high cells contained in U are stored in advance. For every inclusion U⊆V the quantity

    ΔH(U) + ΔH(V) − ΔH(V∖U)

is checked for both signs. For U=V the signs of ΔW(U) are taken into account in addition. On one line the sum of the degrees of all cells is 11 and the degree of each is at most 5, so the number of pairs does not exceed 22 by the inequality r(r−1)/2≤2r. Hence |ΔH|≤22, |ΔW|≤11, and all intermediate differences are at most 66 in absolute value. The use of signed bytes is exact. The first block covers 64 comparisons during the construction of the prefixes, the second covers the remaining 27 comparisons on complete orders. The unused bits of the second block are marked as passed. Grouping the bytes through AVX2 or AVX-512 gives the same sign masks. A scalar computation is provided for the case when they are absent.

## Totals of the stages

| Schemes | Orders after the comparison of the lines | After frontcheck | After second |
| ---: | ---: | ---: | ---: |
| 6 578 | 39 386 075 | 234 420 | 306 |

Every certificate contains integer weights for the six rows, the six columns, the main and the secondary diagonal. The sum of the weights in every set is zero, so the weighted sum of the values of the lines must be zero. Every checking module reads exactly one record per input order. The first two modules pass the unconfirmed orders to the next stage, keeping the sequence.

Let p₀>…>p₁₀ be the primes, Xᵢ=pᵢ−1 and dᵢ=Xᵢ−Xᵢ₊₁ for i<10, d₁₀=X₁₀. All dᵢ are positive. Introduce also

    g = (21,19,17,15,13,11,9,7,5,3,2).

Write pᵢ=gᵢ+Σ_{j≥i}uⱼ. Then uⱼ≥0, since two neighbouring primes differ by at least two, except possibly the last pair. For the short notation of 12 numbers we take the weights of the lines with numbers from 1 to 10 and then 12, 13, numbered from zero. The weight of line 11 is zero. The weight of line 0 is recovered from the condition that the sum of the weights is zero.

## Binary records

After unpacking, one initial byte in the files `.front.xz` corresponds to every order. The history contains up to 12 vectors and is empty at the start of every file.

* A zero byte passes the order to the next stage without changing the history.
* A byte from 1 to 12 selects the corresponding vector of the history, numbered from one. The vector is swapped with the first.
* The byte 13 introduces a new vector of 12 integers. The vector is inserted at the beginning of the history, and on overflow the last one is removed.

Every number x of a new vector is encoded by the integer 2x for x≥0 or −2x−1 for x<0. Groups of seven bits are written from the lowest to the highest. The top bit of every byte shows whether more groups of this number follow. The restriction |x|≤10¹¹ is checked. The short notation of the weights is used.

`frontcheck.cpp` checks the files `.front.xz`. All coefficients of the resulting polynomial in the uⱼ must be nonnegative and the constant term positive. For every possible set of ranks in one cell the product is expanded directly with this substitution. The coefficients of the vectors on the 364 monomials of degree at most three are stored, ordered lexicographically by triples of indices padded with zeros on the left. For all sets, including repeated ones, the sign of every coefficient of the weighted sum is checked. The sum of the absolute values of the coefficients of one cell before the multiplication is at most 32³. The sum of the absolute values of all 14 weights is at most 24·10¹¹, so every intermediate result does not exceed 36·24·10¹¹·32³<2⁶³ in absolute value.

## Parsing of the second stream

The module `second.cpp` checks the files `.second.xz`. Every line gives an array whose first number determines the kind of the certificate. The value `null` passes the order to the final stage.

* Kinds 1 and 2 contain one set of 14 weights for every variant of the shift given below. For kind 1 the general variant is checked, and for kind 2 all three particular variants are checked.
* Kind 3 uses eleven sets of 14 weights with the multipliers dᵢ. Expanding the products as ∏(1+Xᵢ), we discard the common part 6+Σ Xᵢ on every line. The pairwise products and the cubic terms of the triples remain. For each of these cubic terms with every multiplier dᵢ the coefficient must be nonnegative. After Xᵢ=Σ_{j≥i}dⱼ is substituted in the pairwise products and they are multiplied by the corresponding dᵢ, monomials of the third degree in d are obtained. Nonnegativity of all their coefficients and strict positivity of at least one from both groups together are checked.
* Kind 6 contains an array of indices i,j from 0 to 10 and two short sets of weights. On the region uᵢ≥uⱼ, in the combination with the first set of weights we replace uᵢ by vᵢ+uⱼ. On the region uⱼ≥uᵢ, in the second combination we replace uⱼ by vⱼ+uᵢ. Here vᵢ and vⱼ are nonnegative on the corresponding regions. The binomial formula with degree at most three is used for the expansion.
* Kind 7 gives twelve short sets with the multipliers 1,u₀,…,u₁₀.

Kinds 1, 2, 6 and 7 are checked by expanding the whole cells under the substitution

    pᵢ = aᵢ + Σ_{i≤j<L} uⱼ.

| Variant | a | L |
| --- | --- | ---: |
| General | 21,19,17,15,13,11,9,7,5,3,2 | 11 |
| p₁₀=2 | 21,19,17,15,13,11,9,7,5,3,2 | 10 |
| p₁₀=3 | 23,21,19,17,15,13,11,9,7,5,3 | 10 |
| p₁₀≥5 | 25,23,21,19,17,15,13,11,9,7,5 | 11 |

Such a representation exists by the same bound for the difference of neighbouring primes. Kinds 6 and 7 use the general variant. In every variant checked, nonnegativity of all coefficients and strict positivity of the constant term are needed.

For the kinds 1, 2, 3 the input weights are at most 10¹⁶ in absolute value. For the kinds 6 and 7, when at least one decimal representation is longer than 25 digits, unbounded GMP arithmetic is applied; otherwise signed 128-bit arithmetic is used. The sum of the coefficients of the product of one cell before the multiplication by the weights does not exceed 36³. After the splitting of the region in kind 6 this bound is multiplied by at most 8. The sums with the weights do not exceed 12·36·24·10²⁵·8·36³<2¹²⁷ in absolute value. In kind 3 each of the 12 lines of differences has at most 22 pairs on each of the two lines compared, and the substitution into every pair gives at most 121 terms. The resulting coefficients fit into the same bound by a wide margin.

## The final stage

The files `.fin.xz` are checked with unbounded integer arithmetic in the local `validate.py`. The justification of the kinds 0 and `mixed` is given in `../proofs/README.md`, and of the kinds `shifted` and `min` in `../triples/README.md`. The kinds `shifted` and `min` allow all eleven multipliers uⱼ simultaneously. The kind `more` uses the general substitution and, in addition, sets of weights with the multipliers u₁₀uⱼ for 0≤j≤10. A second series of such products u₉uⱼ is also possible. Every set has zero sum of weights. After the whole cells are expanded, all coefficients of the combination must be nonnegative and the constant term positive. In kind 0 the ordinary comparison R_H≥R_G is used here.

In the check of `mixed`, the weight of a cell is first taken as the sum of the weights of its row, its column and those diagonals to which it belongs. Every pair Xᵢ Xⱼ in it, after multiplication by Xₗ, falls into the position (l,i,j) of a three-dimensional table. The terms from the additional inequalities are taken into account with the same signs as in `../proofs/verify.py`. For the substitution Xᵢ=Σ_{j≥i}dⱼ the partial sums along every axis are computed, and then the values at the positions that pass into one another under permutations of the indices are added. In this way every contribution to the coefficient of the corresponding commutative monomial is counted exactly once. For higher degrees the coefficients in X are stored, as in the original check.

## Search for the weights

The subfolder `search` contains an optional search for the weights in floating point with a subsequent passage to integers. Run `bash search/attempt.sh` after the main check. NumPy, SciPy, and the headers and libraries of GMP with C++ support are needed for this part. The weights found numerically may depend on the implementation of the simplex method and on the platform. The search programs and the numerical libraries are not used to check the attached files.

To find the weights, `front.cpp` uses the device from many3/accelerate.cpp. Instead of expanding the cubic part, the comparisons of the triples and the signs of the total weights of the upper sets are taken into account. These simplifications are not used in `frontcheck.cpp`, where every coefficient is checked directly. The programs `cut.cpp` and `compact.cpp` are adapted from many3. The first looks for a splitting into two regions for kind 6, the second for an affine combination for kind 7. At the stage `liftfast` the choice of the column of the simplex tableau is normalised by the length of the edge. The lengths are updated every sixteen pivots. For a flexible choice of weights on the remaining orders, `bound.cpp` considers a lower bound for the pair of the first ranks of every high cell. Then `mixplus.cpp` works with the exact monomials of degree four. For every monomial the initial lower bound is the three factors with the smallest ranks multiplied by the product of bᵢ−1 over the other positions. The program introduces the remainders after these bounds are subtracted and adds comparisons between monomials as needed. When rounding is difficult, the exact solution of the linear system of the current basis is checked using GMP. In `repair.py` the sum of the weights of the additional inequalities is minimised under a positive lower bound on the sum of the coefficients. Shifts are used for several special cases. Neither the outcome of the numerical search nor the additional constraints of the numerical optimisation serve as a ground for discarding orders.

## Result

A repeated run of `bash run.sh` confirmed the modular exclusions, the six 2-adic exclusions of schemes and all integer certificates in the 80 parts. The log is in `verified.log`. For every scheme of the direct enumeration the numbers of orders after the first 64 comparisons and after the check of all pairs of lines were compared. In total 132 072 834 and 39 386 075 orders respectively remained at these two stages.

Of the 39 386 075 orders the module frontcheck excluded 39 151 655 and second 234 114 more. At the last stage the remaining 306 were checked.

| Kind | Number |
| --- | ---: |
| `0` | 3 |
| `mixed` | 125 |
| `shifted` | 114 |
| `min` | 2 |
| `more` | 56 |
| `two_adic` | 6 |

A record `two_adic` means that the scheme of this order is excluded as a whole, for any order of the primes, by the powers of two in the numbers pᵢ−1. In this way the six orders for which no integer certificate was found are closed: one in each of the parts b16, b25, b43, b57, b64 and b78. The program `two_adic/tacheck.py` checks the six certificates before the parts are processed, and its computations are exact. A record is accepted only if the line of the scheme coincides with one of the six that were checked. The justification and the contents of the check are given in [two_adic/README.md](two_adic/README.md).

Thus the profile 333333 for a squarefree product of eleven primes is excluded, with no restrictions on the sum or on the product.
