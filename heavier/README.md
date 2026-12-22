# Lower bounds by the number of prime factors

Let Ω(n) be the number of prime factors counted with multiplicity, ω(n) the number of distinct prime divisors, and Ω(1)=0. For any solution of 6a with values x and common product P two necessary conditions are obtained.

* **Ω(P) ≥ 11.**
* **At least two different cells x satisfy Ω(x) ≥ 3.**

Both statements also apply after the original numbers are divided by their common GCD. This folder alone does not establish Ω(P) ≥ 12: the case Ω(P)=11 with two or more cells with Ω(x) ≥ 3 is outside this check and is treated in [omega](../omega/README.md).

## The first condition

Let k=ω(P). All entries divide P. The number 1 occurs at most once, and there are at most k primes among the entries. Summing over the 36 cells we get

    6 Ω(P) = Σ Ω(x) ≥ 70 − k ≥ 70 − Ω(P).

Hence Ω(P) ≥ 10. For Ω(P)=10 all bounds are sharp and every cell contains at most two prime factors. Pad the factorisation of every cell with ones up to a pair. All 14 lines contain the same multiset of 12 factors, since their products are equal and the same number of ones is needed for the padding. This contradicts the [theorem on pairwise products](../howell/README.md). The same theorem excludes, for any P, the absence of cells with Ω(x) ≥ 3.

## If there is only one such cell

Let T be the only cell with m=Ω(T) ≥ 3. A line that does not contain T gives Ω(P) ≤ 12. For Ω(P)=12 all six numbers on any such line contain exactly two factors. Through every cell other than T there passes such a row or column. Then the row through T would have at least 13 factors. Consequently Ω(P)=11. Every line outside T consists of five pairs and one prime, and the square does not contain the number 1.

The row through T contains m−1 primes and 6−m pairs. The same holds for the column through T. All 2(m−1) primes are distinct and divide P/T, hence 2(m−1) ≤ 11−m and m ≤ 4. For m=4 the cell T does not lie on the diagonals, since a third line through it would require as many as 9 prime divisors of P/T. On the whole board the number of prime cells is m+4.

Every prime p with exponent a in P has 6a occurrences in the square. Outside T there are at most k+2 of them. Indeed, the possibilities are p itself, up to k−1 pairs with another prime, and p², which gives two occurrences. Therefore a ≥ 3 is impossible, since 6a ≥ 18 while k+2+m ≤ 17. If k ≤ 8, at least three primes have exponent two, and each needs at least 12−(k+2) ≥ 2 occurrences in T. This is impossible too. So k = 9, 10, 11 remain. For k=9 both primes with exponent two must occur in T at least once each.

## Enumeration of the arrangements of the factors

A symbol denotes a prime divisor of P. A symbol with exponent one has exactly one cell in every row, in every column and on each of the diagonals. Its position mask is given by a permutation with exactly one hit on each diagonal. There are 96 such masks. On the cells outside T any two masks meet at most once, otherwise a pair would be repeated. Triple intersections are forbidden outside T.

`setup.py` builds the 192 symmetries: the simultaneous permutations of rows and columns that commute with the reversal of the order, the transposition and the mirror reflection of the columns. The two orbits of cells consist of the 12 diagonal cells and of the other 24. We take the positions number 0 and 1 for T, numbering the cells by rows from zero, and only number 1 for m=4.

### All exponents equal to one

The program `cover.cpp` chooses 11 masks. First m masks through T are required. After that, for every symbol already chosen, all but at most one of its cells that so far carry a single symbol outside T must be covered by an additional mask. If there are j such cells, a future mask can cover only one of them, so at least j−1 further masks are needed. If exactly j−1 free masks remain by the number of places left, each of them must cover one of these cells. If more than one cell is accessible to no mask, the branch is impossible too.

For the next step a set of admissible masks is chosen from which a solution is obliged to take at least one. When no requirement is active any more, one may branch over all admissible masks. When a variant is chosen, the previous ones of the set under consideration are removed. Therefore the branch that chooses the first of the masks of the continuation sought is preserved.

The code allows one cell outside T to remain empty, that is, to be the number 1, although it is proved above that this is not possible. Even in this weakened check the number of prime cells is at least 4+(m−2). Hence the number of already chosen symbols without a place for a prime cell is bounded above by 11−(4+m−2). None of the schemes obtained had an empty cell.

For m=3 there are 112 schemes with a fixed off-diagonal T and none with a diagonal one. Of all 2688 images the program `fill.py` keeps 14 representatives. For m=4 there are no schemes with 11 distinct primes.

### One or two exponents equal to two

Let s=11−k be the number of primes with exponent two. For them it is not assumed that their occurrences can be split into two separate permutations. `setup.py` first enumerates the set L of the m+4 prime cells. On the row and on the column of T one has to choose m−1 such positions each, and the remaining ones are placed one in each of the unoccupied rows and columns. Then both diagonals are checked. Up to the stabiliser of T this gives 3 and 13 schemes for the two positions of T when m=3, and a further 5 when m=4.

`repeat.cpp` chooses 11−2s masks of single symbols in increasing order. Each is allowed at most one position in L. On L they cannot meet. Outside L and T only cells for pairs are considered. The following restrictions are used for pruning.

1. T must contain at least m−2 single symbols for s=1 and at most m−2 for s=2.
2. If U cells of L are still unfilled, at least max(0,U−s) of them must be taken by future masks of single symbols.
3. For a mask already chosen, at most s of its j positions in pairs without a second symbol will receive a partner with exponent two. Hence at least max(0,j−s) different future masks are needed. The sum of these lower bounds over the chosen masks bounds from below the number of future occurrences in pair positions that are already occupied.
4. Completely empty pair positions need at least one future occurrence of a single symbol each, except for at most s(s+1)/2 positions for pairs consisting only of symbols with exponent two. For these occurrences there remain six places per future mask minus the occurrences already required by items 2 and 3.

The rest is filled in by `fill.py`. For s=1 all missing symbols are uniquely determined. For s=2 the numbers of copies of the first repeated symbol in every cell are enumerated, taking into account the capacity and the number of copies of the second symbol. For cells with the same set already chosen and the same number of missing symbols these numbers must be different. For every line it is checked that two occurrences of the first repeated symbol can be reached. The number of copies of the second one then automatically equals two because of the capacity of the line. Of the two variants obtained by swapping the repeated symbols, the lexicographically smaller one is kept. The variants cannot coincide, otherwise these symbols would occur outside T only together, forming the same pair in at least ten cells. No further removal of symmetries is needed in this part.

The file `grids` contains k and 36 words with the labels of the primes from 0 to 9 and A for the label 10. All 14 multisets of symbols in every scheme are checked by `check.py`.

## Check of the orders of the primes

Put yᵢ=pᵢ−1>0. In the sum of a line expand every product as a product of brackets (1+yᵢ). The terms of degree zero and one are the same on all lines. What remains is the sum of yᵢyⱼ over all pairs of factor positions in every cell. If the line passes through T, one more common positive number Z² is added: the sum of all terms of degree three and higher in the expansion of T. We regard Z as a free positive variable, which only weakens the requirements.

Fix a decreasing order of the distinct y and let d denote the positive differences of neighbours, including the difference between the last value and zero. Every y is the sum of its own and all subsequent d. For a line and a set of labels U let H(U) be the number of pairs of factor positions of one cell of this line with both labels in U. Repeated labels are counted as separate positions. For nested initial segments A ⊆ B of the order the coefficient at the corresponding two differences, if the segments are different, equals

    H(A) + H(B) − H(B ∖ A).

For A=B this is twice the coefficient, which is immaterial for the comparison of signs. If all coefficients of the difference of two lines, including the coefficient of Z², have one weak sign, equality of the sums is impossible. The difference is never the zero polynomial. If Z² cancelled, either both lines do not contain T, or the coinciding contribution of T cancelled completely. At least two ordinary pairs remain in each, and different lines have at most one common cell. The sets of pairs are different and give different polynomials in the independent y. The passage to d is invertible.

The program `order.cpp` compares all 91 pairs of lines. For the first 64 comparisons the signs are packed one bit per comparison. For a pair of nested segments A ⊆ B its index is given in base three by the sum of the indicator vectors of A and B. The table `val` contains the signs for this pair, and `fut` also contains the signs possible when B is continued. For A=B continuing both segments is allowed in addition. The table is built in decreasing order of the bit mask of B, uniting the results for all ways of adding one label. In the recursion `rec` the signs already obtained are united with the possible signs of continuation for all initial segments of the current order. If at least one of the two signs is absent in any comparison, the branch is excluded. For the remaining 27 comparisons complete orders are used.

|m|k|Schemes|Orders that need a certificate|
|---|---:|---:|---:|
|3|11|14|6 450|
|3|10|44|1 170|
|3|9|14|37|
|4|10|1|6|
|Total||73|7 663|

## Integer certificates

To every line of `perms`, with the number of a scheme and an order of its labels, there corresponds a JSON line in `proof.txt`. To have the same number of variables everywhere, for k<11 the smallest y is replaced by a sum of 12−k strictly positive variables, which brings the number of d up to 11. This does not restrict the original values.

A certificate gives combinations of the 14 line sums. The rows come first, then the columns, then the two diagonals. The sum of the 14 coefficients of every combination is zero, so the combination must vanish if all sums are equal. The following formats are used.

* One vector of 14 coefficients gives a quadratic combination.
* Eleven vectors give the sum of the combinations multiplied by d₀,…,d₁₀ respectively.
* 67 vectors give the sum of the combinations multiplied by the 66 products dᵢdⱼ for i ≤ j in lexicographic order and then by Z².
* A quadruple [i,j,A,B] uses two certificates. For dᵢ ≥ dⱼ the substitution dᵢ = eᵢ+dⱼ is applied in the original sums, and A is used after it. In the second branch the roles of i and j are swapped and B is applied. The new variable e may be zero.

After the brackets are expanded, in every case all coefficients are nonnegative and there is a positive coefficient at a product of strictly positive variables, not involving the possibly zero variable. The check `check.py` performs these operations again in integers. There are 6442 direct quadratic certificates, 1210 cubic ones, 2 of degree four and 9 splittings into two cases. 7663 are checked in total. Linear programming was used to find the coefficients; for the proof the integer certificates themselves are sufficient.

## Reproduction

For a full recomputation of this folder under Linux with g++, Python ≥ 3.10 and cmp run `sh run.sh`. The schemes and the pruning by orders are recomputed and all certificates are checked. The separate command `python3 check.py` uses the existing `grids` and `perms`. Do not disable `assert` in Python. The theorem on pairwise products applied at the beginning has a separate check in the neighbouring folder howell.
