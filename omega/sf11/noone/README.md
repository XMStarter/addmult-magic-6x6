# Squarefree P with 11 prime factors, without the number 1

All representatives of the profiles 4333, 3333, 33333 without a cell equal to 1 from `../catalog` are checked. The digits of the profile give the sizes of the high cells, that is, the number of prime factors in every cell with three or more factors. This check does not cover squares with the number 1. There are no limits on the sum or on the product.

To reproduce, run `bash run.sh` in this folder. Bash, GCC with support for C++20 and `__int128`, Python 3, awk, gzip and the neighbouring folders of the repository are needed. The `assert` checks must be enabled. The construction of `../catalog` can be reproduced separately by the command `(cd .. && bash run.sh)`.

For each of the three groups `extract.py` extracts from the catalogue all lines of the required profile with zero in the third column. Then `../proofs/order.cpp` enumerates the orders of the variables in decreasing order of the primes with the check of a one-sided comparison of any two lines, justified in `../proofs/README.md`.

| Profile | Schemes without 1 | Orders after the comparison of the lines | After intcheck | After second |
| --- | ---: | ---: | ---: | ---: |
| 4333 | 19 | 68 976 | 654 | 81 |
| 3333 | 372 | 1 602 039 | 26 403 | 3 415 |
| 33333 | 259 | 1 778 351 | 16 774 | 3 265 |
| Total | 650 | 3 449 366 | 43 831 | 6 761 |

Every certificate contains integer weights for the six rows, the six columns, the main and the secondary diagonal. The sum of the weights in every set is zero, so the weighted sum of the values of the lines must be zero. Every checking module reads exactly one record per input order. The first two modules pass the records `null` to the next stage, keeping the order.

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

Consider also two different high cells H and G with |H|≥|G|. In these profiles there is at most one cell of length 4, so |G|=3. Let a₀,a₁,a₂ be the first three indices of H in increasing order and v₀,v₁,v₂ the indices of G in increasing order. For aᵢ≤vᵢ for all i introduce

    D = Σ_{i=0}² (g_{aᵢ}−g_{vᵢ}) (∏_{j<i} X_{vⱼ}) (∏_{j>i} X_{aⱼ}).

Replacing the factors of the product one after another in the order 0,1,2, we get R_a−R_G≥D, where a={a₀,a₁,a₂}. If H has a fourth index k, then R_H=pₖ R_a+Xₖ Q_a. Hence in both cases

    R_H ≥ c(R_G+D)+(c−1)Q_a,

where c=1 for a cell of degree three and c=bₖ for a cell of degree four.

In the files `.proof.gz` the 14 weights are followed by the nonnegative weights of the two types of bounds. First come the pairs of every high cell in the lexicographic order of their ranks, then all ordered comparable pairs of high cells. The high cells themselves are ordered lexicographically by the original symbols. The program `intcheck.cpp` subtracts the weighted differences of the left-hand and right-hand sides from the combination of the sums, so the result would be nonpositive if all lines were equal. Substituting Xᵢ=Σ_{j≥i}dⱼ, it checks that all coefficients of dᵢdⱼ and of R_A are nonnegative and at least one is positive. This gives a contradiction.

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

Both checking modules limit the absolute value of the input weights by 10¹⁶. In the primary check all bounds have multipliers of at most 1000, and there are at most five high cells. In the second check the sum of the coefficients of the product of one cell in the expansion, before multiplication by the weights, does not exceed 36⁴, since aᵢ≤25 and there are at most 11 variables. These coefficients fit into a 32-bit integer. The weighted sums in both modules are less than 10³⁰ in absolute value by a wide margin and are computed in signed 128-bit arithmetic. The indexing in the second module covers all monomials from the constant one up to the fifth degree inclusive.

The files `.fin.gz` are checked with unbounded integer arithmetic in the local `validate.py`. The justification of the kinds 0 and `mixed` is given in `../proofs/README.md`, and of the kinds `shifted` and `min` in `../triples/README.md`. The last two allow all eleven multipliers uⱼ simultaneously. In kind 0 the ordinary comparison R_H≥R_G is used here.

For five orders of the profile 3333 the kind `more` is applied. It uses the general variant with the shift and the twelve ordinary multipliers 1,u₀,…,u₁₀. In addition, for every index k of the given list the eleven products uₖ₋₁uⱼ with j from 0 to 10 are taken. Four records have the list [11] and one has [11,10]. As before, the sum of the weights of the 14 lines must be zero for every multiplier. A strictly positive constant term and nonnegativity of the other coefficients after the full expansion are checked.

## Search for the weights

The subfolder `search` contains an optional search for the weights in floating point with a subsequent passage to integers. Run `bash search/attempt.sh` after the main check. NumPy and SciPy are needed for this part. The weights found numerically may depend on the implementation of the simplex method and on the platform. The search programs and the numerical libraries are not used to check the attached files.

## Result

A repeated run accepted all 3 449 366 certificates needed for the 650 schemes. After the two stages in C++ 6 761 orders remained. The Python check accepted 3 450 certificates of kind 0, 3 238 of kind `mixed`, 65 of kind `shifted`, three of kind `min` and five of kind `more`. In each of the three profiles equality of the sums of all 14 lines is impossible when the number 1 is absent. The comparisons by the orders of the primes given above and computations over the integers are sufficient for this result.
