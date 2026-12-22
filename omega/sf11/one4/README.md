# The profile 4333 with the number 1

The product P is squarefree and contains exactly 11 prime factors. One cell contains four factors, three more cells contain three each, and the others at most two. The number 1 is on the board. All 14 lines are used, including both diagonals. No limits on the sum or on the product are imposed.

To reproduce, run `bash run.sh` in this folder. Bash, GCC with support for C++20 and `__int128`, Python 3, gzip and the neighbouring folders of the repository are needed. The `assert` checks must be enabled. The construction of `../catalog` can be reproduced separately by the command `(cd .. && bash run.sh)`.

## Partition and comparison of the lines

The program `extract.py` extracts all records of `../catalog` with the profile 4333 and the flag of the presence of the number 1 (the value 1 in the third field of the record). It checks every scheme for the presence of the empty product `_`. The list in the order of the catalogue is divided into 24 parts b00,…,b23 by the remainder of the number of the scheme modulo 24, starting from zero. For every part the file `counts` contains the number of schemes, the number of orders of the primes after the comparison of the lines, the number of orders after `intcheck` and then after `second`. During the check the working files with the full list of orders and the unpacked certificates are reused for every next part.

The enumeration of the orders in decreasing order of the primes in `order.cpp` follows the proof in `../proofs/README.md`. The original implementation is given there too. Here the computation of the signs of the differences is accelerated. For every pair of lines and every subset U the differences ΔH(U) of the number of pairs in the cells and ΔW(U) of the number of factors of the high cells contained in U are stored in advance. For every inclusion U⊆V the quantity

    ΔH(U) + ΔH(V) − ΔH(V∖U)

is checked for both signs. For U=V the signs of ΔW(U) are taken into account in addition. On one line the sum of the degrees of all cells is 11 and the degree of each is at most 5, so the number of pairs does not exceed 22 by the inequality r(r−1)/2≤2r. Hence |ΔH|≤22, |ΔW|≤11, and all intermediate differences are at most 66 in absolute value. The use of signed bytes is exact. The first block covers 64 comparisons during the construction of the prefixes, the second covers the remaining 27 comparisons on complete orders. The unused bits of the second block are marked as passed. Grouping the bytes through AVX2 or AVX-512 gives the same sign masks. A scalar computation is provided for the case when they are absent.

## Totals of the stages

| Schemes | Orders after the comparison of the lines | After intcheck | After second |
| ---: | ---: | ---: | ---: |
| 2 739 | 3 852 866 | 42 208 | 4 171 |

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

After unpacking, one initial byte in `.proof.gz` corresponds to every order. The history contains up to 12 vectors; it is empty at the start and is cleared when passing to the next part.

* A zero byte passes the order to the next stage without changing the history.
* A byte from 1 to 12 selects the corresponding vector of the history, numbered from one. The vector is swapped with the first.
* The byte 13 introduces a new vector of 33 integers. The vector is inserted at the beginning of the history, and on overflow the last one is removed.

Every number x of a new vector is encoded by the integer 2x for x≥0 or −2x−1 for x<0. Groups of seven bits are written from the lowest to the highest. The top bit of every byte shows whether more groups of this number follow. The restriction |x|≤10¹² is checked. The first 12 numbers give the weights of the lines with numbers from 1 to 10 and then 12, 13, numbered from zero. The weight of line 11 is zero. The weight of line 0 is recovered from the condition that the sum of the weights is zero.

The other 21 numbers are nonnegative. Of them, 15 give the weights of the bounds by pairs. The high cells are ordered lexicographically by the original symbols, and the pairs of every high cell lexicographically by their ranks in the current order of the primes. Then come the weights of all applicable comparisons between high cells, enumerated over their ordered pairs. There are at most six such comparisons, since two different cells of degree three cannot be compared in both directions at once. The unused end of the vector is ignored.

For every order, including the cases when a vector is repeated, the program `intcheck.cpp` computes all bounds anew. It subtracts the weighted differences of the left-hand and right-hand sides from the combination of the sums, so the result would be nonpositive if all lines were equal. Substituting Xᵢ=Σ_{j≥i}dⱼ, the program checks that all coefficients of dᵢdⱼ and of R_A are nonnegative and at least one is positive. This gives a contradiction.

## The other certificates

The module `second.cpp` checks the files `.second.gz`. Kind 3 uses eleven sets of 14 weights with the multipliers dᵢ. For every R_A dᵢ the coefficient must be nonnegative. After X is expanded in d, the coefficients of all cubic terms must be nonnegative too. At least one strictly positive coefficient from both groups together is required.

Kinds 1, 2, 4 and 5 use exact expressions for the whole cells through nonnegative variables uⱼ with the shift

    pᵢ = aᵢ + Σ_{i≤j<L} uⱼ.

| Variant | a | L |
| --- | --- | ---: |
| General | 21,19,17,15,13,11,9,7,5,3,2 | 11 |
| p₁₀=2 | 21,19,17,15,13,11,9,7,5,3,2 | 10 |
| p₁₀=3 | 23,21,19,17,15,13,11,9,7,5,3 | 10 |
| p₁₀≥5 | 25,23,21,19,17,15,13,11,9,7,5 | 11 |

Such a representation exists by the same bound for the difference of neighbouring primes. Kinds 1 and 4 use the general variant, and kinds 2 and 5 require all three particular variants. Kinds 1 and 2 contain one set of coefficients per variant. Kinds 4 and 5 contain an index k from 1 to 11 and two sets of weights, the second of which is multiplied by uₖ₋₁. If L=10, one may take u₁₀=0. In every variant nonnegativity of all coefficients and strict positivity of the constant term are checked.

The second module limits the absolute value of the input weights by 10¹⁶. In the primary check all bounds have multipliers of at most 1000, and there are at most five high cells. In the second check the sum of the coefficients of the product of one cell in the expansion, before multiplication by the weights, does not exceed 36⁴, since aᵢ≤25 and there are at most 11 variables. These coefficients fit into a 32-bit integer. The weighted sums in both modules are less than 10³⁰ in absolute value by a wide margin and are computed in signed 128-bit arithmetic. The indexing in the second module covers all monomials from the constant one up to the fifth degree inclusive.

The files `.fin.gz` are checked with unbounded integer arithmetic in the local `validate.py`. The justification of the kinds 0 and `mixed` is given in `../proofs/README.md`, and of the kinds `shifted` and `min` in `../triples/README.md`. The last two allow all eleven multipliers uⱼ simultaneously. In kind 0 the ordinary comparison R_H≥R_G is used here.

## Search for the weights

The subfolder `search` contains an optional search for the weights in floating point with a subsequent passage to integers. Run `bash search/attempt.sh` after the main check. NumPy and SciPy are needed for this part. The weights found numerically may depend on the implementation of the simplex method and on the platform. The search programs and the numerical libraries are not used to check the attached files.

## Result

A repeated run of `bash run.sh` on all 24 parts accepted every certificate. The results are written to `verified.log`. As an additional control, on each of the 2 739 schemes the numbers of orders after the first 64 comparisons and after all 91 comparisons were compared with the corresponding results of the original scalar enumeration. All numbers coincided. In total 9 629 647 and 3 852 866 orders respectively remained at these two stages. The enumeration itself took 69.85 CPU seconds in the scalar version and 13.12 in the vectorised one on the machine used.

Of the 3 852 866 orders the first stage excluded 3 810 658 and the second 38 037 more. At the last stage 4 019 certificates of kind 0, 134 of kind `mixed` and 18 of kind `shifted` were checked.

Thus the profile 4333 with the number 1 is excluded. Together with the case without the number 1 from `../noone` this covers the whole profile 4333. By the table `../profile` and together with the exclusions from `../proofs`, `../433` and `../two4`, only the profiles 43333 and 433333 remain when there is a cell with four primes. Then the number 1 is present, and there are at least four cells with three primes and at least ten cells with one prime. Indeed, with t cells of degree three and one of degree four the number f of single primes is determined by the equality 66 = 2·36 − 2 − f + t + 2, whence f=6+t.
