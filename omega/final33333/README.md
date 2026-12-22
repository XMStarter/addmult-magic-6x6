# 33333 for Ω(P)=11 and ω(P)=10

The [catalogue of schemes](../unit10/g33333) has 155 047 lines with the number 1, five cells of degree three and no cells of higher degree. The degree is the number of prime factors counted with multiplicity. On each of the 14 lines the product equals P = p₀⋯p₈p₉². If f is the number of cells with separate primes, counting all the factors gives

    66 = f + 2(35−f−H) + 3H,   f = H + 4.

Here H = 5, so there are 9 separate primes. After the preliminary comparison of the lines and the check of combinations with constant weights, [67 030 orders](../unit10/l33333) remained in l33333. The certificates for this list are checked here.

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

For five separate orders the weights depend on u quadratically. With t₀ = 1 and tⱼ = uⱼ₋₁ for j > 0 the expression

    G = Σₐ,ᵦ tₐ tᵦ (vₐ,ᵦ·F)

is checked. Every vector vₐ,ᵦ has zero sum of coordinates. The criterion is the same: strict positivity of the constant term and nonnegativity of the other coefficients. In these cases the degree of G reaches five; the check expands every factor directly and stores the coefficients by sorted tuples of indices.

## Check and format

It suffices to run in this folder, with standard Python 3 and enabled assert checks,

    python3 check.py

The compressed file proof.gz contains one line for every order. First comes the line number in l33333, counted from one, then a JSON list of the nonzero vectors. Every entry contains the number j and the 12 coefficients of vⱼ on the lines 1,…,10,12,13, numbered from zero. The coefficient on line 11 is zero, and on line 0 it equals minus the sum of the listed coefficients.

In an entry ["quad", …] the 12 coefficients of every row are preceded by the two indices a and b of the multipliers tₐ and tᵦ. Entries with branching are also possible. In ["min", A, B] the first branch fixes the smallest of the primes not yet fixed at the current lower bound. The second raises the lower bound to the next larger prime. In ["cut", i, j, A, B] the first branch makes the substitution for uᵢ ≥ uⱼ, the second for uⱼ ≥ uᵢ. The entry ["parity"] prescribes checking the contradiction by parity.

The check of the linear multipliers expands the products of the 36 cells and all terms of G up to degree four anew. The coefficients are integers of arbitrary length. The exponents of the variables are encoded by digits in base 8. The total degree does not exceed four, so there are no carries between the digits when the monomials used are multiplied. For the monomials a table of 1001 positions is used, the number of combinations with repetition of four elements out of 11, where the zero index stands for the number 1. The check also verifies that the monomials in every scheme are distinct, the identities of all 14 products, the profile, the correctness of the permutations, and that l33333 is covered completely and exactly once.

## Computation of the weights

After the schemes were generated, the program order.cpp left 9 185 678 orders. Then filter.cpp excluded 8 892 970 by direct comparison and 225 678 with a splitting. The next stage, which starts from the file l33333, is checked here.

| Method | Excluded |
|---|---:|
| Full expansion of the 14 sums in C++ | 66 982 |
| Repeated search for linear weights in SciPy | 7 |
| Splitting by the smallest prime | 25 |
| Comparison of two gaps | 7 |
| Quadratic weights with a common u₉ in the terms of second degree | 2 |
| Additional splittings in C++ | 4 |
| Quadratic weights with added constraints | 3 |
| Total | 67 030 |

The first pass is done by the [program from the profile 4333](../final4333/README.md) in the mode of full expansion, for which an additional argument with an empty file is passed. The solver uses numerical pivoting of the matrix to find the multipliers and then recovers integer coefficients from the active equalities. Until the final comparison only completely written input lines were read. The resulting stream coincided byte for byte with the finished file l33333. The size of the list also coincided with the number in f33333.log.

The program finish.py applies linear weights and splittings. For the orders 48 966 and 55 148 an additional set of multipliers of the form u₉ uᵢ in extra.py was used. The program compact.cpp with the tables from triple.h obtained additional certificates for 30 403, 32 465, 54 641 and 56 213 by combining comparisons of pairs of gaps with each other or with splittings by the smallest prime.

For 48 989, 48 990 and 54 674 scaled.py was used with 66 possible multipliers of degree up to two and 12 parameters per multiplier. In the dual problem new constraints are added as they are violated. For numerical stability the columns are scaled by 9 to the power 2 minus the degree of the multiplier, and the rows by 9 to the power of the degree of the monomial. The original scale is restored when passing to integer weights. The final proof uses only the finished weights and the exact check.

The search is repeated by bash run.sh. C++20, GMP, NumPy and SciPy are needed. The output file trial.gz is checked separately from the original proof.gz. With another version of the solver or of the compiler the search may give different intermediate results. The logic of the standalone check does not depend on the search.
