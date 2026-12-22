# The last 527 orders for the profile 4433

The source files are the [schemes](../unit10/g4433) and the [remaining orders](../unit10/l4433). The 2504 schemes contain the number 1, two cells with four prime factors and two with three. The factors are counted with multiplicity everywhere. Only the final stage for the 527 orders of l4433 is checked here. The preliminary selections are checked separately.

For every order denote the primes in decreasing order by q₀,…,q₉ and put

    b = (19,17,15,13,11,9,7,5,3,2),
    qᵢ = bᵢ + uᵢ + … + u₉.

All uᵢ ≥ 0. The smallest prime is at least two, the last difference is at least one, and the other differences are at least two because both sides are odd.

After the substitution the sums of the 14 lines F₀,…,F₁₃ become polynomials of degree at most four. The six rows are numbered first, then the six columns, then the two diagonals. For every order proof.gz gives integer vectors v₀,…,v₁₀ of length 14 with zero sum of coordinates. Consider

    G = v₀·F + Σᵢ₌₀⁹ uᵢ (vᵢ₊₁·F).

If all 14 sums are equal, then G = 0. For each of the 527 orders the check gives a strictly positive constant term and nonnegative coefficients of all other monomials. Hence G > 0 even when any number of the uᵢ vanish. This is a contradiction.

In the search for the weights by linear programming the [upper sets of remainders](../compare10/README.md) were used. For 526 orders it was enough to expand only the terms of degree up to two; for the order no. 378 in scheme 2308 the third degree had to be taken into account as well. The check directly expands the products in the 36 cells and all terms of G up to degree five. It needs only the finished integer weights, and the method of finding them does not affect the result.

In every line of the compressed file the line number in l4433, counted from one, comes first, followed by a JSON list of the nonzero vectors. Every such vector is written as a list of the number j and the 12 coefficients of vⱼ on the lines 1,…,10,12,13. The coefficient on line 11 is zero, and on line 0 it equals minus the sum of the listed coefficients. Missing vectors are zero.

Reproduction from this folder in standard Python 3 with enabled assert:

    python3 check.py

The check also verifies that the monomials in every scheme are distinct, the identities of all 14 products, the profile, the correctness of the permutations, and that l4433 is covered completely and exactly once. The coefficients are integers of arbitrary length. To encode the monomials, every exponent of a variable is written as a digit in base 8. The total degree does not exceed five, so there are no carries between the digits when the monomials used are multiplied.

To repeat the **search** in the same folder with NumPy and SciPy, a new file name trial can be used. The second run reads the results of the first and processes the remaining indices.

    python3 seek.py 2 trial 120
    python3 seek.py 3 trial 120
    sort -n trial | gzip -n -9 >trial.gz

If the variant of the simplex method and the result of the rounding differ, the certificates may change. To check trial.gz without changing the original proofs, run

    sed 's/proof\.gz/trial.gz/' check.py | python3
