# The last orders for the profile 3333

Of the [49 457 schemes](../unit10/g3333) with the number 1 and four cells of degree three, the preliminary selection with both diagonals taken into account left [12 427 orders](../unit10/l3333). This folder checks the final stage for these orders.

For a fixed decreasing order of the ten distinct primes q₀,…,q₉ put

    b = (19,17,15,13,11,9,7,5,3,2),
    qᵢ = bᵢ + uᵢ + … + u₉.

Here all uᵢ ≥ 0. Indeed, the smallest prime is at least two, the last difference is at least one, and in the other differences both sides are odd and different.

Denote by F the vector of the sums of the 14 lines. The six rows are numbered first, then the six columns, then the two diagonals. For every order integer vectors v₀,…,v₁₀ of length 14 with zero sum of coordinates are found. Consider the expression

    G = v₀·F + Σᵢ₌₀⁹ uᵢ (vᵢ₊₁·F).

If all 14 sums are equal, then G = 0. For every certificate all coefficients of G as a polynomial in u are nonnegative and the constant term is strictly positive. Hence G > 0 even if some uᵢ are zero. This is a contradiction.

## Eight separate cases

For the orders with numbers 3382, 3517, 9613, 9703, 9704, 12 264 and 12 278 in the file l3333 a splitting by the smallest prime q₉ is applied. In four cases it suffices to separate q₉ = 2 from q₉ ≥ 3 and to exclude the first branch by parity. For no. 3382 two direct certificates are given for the same regions. For no. 9613 the regions are q₉ = 2, q₉ = 3, q₉ ≥ 5, and for no. 3517 q₉ = 5 and q₉ ≥ 7 are separated in addition.

With a lower bound q₉ ≥ p ≥ 3 the vector b is replaced by (p+18,p+16,…,p). The difference between any neighbouring primes is now at least two. In a branch with fixed q₉ = p the variable u₉ is removed from the sums of the substitution, that is, the number L of free variables decreases from 10 to 9. This also applies to q₉ = 2 with the original b.

Parity excludes q₉ = 2 if the smallest prime has the label 9 and among the 14 lines there are lines with one and with two cells containing 9. Then the first line has five odd cells and the second has four. This is checked on the scheme itself.

For no. 904 in scheme 5604 the two regions u₂ ≥ u₄ and u₄ ≥ u₂ are taken. In the first we put u₂ ← u₂ + u₄, in the second u₄ ← u₄ + u₂. The new variable on the left denotes a nonnegative difference. Each region has its own certificate. Strict positivity of the constant term keeps the conclusion valid on the boundary.

## Check and format

It suffices to run in this folder, with standard Python 3 and enabled assert checks,

    python3 check.py

The compressed file proof.gz contains one line for every order. First comes the line number in l3333, counted from one, then a JSON list of the nonzero vectors. Every entry contains the number j and the 12 coefficients of vⱼ on the lines 1,…,10,12,13, numbered from zero. The coefficient on line 11 is zero, and on line 0 it equals minus the sum of the listed coefficients.

Instead of a list of weights there may be entries with branching. In ["min", A, B] the first branch fixes the smallest of the primes not yet fixed at the current lower bound. The second raises the lower bound to the next larger prime. In ["cut", i, j, A, B] the first branch makes the substitution for uᵢ ≥ uⱼ, the second for uⱼ ≥ uᵢ. The entry ["parity"] prescribes checking the contradiction by parity.

The check expands the products of the 36 cells and all terms of G up to degree four anew. The coefficients are integers of arbitrary length. To encode the monomials, the exponents of the separate variables serve as digits in base 8. The total degree does not exceed four, so there are no carries between the digits when the monomials used are multiplied. The check also verifies that the monomials in every scheme are distinct, the identities of all 14 products, the profile, the correctness of the permutations, and that l3333 is covered completely and exactly once.

## Finding the integer weights

The weights are found by the [solver from the profile 4333](../final4333/README.md). At the first stage the higher terms of every line are taken into account through the [upper sets of remainders](../compare10/README.md). In the second call all monomials are expanded completely. For every set of active equalities found, exact integer weights are computed, after which they are checked. The first stage accounts for 12 032 certificates, the second for 387. The remaining 8 are given by tail.py and pair.py.

The search is repeated by bash run.sh. C++20, GMP, NumPy and SciPy are needed. The output file trial.gz is checked separately from the original proof.gz. With another version of the solver or of the compiler the search may give different intermediate results. The logic of the standalone check does not depend on the search.
