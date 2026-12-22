# Comparison of the sums for ten distinct primes with Ω(P)=11

## Lemma on the higher terms

Let P = p₀⋯p₈p₉², where p₀,…,p₉ are distinct primes. For one fixed decreasing order denote them by q₀,…,q₉. Put

    b = (19,17,15,13,11,9,7,5,3,2),
    qᵢ = bᵢ + Yᵢ,   Yᵢ = uᵢ + … + u₉.

Here all uᵢ ≥ 0. Indeed, q₉ ≥ 2, the last difference is at least 1, and all the others are at least 2, since both primes in them are odd.

In a cell with ranks a₁ ≤ … ≤ aₘ expand the product of the brackets bₐ + Yₐ, counting all positions separately even when a letter is repeated. Keep the constant, linear and quadratic terms as a polynomial in u. This gives 66 coefficients. By the remainder R of a cell we mean the sum of all terms of degree three and higher. In the schemes considered only cells of degree three and four can give a nonzero remainder. Such cells are called high.

Suppose a high cell H has at least as many letters as a high cell K, and at every position up to the length of K the rank in H does not exceed the rank in K. Then H dominates K and R(H) ≥ R(K). Indeed, to every term of R(K) with factors Y on some set of positions assign the term of R(H) with factors Y on exactly the same positions. Both b and Y are nonincreasing in the ranks, and the additional factors b are at least one. The assignment is injective.

Consider all nonempty upper sets of high cells. Together with each of its cells such a set contains all cells that dominate it. For every such set add to the vector of the 66 coefficients of the sum of a line one coordinate equal to the number of cells of this line in the given set. There are at most six high cells, since the sum of the degrees of all 36 cells is 66, the number 1 occurs once, and there are at most ten single primes. Hence at most 63 coordinates are added.

**Exclusion criterion.** Suppose there are integer weights of the 14 lines with zero sum for which the weighted vector has a strictly positive constant term and nonnegative values of all other coordinates. Then equality of the sums of all lines is impossible.

Indeed, denote by c(H) the weight of a cell H, equal to the sum of the weights of the lines through it. Let 0 < t₁ < … < tₖ be the distinct positive values of R(H), and t₀ = 0. Then

    Σ c(H) R(H) = Σⱼ (tⱼ−tⱼ₋₁) Σ_{H: R(H) ≥ tⱼ} c(H) ≥ 0.

Every inner sum corresponds to an upper set by the lemma. If all remainders are zero, the left-hand side is zero too. The terms of degree up to two give a strictly positive value in total, since uᵢ ≥ 0 and the constant term is strictly positive. This contradicts the required zero of the weighted sum. It is the strictness of the constant term that allows the cases uᵢ = 0.

If a single certificate is not found, the criterion can be applied separately to the two half-spaces uᵢ ≥ uⱼ and uⱼ ≥ uᵢ. In the first we substitute uᵢ ← uᵢ + uⱼ with a new nonnegative variable uᵢ, in the second we swap i and j. All previous comparisons of the remainders remain valid in both branches. This step may be repeated. An order can be excluded only when proofs for both branches are available.

## Files and the check

Running `bash run.sh /path/to/ten` from this folder creates the sample and all logs anew. Python 3.10+ without the flag -O is needed. The preliminary selection program ten/order.cpp needs C++20 and AVX-512BW. The filter filter.cpp itself does not depend on SIMD.

The input consists of two files. The first contains the schemes in the format of ten/grids. Every line starts with 10, followed by 36 words by the rows of the square; the digits denote pᵢ and an underscore denotes 1. The second file is supplied through stdin and contains the orders in the format of ten/order.cpp. Every line has the number of the scheme, counted from one, the number 10, and then ten digits separated by spaces in decreasing order of the prime. The numbers of the schemes do not decrease. Only schemes with at most six high cells, each of degree ≤ 4, are assumed.

    g++ -std=c++20 -O3 -march=native filter.cpp -o filter
    ./filter sample proof2 2 300 <old >left2 2>log2
    python3 checkfilter.py sample old proof2 left2

After the name of the file of schemes, the arguments of filter give the name of the file of proofs ("-" to skip writing), the depth of the splittings from 0 to 3 and the budget of pairs tried per order. The output contains the remaining orders. For every line of the input orders the file of proofs contains one line of JSON.

* null means that the order is left in the output.
* Twelve integers in a list give the weights of the differences of the lines with numbers 1,…,10,12,13 relative to line 0. The numbering starts from zero: first the six rows, then the six columns, then the two diagonals. The difference for line 11 is redundant because the sum of all rows equals the sum of all columns.
* A list [i,j,A,B] gives the splitting described above and the subproofs A and B in the same format.

The weights are found by the first phase of the simplex method with rounding of the candidate. All signs in every certificate found are checked in C++ in integers with 128-bit accumulation. If the search fails or the budget is exhausted, the order is left in the output. The program checkfilter.py independently builds the upper sets as unions of principal upper sets, reconstructs all certificates with integers of arbitrary length and checks that the list of the remaining orders is exact. It checks the transition from old to left, starting from the given schemes and orders. The justification of the preliminary stage order.cpp is in ten/README.md. For six high cells double.hpp uses 55+6 ≤ 64 coordinates.

## Trial computation

The file sample.py selects only 256 schemes with the number 1 and at least four high cells of degree three or four. The initial offsets in ten/grids are obtained through Random(433) with a move to the beginning of the next line. They are written to sample.ids. The sample contains 90 schemes with six cells of degree three, 90 with five, 33 with four, 29 with a cell of degree four and four of degree three, and 14 with a cell of degree four and three of degree three.

| Stage | Orders remaining | Schemes with a remainder |
|---|---:|---:|
| Preliminary selection order.cpp | 17 126 | 161 |
| Criterion without splitting | 619 | 28 |
| Depth 1 | 225 | 16 |
| Depth 2, budget 300 | 181 | 14 |

Both files proof1 and proof2 passed the independent check. Depth 2 removed 16 945 of the 17 126 input orders. This computation concerns the sample only. A remaining order does not guarantee that suitable primes exist.
