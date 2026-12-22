# Eight primes, one exponent equal to three or four

**Theorem.** Suppose the common product P has exactly eight distinct prime divisors and Ω(P) = 11 counted with multiplicity. If at least one exponent in P is three or more, a square of 36 distinct positive integers is impossible. There are no restrictions on the sizes of the primes or on the sums.

## From general multiplicities to 16 cell sets

The degree of a cell is the number of its prime factors counted with multiplicity. The sum of the degrees of all cells is 66. Let n₀ and n₁ be the numbers of cells of degrees zero and one, and H the set of the cells of degree at least three. Then the excess

    E = Σ_{x∈H} (Ω(x)−2) = 2n₀+n₁−6 ≤ 4.

The sum of the degrees of the cells of H is at most 3E ≤ 12. For one prime p the cells of degrees 1 and 2 offer only p, p² and seven different products with other primes, at most ten occurrences of p in total. With exponent 4 one needs 24 occurrences, more than 10+12. This case is impossible.

With exponent 3 write

    P = p³q²abcdef,

where all eight letters denote distinct primes. H must contain at least eight occurrences of p and two occurrences of q. Their sum requires E = 4, hence the board contains 1 and all eight primes separately. The size of H is three or four.

With three cells the degrees are 3, 3, 4. All ten positions are taken by p and q. The only admissible different triples of these primes with the required number of p are p³ and p²q, and the cell of degree four equals p³q.

With four cells all degrees equal three. The cell p³ is obligatory, since otherwise four triples with p² are needed and only one of them can supply q. The other triples must contain at least five p, so two of them have the form p²r and the third contains p. At least one of the first two, or the third, supplies the second q. Checking the distributions gives the following table, up to permutations of a,…,f.

| H | Which pairs with q are absent | Number of cell sets |
|---|---|---:|
| p³, p³q, p²q | none | 2 |
| p³, p²q, p²a, pq² | qa or qb | 5 |
| p³, p²q, p²a, pqa | none | 1 |
| p³, p²q, p²a, pqb | none | 4 |
| p³, p²a, p²b, pq² | none | 4 |

In all five rows H contains exactly eight p, so all pairs with p are obligatory, including p². All pairs with q are obligatory, including q², except in the second row, where exactly one pair with a single prime is missing. We enumerate the necessary subsets of the 15 possible pairs among a,…,f. Each of these primes must have exactly 6 occurrences. The script `sets.py` uses the permutations of the six primes that preserve H and the missing pair. This gives 16 cell sets in all.

## Arrangement and diagonals

In `ldata.py` and `sets.py` an exponent vector is encoded as an integer in base 32. The largest exponent on the whole board is 18, so there are no carries. Triples of cells are grouped by the sum of their codes and joined with the complementary triples that add up to the code of P. For a 6-set with increasing numbers the splitting after the third number is sufficient. This gives all lines with the required product.

In `boards.cpp` every line has a mask of the lines disjoint from it and a mask of the lines having exactly one cell in common with it. First pairwise disjoint rows are chosen, each time through the free cell with the smallest number. This enumerates the unordered partitions without omissions. We require at least eight possible crossing lines, each of which meets every chosen row in one cell. This condition is needed for the six columns and the two diagonals.

The columns are chosen in the same way, now from the set of crossing lines. At every step we require at least two candidates for the diagonals with exactly one cell on every chosen column. Of the two directions it suffices to take the one in which the line through cell number zero has a smaller index among the rows than among the columns, since transposition is allowed.

From the lines crossing the rows and the columns we choose two disjoint ones. Each gives a bijection of the rows onto the columns. The composition of the first with the inverse of the second must swap opposite rows, that is, it must be an involution without fixed points. Conversely, the three pairs of this involution can be numbered as opposite rows and the columns can be arranged by the first bijection. This is an exact condition on the pair of diagonals.

There are 62 220 942 partitions into rows that survive the pruning by eight candidates, 403 partitions with columns and two possible crossing lines, and 153 variants with disjoint crossing lines. Only 10 of them give the required involution. They belong to the three cell sets with numbers 5, 11 and 14, counted from zero. The log `all.log` and the list of lines `all.out` are attached.

## Exclusion of the ten variants by two binary digits

For a letter u put Xᵤ = u−1 and λᵤ = v₂(Xᵤ). Neither p nor q equals two. Indeed, if p = 2, a line through p³ would have one even cell and a line through p² two even cells. For q = 2 the lines through q² and through q are compared in the same way. Hence every cell contains at most one occurrence of the prime 2.

Expand the product in every cell as a product of the (1+Xᵤ) with multiplicities. The constant and linear terms give one and the same sum on every line, so the nonlinear parts must give equal sums too.

Call edges all unordered pairs of letters that occur together in some cell. Loops are allowed. Let m be the minimum of λᵤ+λᵥ over the edges. It is positive, since in every pair at least one letter is odd. All terms of degree three have a strictly larger binary valuation, since one factor Xᵤ with positive valuation can be split off. After the nonlinear part is divided by 2ᵐ and reduced to its parity, only the edges on which the minimum is attained remain. Pairs inside triples are counted with multiplicities. The number of minimal pairs must have the same parity on all 14 lines.

To enumerate the sets of minimal edges it suffices to take the vertices of the polytope

    0 ≤ yᵤ ≤ 1,     yᵤ+yᵥ ≥ 1 for all edges.

Indeed, yᵤ = min(1,(λᵤ+1)/(m+2)) gives equality on the minimal edges and only on them. When the value is truncated to 1, the second summand is strictly positive. The set of edges with equality at an arbitrary point is the intersection of such sets at the vertices of its convex representation, since all inequalities are one-sided.

The vertices have coordinates 0, 1/2, 1. In the graph of the active edges a component with a coordinate 0 or 1 has all coordinates among these two values. A component with an odd cycle or a loop has all coordinates equal to 1/2. The remaining case is impossible at a vertex, since in a bipartite component without boundary coordinates one can slightly increase the values in one class and decrease them in the other, and also make the opposite change.

The script `check.py` enumerates all 3⁸ assignments and closes the family of the sets of active edges under intersection. For the cell sets 5 and 14 the parity check alone excludes all arrangements. For every arrangement of cell set 11 only one set remains: all nine pairs between {b,c,d} and {e,f,p}.

Hence λ_b = λ_c = λ_d = s and λₑ = λ_f = λₚ = t, where m = s+t and t > s by the inactive loop pp. The edges ab and qb are inactive, so λₐ and λ_q are greater than t. All cubic terms have valuation at least m+2. For p³, p²q, p²a it suffices that 3t ≥ s+t+2, and for pqb that λ_q ≥ 2.

Divide Xᵤ by 2ˢ for b,c,d and by 2ᵗ for the other letters. Modulo 4 the resulting residues of the six letters b,c,d,e,f,p are 1 or 3, and those of a,q are 0 or 2. There are no pairs inside b,c,d. For every pair outside b,c,d an additional factor 2ᵗ⁻ˢ, equal to 0 or 2 modulo 4, remains after 2ᵐ is taken out. Checking all 2⁹ assignments of the residues gives no equal sums on the lines. This completes the proof.

## Independent exclusion of the last stage by the order of the primes

In `order.cpp` each of the 10 variants is checked for all 8! strict orders of the primes. We replace Xᵤ by the sum of the strictly positive gaps from 1 to u between neighbours of the order. On every line only quadratic and cubic terms remain. The program accumulates symmetric tensors of coefficients, running over both orientations of a pair and the six permutations of a triple. For a fixed monomial in the gaps this multiplies the ordinary coefficient by the same positive number for all lines. The multiplier equals the product of the factorials of the multiplicities of the indices of this monomial. For every order two lines were found with componentwise ordered coefficients and at least one strict comparison. Since all gaps are positive, the sums of these lines are different.

## Reproduction

Python 3 and a C++20 compiler are required. The runs are made from this folder with the assert checks enabled.

* `sh run.sh` reproduces the classification and the modular exclusion.
* `sh run.sh order` adds the check of the orders.
* `python3 check.py` quickly checks the final stage only, from the existing `lines.dat` and `all.out`.

Neither proof by itself excludes the other types with Ω(P) = 11.

## Additional restrictions for nine primes

For ω(P)=9 the same count gives E ≤ 5. Below we use the [theorem on pairwise products](../../howell/README.md).

### The tripled prime cannot equal two

Let P = 2³p₁…p₈. The number of even cells on a line has constant parity because the sums are equal. It can be 1, 2 or 3.

If the number is even, every line contains one cell with exponent 2 of the prime 2 and one with exponent 1. There are six cells with exponent 2 in all. Only one of them can equal 4; each of the others consumes at least one unit of E. Hence these are 4 and five cells of the form 4pᵢ, and outside them the degrees do not exceed two. Replacing every 4 inside these six factorisations by a single factor 4, we get at most two factors in all cells and the same multiset of factors on every line. We pad with ones up to two factors in every cell and apply the theorem on pairwise products.

If the number is odd, there are no cells with exponent 2. Among the cells of degree at most two the factor 2 can occur only nine times: in 2 and in eight pairs. Of the 18 necessary occurrences at least nine must lie in H. Suppose H contains h cells with exponent 3 and j cells with exponent 1. For h ≥ 1 we have 2h−1+j ≤ E ≤ 5, since only one of the first h cells can equal 8. For h=0 the condition 3h+j ≥ 9 is obviously impossible. For h ≥ 1 it forces h=3, j=0 and E=5. The three cells with exponent 3 have the form 8, 8pᵢ and 8pⱼ, and the nine cells with exponent 1 occupy the other positions divisible by two.

The rows and columns in which exponent 3 occurs contain no other even numbers. Hence the nine cells with exponent 1 fill the rectangle R×C of the three remaining rows and the three remaining columns. A diagonal, as a bijection of the rows to the columns, cannot avoid R×C. Otherwise it would send R to the complement of C and the complement of R to C, so that it would not pass through the cells with exponent 3 either. Hence every diagonal contains three cells of R×C. Both bijections map R onto C, whence R is invariant under the reversal of the order. The reversal of the six rows has no fixed points, and an invariant set of three rows is impossible.

### If the exponent of the prime 2 equals two

If at least one cell is divisible by 4, the number of even cells on the corresponding line equals one. By parity it equals one on all lines. Again there are six cells divisible by 4, and E ≤ 5 gives 4 and five cells 4pᵢ. As in the first case, the theorem on pairwise products applies. Consequently, in a possible solution all 12 even cells are divisible by 2 only once.
