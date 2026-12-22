# Two cells of degree four for a squarefree product of 11 primes

The full catalogue `../catalog`, which takes both diagonals into account, is considered. Cells of degree three or more are called high, and the digits of a profile give these degrees. The file `extract.py` extracts all schemes of the profiles 4433 and 44333. Each of them contains the number 1. No limits on the sum or on the product are imposed.

To reproduce, run `bash run.sh` in this folder. Bash, GCC with support for C++20 and `__int128`, Python 3, gzip and the neighbouring folders of the repository are needed. The `assert` checks must be enabled. The construction of `../catalog` can be reproduced separately by the command `(cd .. && bash run.sh)`. The orders of the variables in decreasing order of the primes are enumerated by `../proofs/order.cpp` with the comparison of the lines justified in `../proofs/README.md`.

| Profile | Schemes | Orders after the comparison of the lines | After intcheck | After second |
| --- | ---: | ---: | ---: | ---: |
| 4433 | 444 | 519 976 | 8 570 | 648 |
| 44333 | 760 | 1 866 803 | 12 789 | 2 045 |
| Total | 1 204 | 2 386 779 | 21 359 | 2 693 |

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

For A={i,j,k,l} a stronger bound is applied. The decomposition into two complementary pairs gives the exact identity

    R_A = (pₖpₗ−1) Xᵢ Xⱼ + (Xᵢ+Xⱼ) Xₖ Xₗ.

Hence for every chosen pair i,j we take

    R_A ≥ (bₖbₗ−1) Xᵢ Xⱼ + (bᵢ+bⱼ−2) Xₖ Xₗ.

Consider also two different high cells H and G with |H|≥|G|. First suppose that |G|=3. Let a₀,a₁,a₂ be the first three indices of H in increasing order and v₀,v₁,v₂ the indices of G in increasing order. For aᵢ≤vᵢ for all i introduce

    D = Σ_{i=0}² (g_{aᵢ}−g_{vᵢ}) (∏_{j<i} X_{vⱼ}) (∏_{j>i} X_{aⱼ}).

Replacing the factors of the product one after another in the order 0,1,2, we get R_a−R_G≥D, where a={a₀,a₁,a₂}. If H has a fourth index k, then R_H=pₖ R_a+Xₖ Q_a. Hence in both cases

    R_H ≥ c(R_G+D)+(c−1)Q_a,

where c=1 for a cell of degree three and c=bₖ for a cell of degree four.

If both cells have degree 4, write their ranks in increasing order as x₀,…,x₃ and y₀,…,y₃. Let xᵢ≤yᵢ for all i. We replace the arguments in R_H one at a time, from the first to the last. At step i the triple of ranks of the other arguments (r,s,t) is obtained from y₀,…,yᵢ₋₁,xᵢ₊₁,…,x₃ in this order. The triple may contain equal indices. The decrease of the value at this step equals

    (X_{xᵢ}−X_{yᵢ})(Xᵣ Xₛ + Xᵣ Xₜ + Xₛ Xₜ + Xᵣ Xₛ Xₜ).

Since 1+Xₜ≥bₜ, a lower bound for this decrease is

    (g_{xᵢ}−g_{yᵢ})(bₜ Xᵣ Xₛ + Xᵣ Xₜ + Xₛ Xₜ).

Summing over the four steps, we get a lower bound for R_H−R_G. In this way the remainders of two cells of degree four can be compared with their differences in ranks taken into account.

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

## Search for the weights

The subfolder `search` contains an optional search for the weights in floating point with a subsequent passage to integers. Run `bash search/attempt.sh` after the main check. NumPy and SciPy are needed for this part. The weights found numerically may depend on the implementation of the simplex method and on the platform. The search programs and the numerical libraries are not used to check the attached files.

In the initial search for the weights for 4433 the second term in the bound through the complementary pair was omitted. The final algorithm uses both terms for the two profiles. The certificates already found remain valid, because adding this term increases the quadratic part being checked by a combination of monomials with nonnegative coefficients. The exact check of the attached files takes both terms into account.

## Result

A repeated run of `bash run.sh` reproduced both enumerations and accepted all exact certificates. The log is written to `verified.log`. Of the 2 386 779 orders the first stage excluded 2 365 420 and the second 18 666 more. At the last stage 2 504 certificates of kind 0, 186 of kind `mixed` and three of kind `shifted` were checked. In each of the 1 204 classes of the profiles 4433 and 44333 simultaneous equality of the sums of the 14 lines is impossible.

Together with the profiles 44, 443, 444, 4443 and all profiles with a cell of degree five, excluded earlier in `../proofs`, this gives at most one cell with four prime factors for a squarefree P of 11 primes.
