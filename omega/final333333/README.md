# 333333 for Ω(P)=11 and ω(P)=10

The [catalogue of schemes](../unit10/g333333) has 139 125 lines with the number 1, six cells of degree three and no cells of higher degree. The degree is the number of prime factors counted with multiplicity. On each of the 14 lines the product equals P = p₀⋯p₈p₉². If f is the number of cells with separate primes, counting all the factors gives

    66 = f + 2(35−f−H) + 3H,   f = H + 4.

Here H = 6, so there are 10 separate primes. After the preliminary comparison of the lines and the check of combinations with constant weights, [87 311 orders](../unit10/l333333) remained in l333333. The certificates for this list are checked here.

## Contradiction for a fixed order

Denote the ten distinct primes in decreasing order by q₀,…,q₉, keeping the original labels p₀,…,p₉ of the scheme. The substitution

    b = (19,17,15,13,11,9,7,5,3,2),
    qᵢ = bᵢ + uᵢ + … + u₉

is applied. Here uᵢ ≥ 0. The smallest prime is at least two, the last difference is at least one, and in the other differences both sides are odd and different.

Denote by F the vector of the 14 full sums. The six rows are numbered first, then the six columns, then the two diagonals. For every order integer vectors v₀,…,v₁₀ of length 14 with zero sum of coordinates are found. Consider the expression

    G = v₀·F + Σᵢ₌₀⁹ uᵢ (vᵢ₊₁·F).

If all 14 sums are equal, then G = 0. For every set of weights it is checked that in the expansion of G in u all coefficients are nonnegative and the constant term is strictly positive. Hence G > 0 even if some uᵢ are zero. This is a contradiction.

## Splittings

In a splitting by the smallest prime, either equality with the current lower bound or a new lower bound equal to the next prime is checked. For q₉ ≥ p ≥ 3 we take b = (p+18,p+16,…,p). All primes are odd, so the neighbouring differences are at least two. For q₉ = p the variable u₉ is removed from the sums of the substitution, and the number L of free variables decreases from 10 to 9. This also applies to q₉ = 2 with the original b. To fix qₗ₋₁ afterwards we proceed in the same way with the remaining L variables.

If q₉ = 2 has the label 9, the parity of the sum of a line equals the parity of the number of its cells with this letter, since there are six cells. Lines with one and with two such cells cannot have equal sums.

In a splitting into uᵢ ≥ uⱼ and uⱼ ≥ uᵢ the substitution uᵢ ← uᵢ + uⱼ is made in the first region and uⱼ ← uⱼ + uᵢ in the second. The new variable with the same index as on the left denotes a nonnegative difference. Each region has its own certificate, and the boundary is covered by both.

## Quadratic multipliers

For six orders the weights depend on u quadratically. With t₀ = 1 and tⱼ = uⱼ₋₁ for j > 0 the expression

    G = Σₐ,ᵦ tₐ tᵦ (vₐ,ᵦ·F)

is checked. Every vector vₐ,ᵦ has zero sum of coordinates. The criterion is the same: strict positivity of the constant term and nonnegativity of the other coefficients. In these cases the degree of G reaches five; the check expands every factor directly and stores the coefficients by sorted tuples of indices.

## Check and format

It suffices to run in this folder, with standard Python 3 and enabled assert checks,

    python3 check.py

The compressed file proof.gz contains one line for every order. First comes the line number in l333333, counted from one, then a JSON list of the nonzero vectors. Every entry contains the number j and the 12 coefficients of vⱼ on the lines 1,…,10,12,13, numbered from zero. The coefficient on line 11 is zero, and on line 0 it equals minus the sum of the listed coefficients.

In an entry ["quad", …] the 12 coefficients of every row are preceded by the two indices a and b of the multipliers tₐ and tᵦ. Entries with branching are also possible. In ["min", A, B] the first branch fixes the smallest of the primes not yet fixed at the current lower bound. The second raises the lower bound to the next larger prime. In ["cut", i, j, A, B] the first branch makes the substitution for uᵢ ≥ uⱼ, the second for uⱼ ≥ uᵢ. The entry ["parity"] prescribes checking the contradiction by parity.

The check of the linear multipliers expands the products of the 36 cells and all terms of G up to degree four anew. The coefficients are integers of arbitrary length. The exponents of the variables are encoded by digits in base 8. The total degree does not exceed four, so there are no carries between the digits when the monomials used are multiplied. For the monomials a table of 1001 positions is used, the number of combinations with repetition of four elements out of 11, where the zero index stands for the number 1. The check also verifies that the monomials in every scheme are distinct, the identities of all 14 products, the profile, the correctness of the permutations, and that l333333 is covered completely and exactly once.

## Computation of the weights

After the schemes were generated, the program order.cpp left 16 090 566 orders. Then filter.cpp excluded 15 793 448 by direct comparison and 209 807 with a splitting. The next stage, which starts from the file l333333, is checked here.

| Method | Excluded |
|---|---:|
| Full expansion of the 14 sums in C++ | 87 249 |
| Splittings by the smallest prime and by pairs of gaps | 56 |
| Quadratic weights with added constraints | 6 |
| Total | 87 311 |

The first two passes are done by the [program compact.cpp](../final33333/compact.cpp). The degree of the original cells does not exceed three. In the table triple.h the products of all ordered triples of ranks, where one or several factors may be absent, are expanded once. For every order the matrix of the coefficients of G is built from the corresponding tables. Numerical pivoting of the matrix is used to choose the weights, and then integer coefficients are recovered from the active equalities. The check does not depend on the search method. Until the final comparison only completely written input lines were read. The resulting stream coincided byte for byte with the finished file l333333. The size of the list also coincided with the number in f333333.log.

The second pass gave 50 certificates by a splitting by the smallest prime and 6 by a comparison of two gaps. The contradiction is checked for every branch.

For the orders no. 10 184, 12 399, 27 789, 53 468, 67 323 and 69 504 scaled.py is used with 66 possible multipliers of degree up to two and 12 parameters per multiplier. In the dual problem new constraints are added as they are violated. For numerical stability the columns are scaled by 9 to the power 2 minus the degree of the multiplier, and the rows by 9 to the power of the degree of the monomial. The original scale is restored when passing to integer weights. The final proof uses only the finished weights and the exact check.

The search is repeated by bash run.sh. C++20, GMP, NumPy and SciPy are needed. The output file trial.gz is checked separately from the original proof.gz. With another version of the solver or of the compiler the search may give different intermediate results. The logic of the standalone check does not depend on the search.
