# Certificates for two subfamilies

From `../catalog` all 38 schemes of the profiles 43 and 44 are taken, and also all 40 schemes with a cell of length 5. For the second family the ternary check from `../../square11/chart.cpp` is applied first. The mathematical justification is given in `../../e22/three/README.md`. Here the number of variables is 11, and every variable occurs exactly once on every line. There are no branches with a repetition of the same prime in a cell. The list `left40` numbers the remaining schemes from one in the order of their appearance among these 40.

## Comparison of two lines

Denote the primes in decreasing order by p₀,...,p₁₀. Put Xᵢ=pᵢ−1 and dᵢ=Xᵢ−Xᵢ₊₁ for i<10, d₁₀=X₁₀. Then all dᵢ are positive. After all products (1+Xᵢ) are expanded, the sum of the values of one line has the constant and linear parts 6+Σ Xᵢ, common to the 14 lines. Denote the rest by F. For every cell with the set of indices A it contains the quadratic terms Xᵢ Xⱼ over the unordered pairs of A and the remainder

    R_A = Σ_{T⊆A, |T|≥3} ∏_{i∈T} Xᵢ.

A cell with |A|≥3 is called high. For it R_A is positive. If A has at least as many elements as B, and in the lists of indices sorted in increasing order the i-th number of A does not exceed the i-th number of B for every i≤|B|, then R_A≥R_B. Indeed, there is an injection of all subsets of B into subsets of A with products that are not smaller. For A≠B and |B|≥3 the comparison is strict. An equivalent condition on the indices is that every initial segment of the order contains at least as many symbols of A as of B.

For a fixed line, the value H[U] in `order.cpp` counts the pairs inside cells with both indices in the set U. After the substitution Xᵢ=Σ_{j≥i}dⱼ, for initial segments U⊆V the quantity

    H[U]+H[V]−H[V\U]

equals the coefficient of d_{|U|−1} d_{|V|−1} if |U|<|V|. For U=V it is twice the coefficient of the square. This follows by counting the pairs from U and the pairs between U and V\U.

To compare lines, the common high cells are cancelled mentally. In `skip` the comparison is skipped if both sides have remaining high cells and at least one of them has several. Otherwise W[U], the total number of symbols of the high cells in the initial segment U, is sufficient for applying the preceding comparison of the remainders. If only one side has high cells left, the sign of W on the full segment forces it to be regarded as the larger one. With one high cell on each side the comparison by injection applies.

Thus two lines must give differences of both signs in the totality of all W and of the coefficients of the quadratic part. Indeed, if the high cells differ and the differences have one nonstrict sign, a strict inequality arises from the remainders. If the high cells are the same, not all quadratic coefficients can coincide, since otherwise two polynomials of the sums would coincide. The substitutions through X and d are invertible. In the original variables the monomials of the 36 cells are distinct, and different lines have at most one common cell.

The recursive enumeration fixes the order one symbol at a time. For 64 of the 91 comparisons, `val` stores bit masks of the signs already found for two nested segments. The key in ternary notation encodes the membership in each of the two segments. The mask `fut` additionally includes all signs from an extension of the larger segment and, for equal segments, from a joint extension of both. At every step all smaller segments ending in the prefix already chosen have been checked. For the current equal segment all future pairs in which the smaller segment is not yet determined are covered too. Hence the union of the masks overestimates the possible signs and cannot remove an admissible order. The last 27 comparisons are checked directly on complete orders.

## Two kinds of certificates

The program `verify.py` computes all coefficients anew over integers of arbitrary length. Every order gets a separate certificate. The positivity claim is checked only on the signs of integer coefficients.

1. In a certificate with the first field 0, one or eleven equalities Σ cₗ Fₗ=0 are multiplied by 1 or by d₀,...,d₁₀ respectively and added. For every row Σ cₗ=0 is checked. Before the multiplication one may subtract, with nonnegative multipliers, the differences R_A−R_B justified above and the expressions

       R_A − Xᵢ Xⱼ (∏_{k∈A−{i,j}} bₖ − 1),

   where bₖ is the (11−k)-th prime in the increasing list. These expressions are nonnegative, since pₖ≥bₖ and the terms of R_A that contain Xᵢ Xⱼ already give Xᵢ Xⱼ (∏_{k∈A−{i,j}}pₖ−1). The result must be a polynomial that is nonpositive at the values sought. Only the quadratic terms in it are expanded in d. The remainders R_A are treated as separate positive quantities.
2. In a certificate `mixed`, 11 equalities Σ cₗ Fₗ=0 are added after multiplication by X₀,...,X₁₀. The remainders are expanded completely. From the result one may subtract any nonnegative multiple, written in the certificate, of an expression X^a−c X^b. Here X^a is the product of the Xᵢ over the list a with repetitions. An injection of the list b into a is checked under which the rank of the image does not exceed the rank of the original. The coefficient c does not exceed the product of bₖ−1 over the unused ranks k in a, so the expression is nonnegative. The cubic terms are expanded in d, and the degrees from the fourth on remain in X.

In each case the result is nonpositive if all 14 sums are equal. The check establishes that all coefficients are nonnegative and at least one is positive. Since d, X and the remainders of the high cells are positive, this is a contradiction.

## Reproduction

Run `bash run.sh` from this folder. A C++20 compiler and Python 3 with the standard library, without the flag `-O`, are needed. First the schemes are selected, then all orders are reproduced and checked anew. The files `two.gz` and `five.gz` contain one JSON certificate per order. If the number of certificates differs from the number of orders, the check is aborted.

The folder `search` also gives a way of looking for such certificates by linear programming. It additionally requires NumPy and SciPy. After the orders are reproduced one can run `OPENBLAS_NUM_THREADS=1 OMP_NUM_THREADS=1 python3 -B search/generate.py five`, or similarly with `two`. Separate files ending in `.new.gz` are created. The search depends on numerical solutions and their rounding, so it does not guarantee that a certificate is found with every version of the libraries. The proof uses only the supplied exact certificates and their independent check.

## Result

* For the 38 schemes of the profiles 43 and 44, 12 367 orders remained after the comparison of the lines. 11 607 certificates with constant multipliers and 760 with linear ones are used.
* Among the 40 schemes of length 5 the ternary check excluded 15. For the other 25, 25 442 orders remained after the comparison of the lines. They were excluded by 25 186 certificates with constant multipliers, 45 with linear ones and 211 with a full expansion of the higher monomials.

Hence for a squarefree P with 11 primes the length of every cell is at most four. Taking into account the exclusion of the profiles without high cells, 3 and 33 in the neighbouring sections, there must be at least three such high cells. For the other profiles this conclusion leaves a solution possible.

## The profiles 444, 4443 and 443

The command `bash extend.sh` reproduces exactly the same order of checking for two additional groups. `runner.py` and the files `three.left`, `three.gz`, `plus.left`, `plus.gz` are used.

| Profiles | Schemes | Remaining after F₃ | Orders | Constant | Linear | Full expansion |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| 444 and 4443 | 25 | 17 | 13 266 | 12 822 | 363 | 81 |
| 443 | 43 | 30 | 20 273 | 19 865 | 401 | 7 |

All orders are excluded. Thus for the P considered at most two cells of length 4 are possible. If there are two such cells, at least two more must have length 3.
