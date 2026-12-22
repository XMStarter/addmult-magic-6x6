# The last 5090 orders for the profile 4333

The [27 351 schemes](../unit10/g4333) and the [5090 orders](../unit10/l4333) that remained after the preliminary selection are used. All schemes contain the number 1, three cells with three prime factors and one with four. The degree is counted with multiplicity. The final stage for l4333 is checked here.

## Contradiction for a fixed order

Denote the ten distinct primes in decreasing order by q₀,…,q₉. Their original labels p₀,…,p₉ are listed at the end of every line of l4333 in decreasing order of size. The label p₉ enters the common product twice. For every order we use the substitution

    b = (19,17,15,13,11,9,7,5,3,2),
    qᵢ = bᵢ + uᵢ + … + u₉.

All uᵢ are nonnegative. The smallest prime is at least two, the last difference is at least one, and the other differences are at least two, since both sides are odd.

Denote by F the vector of the polynomials of the sums of the 14 lines. The six rows come first, then the six columns, then the two diagonals. proof.gz gives integer vectors v₀,…,v₁₀ of length 14 with zero sum of coordinates. We consider the polynomial

    G = v₀·F + Σᵢ₌₀⁹ uᵢ (vᵢ₊₁·F).

If all 14 sums are equal, then G = 0. For every order checked all coefficients of G are nonnegative and the constant term is strictly positive. Hence G > 0 even when any number of the uᵢ vanish. This is a contradiction.

### The special order no. 1999 for scheme no. 12 480

Here q₉ = p₉. For p₉ = 2 exactly two cells of the first row are even, 019 and 49. In the last row only the cell 99 is even. Hence the sums of these rows have different parity. Two cases remain.

* For q₉ = 3 we take b = (21,19,…,5,3), L = 9.
* For q₉ ≥ 5 we take b = (23,21,…,7,5), L = 10.

In each case qᵢ = bᵢ + Σᵢ≤ⱼ<L uⱼ with uⱼ ≥ 0, since all primes are odd. For L = 9 the sum in the last expression, for q₉, is empty. The polynomial G is built as before with the restriction i < L. Each branch has its own set of integer vectors.

## Check and format

It suffices to run in this folder, with standard Python 3 and enabled assert checks,

    python3 check.py

The compressed file proof.gz contains one line for every order. First comes the line number in l4333, counted from one, then a JSON list of the nonzero vectors. Every vector is given by its number j and the 12 coefficients of vⱼ on the lines 1,…,10,12,13, numbered from zero. The coefficient on line 11 is zero, and on line 0 it equals minus the sum of the listed coefficients. For the special order the list ["odd", A, B] is used, where A and B are the certificates of the two cases considered.

The check computes all products of the 36 cells and the coefficients of G up to degree five inclusive anew. The coefficients are integers of arbitrary length. To encode the monomials, the exponents of the separate variables serve as digits in base 8. The total degree does not exceed five, so there are no carries between the digits when the monomials used are multiplied. The check also verifies that the monomials in every scheme are distinct, the identities of all 14 products, the profile, the correctness of the permutations, and that l4333 is covered completely and exactly once.

## Search for the certificates

To repeat the search for the weights, run bash run.sh. C++20, GMP, NumPy and SciPy are needed. The output file trial.gz is checked separately from the original proof.gz. With another version of the solver or of the compiler the search may give different intermediate results. The logic of the standalone check does not depend on the search.

First speed.cpp takes into account only the terms of F up to degree two and applies the [upper sets of remainders](../compare10/README.md) to the higher ones, separately for each multiplier 1, u₀,…,u₉. There are at most 132 nonzero free parameters. The constant term is fixed by pivoting of the matrix, and then the weights are changed so as to remove the negative coefficients. To choose a violated condition, its value is divided by an estimate of the norm of the corresponding row. The resulting set of active equalities is solved again in integers of arbitrary precision. When passing between the orders of one scheme, an attempt is made to carry the linear multipliers over through the original variables pᵢ.

The first run gave 4989 certificates. Another 23 were found through seek.py for degree two. The second mode of speed.cpp, with an additional argument naming the file of known certificates, expands the degrees completely by means of full.h and gave 77 more. For the single remaining order the parity argument and the two substitutions from odd.py are applied.
