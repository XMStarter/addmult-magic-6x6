# The last orders for the profile 43333

Of the [46 689 schemes](../unit10/g43333) with the number 1, one cell of degree four and four cells of degree three, the preliminary selection with both diagonals taken into account left [18 655 orders](../unit10/l43333). This folder checks the final stage for these orders.

For a fixed decreasing order of the ten distinct primes q₀,…,q₉ put

    b = (19,17,15,13,11,9,7,5,3,2),
    qᵢ = bᵢ + uᵢ + … + u₉.

Here all uᵢ ≥ 0. Indeed, the smallest prime is at least two, the last difference is at least one, and in the other differences both sides are odd and different.

Denote by F the vector of the sums of the 14 lines. The six rows are numbered first, then the six columns, then the two diagonals. For every order integer vectors v₀,…,v₁₀ of length 14 with zero sum of coordinates are found. Consider the expression

    G = v₀·F + Σᵢ₌₀⁹ uᵢ (vᵢ₊₁·F).

If all 14 sums are equal, then G = 0. For every certificate all coefficients of G as a polynomial in u are nonnegative and the constant term is strictly positive. Hence G > 0 even if some uᵢ are zero. This is a contradiction.

## Two splittings for scheme no. 3822

In the order no. 1296 two regions are checked. For q₉ = 2 the prime with the label 9 equals two. The first row of the scheme has two even cells, 9 and 89, and the second has only one, 99. Hence the sums have different parity. For q₉ ≥ 3 all primes are odd and the neighbouring differences are at least two. It suffices to replace b by (21,19,17,15,13,11,9,7,5,3) and to use the same positivity criterion.

For the order no. 1298 the region is divided into u₅ ≥ u₈ and u₈ ≥ u₅. In the first case the substitution u₅ ← u₅ + u₈ is made, in the second u₈ ← u₈ + u₅. On the right-hand side the new variable with the same index as on the left denotes a nonnegative difference. Each region has its own certificate. Strict positivity of the constant term keeps the conclusion valid on the boundary.

## Check and format

It suffices to run in this folder, with standard Python 3 and enabled assert checks,

    python3 check.py

The compressed file proof.gz contains one line for every order. First comes the line number in l43333, counted from one, then a JSON list of the nonzero vectors. Every entry contains the number j and the 12 coefficients of vⱼ on the lines 1,…,10,12,13, numbered from zero. The coefficient on line 11 is zero, and on line 0 it equals minus the sum of the listed coefficients.

Instead of a list of weights there may be entries with branching. In ["min", A, B] the first branch fixes the smallest of the primes not yet fixed at the current lower bound. The second raises the lower bound to the next larger prime. In ["cut", i, j, A, B] the first branch makes the substitution for uᵢ ≥ uⱼ, the second for uⱼ ≥ uᵢ. The entry ["parity"] prescribes checking the contradiction by parity.

The check expands the products of the 36 cells and all terms of G up to degree five anew. The coefficients are integers of arbitrary length. To encode the monomials, the exponents of the separate variables serve as digits in base 8. The total degree does not exceed five, so there are no carries between the digits when the monomials used are multiplied. The check also verifies that the monomials in every scheme are distinct, the identities of all 14 products, the profile, the correctness of the permutations, and that l43333 is covered completely and exactly once.

## Finding the integer weights

The weights are found by the [solver from the profile 4333](../final4333/README.md). At the first stage the higher terms of every line are taken into account through the [upper sets of remainders](../compare10/README.md). In the second call all monomials are expanded completely. For every set of active equalities found, exact integer weights are computed, after which they are checked. The first stage accounts for 17 147 certificates, the second for 1504. The program tail.py gave two direct certificates, for no. 10 666 and no. 16 894, and the splitting for no. 1296. The splitting for no. 1298 was found by pair.py.

The search is repeated by bash run.sh. C++20, GMP, NumPy and SciPy are needed. The output file trial.gz is checked separately from the original proof.gz. With another version of the solver or of the compiler the search may give different intermediate results. The logic of the standalone check does not depend on the search.
