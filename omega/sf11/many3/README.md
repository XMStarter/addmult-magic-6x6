# Four and five triples with the number 1, 11 distinct primes

The schemes of the [common catalogue](../catalog) are considered in which P is a product of 11 distinct primes, one cell equals 1, exactly H cells have three factors each (they are called triples) and the others have at most two. Both cases H = 4 and H = 5 are checked completely. The number of cells with one factor equals H + 4, since the total number of factors with repetitions over the six rows is exactly 66. There is no upper bound on the primes, on the sum or on the product.

## Reproduction

Run `bash run.sh` in this folder; for one part add the argument `3333` or `33333`. Bash, GCC with C++20 support, GMP with the C++ headers, Python 3 with enabled assert checks and gzip are required. The source data and the first program are taken from the neighbouring paths `../catalog` and `../one4/order.cpp`. The check does not need a linear programming solver.

For four triples the program `extract.py` takes all schemes of the profile with the number 1 in succession. For five triples `pre.py` takes the schemes with the number 1 that passed the preliminary ternary check. The number of a scheme in such a list is counted from one. In every scheme the letters 0,…,9,A correspond to the 11 primes and the sign `_` denotes the number 1. All 14 lines are included from the beginning of the check. On every line all 11 letters must be present exactly once, and all 36 cells of the scheme must be different as monomials.

For five triples `../../square11/left3` and `../seven/deep.cpp` are used in addition. The list of the ternary check is obtained [by the algorithm described here](../../square11/README.md). To obtain it again, `../catalog` can be used instead of `../../square11/catalog`; the files coincide byte for byte. `pre.py` fixes the SHA256 checksums of the common catalogue and of the list `left3`. The latter contains the numbers of 46 851 of the 61 931 schemes, starting from 1. Of the 14 330 schemes with five triples and the number 1, 11 144 remain in this list.

## First comparison of the lines

The program `order.cpp` is unchanged from the [variant for 4333](../one4/README.md). When the next prime is chosen, a label not yet used is taken. Every completed order is written in decreasing order of the primes by the numbers 0,…,10, preceded by the number of the scheme. The list `orders` is created once.

Let q₀ > … > q₁₀ denote the primes in the chosen order. Introduce Xᵢ = qᵢ − 1. When the sums of the lines are expanded, the parts 6 + ΣXᵢ coincide. There remain the terms XᵢXⱼ over all pairs of letters that fall into one cell, and for every triple also the product of its three Xᵢ. Denote by H(U) the number of pairs of the given line that are contained entirely in U. For two nested initial segments U ⊆ V the expression

    H(U) + H(V) − H(V ∖ U)

is the coefficient of the corresponding two gaps Xᵢ − Xᵢ₊₁ (the last gap is X₁₀). For equal segments it is twice the coefficient of the square. All gaps are strictly positive. To compare two lines, a common triple is cancelled if there is one. If after that both sides have triples and at least one side has more than one, the comparison is skipped. Otherwise W(U), the number of letters of the triples of the line in every initial segment, is compared too. If each side has exactly one triple left, domination of all W means a coordinatewise comparison of the sorted letters of the two triples. If all remaining triples are on one side, the sign of their difference is known from W on the full segment. Thus the quantities compared must give differences of both signs for every pair of lines checked. The differences cannot all be zero, since the nonempty groups of letters of a line and its single letters are uniquely recovered from the pairs inside the cells, and all 36 monomials are distinct. The correctness of pruning incomplete orders through masks of admissible future signs is described [in the general proof](../proofs/README.md).

## Additional check for five triples

To save time, the [binary method](../seven/THEORY.md) is applied to every scheme with five triples in which at least 3 500 orders remain. Its proof requires one occurrence of every label on every line and at most one even prime. The number of cells with one factor may be nine, as in this case. Beyond the constant and linear parts, only pairs and triples take part in the expansion. The valuation of every monomial of degree three is strictly higher than the smallest valuation of the pairs, since a label with positive valuation can be removed from a triple.

The original list `orders` remains a single file. The program `pick.py` takes the schemes in the original order by the number of orders passed in `order.log`. The program `deep.cpp` is run with the parameters 11144 1300 12. Only the code −1 in the second column, that is, exhaustion of all variants for the scheme, allows all its orders to be removed at once. For the other codes and for schemes with fewer orders all records are kept. The program `reduce.cpp` checks the numbers of the schemes and the number of lines of each against the original log `order.log` in succession and writes the remaining lines with the original numbers of the schemes to `residual`. The file `v2count` gives the expected result.

## Shift of the gaps

For all remaining orders

    b = (21,19,17,15,13,11,9,7,5,3,2),
    qᵢ = bᵢ + uᵢ + … + u₁₀,    uᵢ ≥ 0

apply. Indeed, q₁₀ ≥ 2, the last difference is at least one, and the other differences are at least two, since both quantities compared are odd.

Denote the full sums of the lines by F₀,…,F₁₃ in the order "rows, columns, the two diagonals". From a set of 12 numbers we form the weights v on the lines 1,…,10,12,13, put v₁₁ = 0 and take v₀ equal to minus the sum of the numbers. For equal sums v·F = 0. It suffices to prove v·F > 0 using the nonnegativity of all u and a strictly positive constant term. This admits the cases of zero gaps after the shift.

The first file `proof2.gz` has one line per order. In the simplest case this is 12 integer weights. The constant, linear and quadratic parts are checked directly. The remainders of the triples are

    Rᵢⱼₖ = (qᵢ − bᵢ)(qⱼ − bⱼ)(qₖ − bₖ) ≥ 0.

If the sorted indices of a triple A are coordinatewise not larger than those of B, then R_A ≥ R_B. For any positive threshold t the set of the triples with R ≥ t is closed upwards under this domination. It is checked that the sum of the weights of the cells over every upward closed set is nonnegative. The weight of a cell equals the sum of the weights of the lines through it. Integrating over t from zero to the maximum of R, we get a nonnegative weighted sum of all remainders.

In a record `[i,j,A,B]` the two regions uᵢ ≥ uⱼ and uⱼ ≥ uᵢ are checked. In the first the substitution uᵢ ← uᵢ + uⱼ is made, where the new uᵢ is a nonnegative difference. In the second the symmetric substitution is made. The domination of the remainders is preserved, since the substitution guarantees nonnegativity for the original variables. A record `null` means that the order is passed on. The program `cert.cpp` checks all proofs and, at the same time, the exact agreement of the orders passed on with the list `left.gz`. For small weights signed 64-bit integers are used, with the bounds written out in the code. GMP is used in the other cases.

## Full expansion

In `proof.gz` every order of `left.gz` gets a separate record with its number, counted from one. The main type of proof is a choice of weights that depend linearly on u. For t₀ = 1 and tⱼ = uⱼ₋₁ with j > 0 the expression

    G = Σⱼ tⱼ (vⱼ·F)

is computed. The number of the order is followed by a list of the nonzero vectors vⱼ, in which every row starts with the index j and contains 12 more integer weights. For the type `quad` the expression Σₐ,ᵦ tₐ tᵦ (vₐ,ᵦ·F) is computed, where the weights are preceded by the indices a and b. The program `check.py` expands the sums and products directly and checks the positivity of the constant term and the nonnegativity of all other coefficients over integers of arbitrary length. For linear weights the degree is at most four, so the exponents of the variables can be encoded by separate digits in base eight. For quadratic weights sorted lists of indices are used. It is checked that all orders are covered completely and without repetitions.

In the variant `fall` the weights are quadratic and positivity is checked on the coefficients in the basis of falling factorials. For a variable tⱼ = uⱼ₋₁ the step is h = 2 for 1 ≤ j ≤ 9 and h = 1 for j = 10,11. Indeed, the first nine differences of neighbouring primes are always even and remain even after two is subtracted. This also holds under branching on the lower bound of a prime, which does not change these minimal differences. The variable tⱼ is a nonnegative integer multiple of h. The polynomial

    Dₙ(t) = t(t−h)⋯(t−(n−1)h),     D₀(t) = 1

is nonnegative on all such t. For t < nh the product has a zero factor. In the expansion the checking program applies the identity tDₙ(t) = Dₙ₊₁(t) + nhDₙ(t) separately for every variable. A strictly positive constant and nonnegative coefficients of the products of the Dₙ again give G > 0. For `fall` a subsequent division of the region by gaps is not needed and is not allowed by the checking program.

Besides the splitting `["cut",i,j,A,B]` by two gaps, a splitting `["min",A,B]` by the smallest of the primes not yet fixed is possible. If L free values q₀,…,qₗ₋₁ remain, the branch A fixes qₗ₋₁ = bₗ₋₁ and removes uₗ₋₁. The branch B raises bₗ₋₁ to the nearest prime above the current lower bound and uses the differences 2 for the other free values.

For five triples a fast check of ordinary affine weights in `affinecheck.cpp` is used. It also checks that the numbers coincide with the ordinal numbers of the lines and that both files are exhausted completely. For 30-digit weights the absolute value of one cell weight is less than 14·10³⁰. The total contribution to any coefficient is less than 36·12·9261·14·10³⁰ < 2¹²⁷ in absolute value. The computation uses signed 128-bit integers, and the bound 9261 for every coefficient of a separate monomial is additionally checked when the table is built. Splittings, quadratic vectors and longer numbers are passed in full to `extra` and checked by `extra.py`, which calls `verify` from `check.py`. Alternatively, all records can be checked through `python3 -B ../check.py` in the subfolder of the profile if `grids` and `left` are present.

## Search for the weights

The auxiliary script `bash search.sh 3333` or `bash search.sh 33333` looks for the proofs anew in a separate subfolder. It also requires NumPy and SciPy. For the first stage `filter.cpp` with one splitting is used. For five triples `accelerate.cpp` adds an accelerated test of whether the previous weights fit the next order. Then `compact.cpp` builds the table of coefficients up to degree four, chooses the active system of constraints approximately and recovers the vector of weights exactly over the integers. In addition, `scaled.py` finds quadratic weights, including new conditions in the dual problem as needed, and `finish.py` tries other splittings. For five triples the same principle is accelerated by `warm3.py` and `adapt.py`, which keep the HiGHS basis between steps. The accelerated version requires a build of SciPy with `scipy.optimize._highspy._core`. The programs `dixon.py` and `inverse.cpp` look for integer vectors for the basis found by Dixon's method. The speed and the choice of the weights may depend on the hardware and on the numerical libraries. All conclusions are based only on the independent integer check.

## Results for four triples

| Stage | Number |
|---|---:|
| Schemes with the number 1 | 4 573 |
| Orders after the comparison of the lines | 7 191 674 |
| Constant weights without splitting | 7 096 864 |
| Constant weights with splitting | 67 051 |
| Remaining before the full expansion | 27 759 |
| Affine weights at once | 27 695 |
| Splitting by the smallest prime | 50 |
| Comparison of two gaps | 11 |
| Quadratic weights | 3 |
| Remaining after the check | 0 |

Quadratic weights were needed for the orders 23 416, 25 633 and 25 939 of the list `3333/left.gz`. All coefficients for four triples are checked in integers by the programs `cert.cpp` and `check.py`.

## Results for five triples

| Stage | Number |
|---|---:|
| Schemes with the number 1 | 14 330 |
| Schemes after the ternary test | 11 144 |
| Orders after the comparison of the lines | 35 573 614 |
| Schemes with at least 3 500 orders | 3 574 |
| Of these, excluded by the binary check | 1 818 |
| Orders of the schemes excluded by the binary method | 12 674 921 |
| Remaining after the binary test | 22 898 693 |
| Constant weights without splitting | 22 692 649 |
| Constant weights with splitting | 134 867 |
| Remaining before the full expansion | 71 177 |
| Affine weights at once | 71 024 |
| Splitting by the smallest prime | 109 |
| Comparison of two gaps | 27 |
| Quadratic weights, standard basis | 12 |
| Quadratic weights, falling factorials | 4 |
| Elimination of two primes | 1 |
| Remaining after the check | 0 |

## Elimination of two primes

For the order 32 260 of `33333/left.gz`, scheme 4 611 in the filtered list of 11 144 schemes, a separate device is applied. The primes in decreasing order have the labels 7,1,4,3,8,5,2,9,0,A,6. Call them a,b,c,d,e,f,g,h,i,j,k in this order.

The equality of the second row with the secondary diagonal and of the third column with the first row gives respectively

    (a−e)(k−1) = (c−1)(d−e) − (j−1)(f−g),
    (b−c)(i−j) = (c−d)(j−1) + (d−e)(j−k) − (e−f)(h−j).

Thus a and b can be expressed through the other nine variables. The denominators k−1 and i−j are positive. Substitute the expressions found and multiply all 14 sums by (k−1)(i−j). Every new sum is a polynomial of degree at most five, since a and b occur at most once each in every cell. The new sums must be equal too.

The remaining nine primes c,…,k are given through b₂,…,b₁₀ and u₂,…,u₁₀ by the general formula of the shift of the gaps. The symbol b without an index denotes the second prime here. Affine weights are now sufficient. In a record `["elim",v]` the vector v consists of ten consecutive blocks of 12 numbers, the first for the constant weights and the others in turn for the multipliers u₂,…,u₁₀. The resulting polynomial has **1 196 strictly positive coefficients, including the constant term 51 805 713 496, and no negative ones**.

The search in `eliminate.py` uses the formulas above. The independent check `elimcheck.py` assembles every sum anew from the scheme in the form U + aV + bW and checks that a and b do not occur together in any cell. Then the numerators and denominators are extracted directly from the differences of the sums, and it is checked that the second eliminated variable is absent from each of the two equalities, that the constant terms of the denominators are positive, that the denominators are linear and that their other coefficients are nonnegative. After the weights are expanded the degree does not exceed six, and base eight is still sufficient to encode the exponents.
