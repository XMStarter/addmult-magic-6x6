# The profile 433333 with the number 1

The product P is squarefree and contains exactly 11 prime factors. One cell contains four factors, five more cells contain three each, and the others at most two. The number 1 is on the board. All 14 lines are used, including both diagonals. No limits on the sum or on the product are imposed.

To reproduce, run `bash run.sh` in this folder. Bash, GCC with support for C++20 and `__int128`, Python 3, XZ Utils and the neighbouring folders of the repository are needed. The `assert` checks must be enabled. The construction of `../catalog` can be reproduced separately by the command `(cd .. && bash run.sh)`.

## Partition of the schemes

The program `extract.py` extracts all 4 693 records of `../catalog` with the profile 433333. All 14 lines are checked in every scheme. On every line all eleven symbols occur once each, so the equality of the products is established before the sums are checked. Every scheme has one cell equal to 1, all eleven single primes, 18 pairs, five cells of degree three and one of degree four.

The schemes of this profile are numbered from one in the order of the catalogue. The list `three.ids` contains 1 324 schemes excluded by powers of three. The list `two.ids` contains 1 745 other schemes excluded by powers of two. The program checks that there are no repetitions or intersections and that all numbers belong to the range from 1 to 4 693. For the other schemes the number of orders of the primes to be checked is reduced by the comparison of the lines, and then integer certificates are applied.

## Divisibility checks

The ternary check uses `../../square11/chart.cpp`. The justification is given in `../../e22/three/README.md`, and the specifics for 11 different primes in `../../square11/README.md`. All 1 324 eliminations are confirmed anew on the corresponding schemes of the full catalogue. A control record from the group of the direct enumeration is appended at the end. The program must print only the number 1 325, which at the same time confirms that all input records were read. The control record itself is checked on a par with all schemes of the direct enumeration.

The binary check is described in [THEORY.md](THEORY.md) and [DEEP.md](DEEP.md). The implementation `deep.cpp` is adapted from `../seven/deep.cpp`. For an equal number of nonzero elements the rows are ordered by index. For every number of the group `two.ids` the program must return the code −1 and zero unresolved initial masks. No other code serves as a ground for excluding a scheme. The limits per mask are 1 300 nodes and 12 extended nodes. To build the lists, the general ternary result for the 61 931 schemes was first applied to the profile, and then `deep.cpp` was run on the remaining 3 369 schemes. Only the eliminations actually used are checked in the reproduction.

## Comparison of the lines

The remaining 1 624 schemes in the order of the catalogue are divided into 24 parts b00,…,b23 by the remainder of the number of the scheme in the reduced list modulo 24, starting from zero. For every part the file `counts` contains the number of schemes, the number of orders of the primes after the comparison of the lines, the number of orders after `intcheck` and then after `second`. During the check the working files with the full list of orders and the unpacked certificates are reused for every next part.

The enumeration of the orders in decreasing order of the primes in `order.cpp` follows the proof in `../proofs/README.md`. The original implementation is given there too. Here the computation of the signs of the differences is accelerated. For every pair of lines and every subset U the differences ΔH(U) of the number of pairs in the cells and ΔW(U) of the number of factors of the high cells contained in U are stored in advance. For every inclusion U⊆V the quantity

    ΔH(U) + ΔH(V) − ΔH(V∖U)

is checked for both signs. For U=V the signs of ΔW(U) are taken into account in addition. On one line the sum of the degrees of all cells is 11 and the degree of each is at most 5, so the number of pairs does not exceed 22 by the inequality r(r−1)/2≤2r. Hence |ΔH|≤22, |ΔW|≤11, and all intermediate differences are at most 66 in absolute value. The use of signed bytes is exact. The first block covers 64 comparisons during the construction of the prefixes, the second covers the remaining 27 comparisons on complete orders. The unused bits of the second block are marked as passed. Grouping the bytes through AVX2 or AVX-512 gives the same sign masks. A scalar computation is provided for the case when they are absent.

## Totals of the stages

| Schemes | Orders after the comparison of the lines | After intcheck | After second |
| ---: | ---: | ---: | ---: |
| 1 624 | 9 333 131 | 49 370 | 5 590 |

Every certificate contains integer weights for the six rows, the six columns, the main and the secondary diagonal. The sum of the weights in every set is zero, so the weighted sum of the values of the lines must be zero. Every checking module reads exactly one record per input order. The first and the second module pass the unconfirmed orders to the next stage, keeping the sequence.

## Strengthened comparison of the high cells

Let p₀>…>p₁₀ be the primes, Xᵢ=pᵢ−1 and dᵢ=Xᵢ−Xᵢ₊₁ for i<10, d₁₀=X₁₀. All dᵢ are positive. Two different bounds are used, with the vectors

    b = (31,29,23,19,17,13,11,7,5,3,2),
    g = (21,19,17,15,13,11,9,7,5,3,2).

For every i we have pᵢ≥bᵢ by the list of the first 11 primes. For i≤j we have Xᵢ−Xⱼ≥gᵢ−gⱼ, since two neighbouring primes differ by at least two, except possibly the last pair.

When the products are expanded through 1+Xᵢ, the sum of a line contains the common part 6+Σ Xᵢ. The rest is the sum over the cells A of the expressions

    Q_A = Σ_{i<j, i,j∈A} Xᵢ Xⱼ,
    R_A = Σ_{T⊆A, |T|≥3} ∏_{i∈T} Xᵢ.

For a high cell R_A is positive. Fixing a pair i,j of A and keeping only the terms with this pair, we get

    R_A ≥ (∏_{k∈A∖{i,j}} bₖ − 1) Xᵢ Xⱼ.

For A={i,j,k,l} a stronger bound is applied. The decomposition into two complementary pairs gives the exact identity

    R_A = (pₖpₗ−1) Xᵢ Xⱼ + (Xᵢ+Xⱼ) Xₖ Xₗ.

Hence for every chosen pair i,j we take

    R_A ≥ (bₖbₗ−1) Xᵢ Xⱼ + (bᵢ+bⱼ−2) Xₖ Xₗ.

Consider also two different high cells H and G with |H|≥|G|. First suppose that |G|=3. Let a₀,a₁,a₂ be the first three indices of H in increasing order and v₀,v₁,v₂ the indices of G in increasing order. For aᵢ≤vᵢ for all i introduce

    D = Σ_{i=0}² (g_{aᵢ}−g_{vᵢ}) (∏_{j<i} X_{vⱼ}) (∏_{j>i} X_{aⱼ}).

Replacing the factors of the product one after another in the order 0,1,2, we get R_a−R_G≥D, where a={a₀,a₁,a₂}. If H has a fourth index k, then R_H=pₖ R_a+Xₖ Q_a. Hence in both cases

    R_H ≥ c(R_G+D)+(c−1)Q_a,

where c=1 for a cell of degree three and c=bₖ for a cell of degree four.

## Binary records of the first stage

After unpacking, one initial byte in `.proof.xz` corresponds to every order. The history contains up to 12 vectors; it is empty at the start and is cleared when passing to the next part.

* A zero byte passes the order to the next stage without changing the history.
* A byte from 1 to 12 selects the corresponding vector of the history, numbered from one. The vector is swapped with the first.
* The byte 13 introduces a new vector of 48 integers. The vector is inserted at the beginning of the history, and on overflow the last one is removed.

Every number x of a new vector is encoded by the integer 2x for x≥0 or −2x−1 for x<0. Groups of seven bits are written from the lowest to the highest. The top bit of every byte shows whether more groups of this number follow. The restriction |x|≤10¹² is checked. The first 12 numbers give the weights of the lines with numbers from 1 to 10 and then 12, 13, numbered from zero. The weight of line 11 is zero. The weight of line 0 is recovered from the condition that the sum of the weights is zero.

The other 36 numbers are nonnegative. Of them, 21 give the weights of the bounds by pairs. The high cells are ordered lexicographically by the original symbols, and the pairs of every high cell lexicographically by their ranks in the current order of the primes. Then come the weights of all applicable comparisons between high cells, enumerated over their ordered pairs. There are at most fifteen such comparisons, since two different cells of degree three cannot be compared in both directions at once. The unused end of the vector is ignored.

For every order, including the cases when a vector is repeated, the program `intcheck.cpp` computes all bounds anew. It subtracts the weighted differences of the left-hand and right-hand sides from the combination of the sums, so the result would be nonpositive if all lines were equal. Substituting Xᵢ=Σ_{j≥i}dⱼ, the program checks that all coefficients of dᵢdⱼ and of R_A are nonnegative and at least one is positive. This gives a contradiction.

## The other certificates

The module `second.cpp` checks the files `.second.xz`. Kind 3 uses eleven sets of 14 weights with the multipliers dᵢ. For every R_A dᵢ the coefficient must be nonnegative. After X is expanded in d, the coefficients of all cubic terms must be nonnegative too. At least one strictly positive coefficient from both groups together is required.

Kinds 1, 2, 4 and 5 use exact expressions for the whole cells through nonnegative variables uⱼ with the shift

    pᵢ = aᵢ + Σ_{i≤j<L} uⱼ.

| Variant | a | L |
| --- | --- | ---: |
| General | 21,19,17,15,13,11,9,7,5,3,2 | 11 |
| p₁₀=2 | 21,19,17,15,13,11,9,7,5,3,2 | 10 |
| p₁₀=3 | 23,21,19,17,15,13,11,9,7,5,3 | 10 |
| p₁₀≥5 | 25,23,21,19,17,15,13,11,9,7,5 | 11 |

Such a representation exists by the same bound for the difference of neighbouring primes. Kinds 1 and 4 use the general variant, and kinds 2 and 5 require all three particular variants. Kinds 1 and 2 contain one set of coefficients per variant. Kinds 4 and 5 contain an index k from 1 to 11 and two sets of weights, the second of which is multiplied by uₖ₋₁. If L=10, one may take u₁₀=0. In every variant nonnegativity of all coefficients and strict positivity of the constant term are checked.

The second module limits the absolute value of the input weights by 10¹⁶. In the primary check all bounds have multipliers of at most 1000, and there are exactly six high cells. In the second check the sum of the coefficients of the product of one cell in the expansion, before multiplication by the weights, does not exceed 36⁴, since aᵢ≤25 and there are at most 11 variables. These coefficients fit into a 32-bit integer. The weighted sums in both modules are less than 10³⁰ in absolute value by a wide margin and are computed in signed 128-bit arithmetic. The indexing in the second module covers all monomials from the constant one up to the fifth degree inclusive.

The files `.fin.xz` are checked with unbounded integer arithmetic in the local `validate.py`. The justification of the kinds 0 and `mixed` is given in `../proofs/README.md`, and of the kinds `shifted` and `min` in `../triples/README.md`. The kinds `shifted` and `min` allow all eleven multipliers uⱼ simultaneously. The kind `more` uses the general substitution and, in addition, sets of weights with the multipliers u₁₀uⱼ for 0≤j≤10. A second series of such products u₉uⱼ is also possible. Every set has zero sum of weights. After the whole cells are expanded, all coefficients of the combination must be nonnegative and the constant term positive. In kind 0 the ordinary comparison R_H≥R_G is used here.

In the check of `mixed`, the weight of a cell is first taken as the sum of the weights of its row, its column and those diagonals to which it belongs. Every pair Xᵢ Xⱼ in it, after multiplication by Xₗ, falls into the position (l,i,j) of a three-dimensional table. The terms from the additional inequalities are taken into account with the same signs as in `../proofs/verify.py`. For the substitution Xᵢ=Σ_{j≥i}dⱼ the partial sums along every axis are computed, and then the values at the positions that pass into one another under permutations of the indices are added. In this way every contribution to the coefficient of the corresponding commutative monomial is counted exactly once. For higher degrees the coefficients in X are stored, as in the original check.

## Search for the weights

The subfolder `search` contains an optional search for the weights in floating point with a subsequent passage to integers. Run `bash search/attempt.sh` after the main check. NumPy, SciPy, and the headers and libraries of GMP with C++ support are needed for this part. The weights found numerically may depend on the implementation of the simplex method and on the platform. The search programs and the numerical libraries are not used to check the attached files.

At the stage `liftfast` the choice of the column of the simplex tableau is normalised by the length of the edge. The lengths are updated every sixteen pivots. For a flexible choice of weights on the remaining orders, `bound.cpp` considers a lower bound for the pair of the first ranks of every high cell. Then `mixplus.cpp` works with the exact monomials of degrees four and five. For every monomial the initial lower bound is the three factors with the smallest ranks multiplied by the product of bᵢ−1 over the other positions. The program introduces the remainders after these bounds are subtracted and adds comparisons between monomials as needed. When rounding is difficult, the exact solution of the linear system of the current basis is checked using GMP. In `repair.py` the sum of the weights of the additional inequalities is minimised under a positive lower bound on the sum of the coefficients. Shifts are used for several special cases. Neither the outcome of the numerical search nor the additional constraints of the numerical optimisation serve as a ground for discarding orders.

## Result

A repeated run of `bash run.sh` confirmed the modular exclusions and all integer certificates in the 24 parts. The log is in `verified.log`. For every scheme of the direct enumeration the numbers of orders after the first 64 comparisons and after the check of all pairs of lines were compared. In total 32 199 137 and 9 333 131 orders respectively remained at these two stages.

Of the 9 333 131 orders the first stage excluded 9 283 761 and the second 43 780 more. At the last stage the remaining 5 590 were checked.

| Kind | Number |
| --- | ---: |
| `0` | 2 633 |
| `mixed` | 2 842 |
| `shifted` | 112 |
| `more` | 3 |

Thus the profile 433333 is excluded. Together with the exclusions from `../proofs`, `../433`, `../two4`, `../one4` and `../one4plus` this means that for a squarefree product of eleven primes every cell contains at most three factors. In view of `../noone`, `../triples` and `../many3`, the number 1 and at least five cells of degree three are necessary. If t is the number of cells of degree three and f is the number of cells with one prime, we have 66 = 2·36 − 2 − f + t, so f=4+t and 5≤t≤7.
