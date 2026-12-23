# One doubled and nine single primes

The product P=p₀⋯p₈p₉² is considered, where all ten primes are distinct. In every line of the file grids the number 10 is followed by 36 words by the rows of the square. The digits denote the indices of the primes, and an underscore denotes the number 1. In this catalogue all 36 monomials are distinct and the products coincide on the 14 lines. The sums are checked separately.

## Restrictions on the arrangements

Let z be 1 if the number 1 is present and zero otherwise, let f be the number of cells with separate primes, and m(x) the total number of factors in the cell x counted with multiplicity. The sum of all m is 66. Hence

    h = Σ max(0,m(x)−2) = 2z+f−6 ≤ 6.

Each of the nine single primes marks a permutation mask with one position on each diagonal. Of the 720 permutations 96 are of this kind. Any two of the nine masks are different. Otherwise neither of the two corresponding letters ever stands alone, so f ≤ 8 and h ≤ 4. But all six coinciding cells contain both letters, and at least five of them must have additional factors to avoid repetitions, which requires h ≥ 5.

The doubled prime gives a matrix of nonnegative integer exponents with sum 2 on each of the 14 lines. It is a sum of two permutation matrices. Indeed, the bipartite multigraph between the rows and the columns in which the exponents give the numbers of edges has degree two and splits into even cycles. Alternating along every cycle gives the two permutations sought. Enumerating all pairs of permutations with the two required diagonal sums gives 14 763 different matrices. In allowed.h a matrix is represented by the two bit masks of the positions with exponents at least 1 and at least 2.

## The nine masks and the symmetries

base.h builds the 192 symmetries. These are the simultaneous permutations of rows and columns that commute with the reversal of the order, combined with the reflection of the columns and the transposition. Every mask is taken to mask zero by exactly two symmetries. This is checked by the program. The nine masks are enumerated in increasing order of their numbers, and the lexicographically minimal sorted 9-set of every orbit is kept.

If some initial segment has a smaller sorted image, adding new masks can only decrease the first members of this image. Hence such a segment can be pruned. The procedure canonical compares the images that start with 0, since the others are certainly larger. For every pair of masks i,j the value tmin contains the smallest possible second index after one of them is taken to zero. When the second number is smaller than the second number already chosen, no continuation is possible. For every threshold and every mask number the array all collects the masks that give a value of tmin not below the threshold. The final check canonical is also carried out on the complete 9-set. All variants of the matrix of the doubled prime for a given 9-set are taken into account, so the symmetries that preserve the set of the nine masks may give duplicates. This does not affect completeness.

## Bound by groups of cells

For every cell x let J(x) be the set of its single letters. Cells with the same J must differ in the exponents of the doubled prime. The number of cells in a group g does not exceed three, and the sum of these exponents is at least g(g−1)/2. For all groups together

    W = Σ g(g−1)/2 ≤ 12.

Let c be the number of empty J and u = Σ max(0, |J(x)|−2). The sum of the |J(x)| is 54, so the number of one-element J counted with multiplicity is s=18−2c+u. They are split into at most nine groups. From g(g−1)/2 ≥ g−1 and g(g−1)/2 ≥ 2g−3 we get

    12 ≥ W ≥ c(c−1)/2 + max(s−9,2s−27).

For c=0,1,2,3 this gives u ≤ 1,3,5,6 respectively. In particular u ≤ 6, u ≤ 1+2c and W ≥ 6.

In full.cpp, in a partial choice of masks the number of empty cells does not exceed three plus six for every remaining mask. If only one mask remains, the empty cells can split into two groups only, so there are at most six of them. The current value of u grows monotonically and does not exceed six. Besides, if some pair of letters already chosen occurs in r cells without the other chosen letters, at least r−1 of these cells will eventually have additional factors. The sum of these costs over all repeated pairs, together with the current u, does not exceed h ≤ 6. The array overlap stores all pairwise intersections in two or more positions, from which the positions with three or more marked letters are removed.

In assign the groups of equal J are built exactly and W is checked. Groups of size one need no comparison. For every pair of positions the bit set of the matrices of the doubled prime that distinguish these positions is stored in advance. In place the W such sets for all pairs inside groups are intersected. The remaining matrices guarantee all conditions on the products and on distinctness. The separate program extract.cpp checks every resulting line on all 36 cells and all 14 lines.

## Comparison of the sums for cells of degree five

The schemes containing a cell of degree five are selected into the file peak. For every scheme all 10! orders of the primes are considered. Denote the primes in decreasing order by q₀,…,q₉, and put Xᵢ=qᵢ−1 and dᵢ=Xᵢ−Xᵢ₊₁, where X₁₀=0. All d are strictly positive.

Expanding every cell as a product of brackets 1+Xᵢ with multiplicities, we get the same constant and linear terms in the sum of every line. The rest consists of pairwise products of the X and of terms T for every cell of degree at least three. The quantity T equals the sum of all products over three or more positions of the given cell. The cell of degree five itself gives a T of 16 terms.

### Comparison of two lines

In order.cpp the masks s ⊆ t denote two initial segments of the order. In every word choose two different positions, the first with a symbol of s and the second with a symbol of t. The number of such ordered choices on a line is the coefficient of dᵢdⱼ, where i and j are the last indices of the segments. For s=t it is twice the coefficient. Indeed, Xₖ = dₖ+⋯+d₉. The same letter at different positions takes part with the corresponding multiplicity.

cmp[s][t] packs the comparisons "not less than" of these numbers for all ordered pairs of different lines. When the next symbol is added to the order, the mask of comparisons is intersected with the conditions for all preceding initial segments and for the current one. If a pair remains in which all high cells of the second line are also present in the first (the mask fast), the sum of the first line is strictly greater. Indeed, all quadratic coefficients of the difference are nonnegative, and the high terms of the second line cancel. Different lines consist of different sets of formal monomials and the change of variables is invertible, so at least one coefficient is strictly positive.

The condition is checked already on incomplete orders. fut[s][t] stores the intersection of cmp[s][r] over all r ⊇ t. For s=t all cmp[u][r] with t ⊂ u ⊆ r are included in addition. For a fixed t the intersections are built through the one-letter extensions of t in decreasing order of the bit masks. If a comparison survives under all such continuations, it survives for any complete order with the given beginning.

In strong one more sufficient condition is applied on a complete order. After the common high cells are removed, we try to match every high cell of the second line with a separate cell of the first that contains at least as many factors and dominates it in their ranks in decreasing order. On success, to every term of T of the second line there corresponds a term of T of the first that is not smaller. In the differences after the substitution of d all coefficients are nonnegative, and strictness follows from the same formal difference of the lines. If the greedy matching fails, the comparison is not used.

Finally, double.hpp takes sums of two lines with repetition allowed. For each of the 105 pairs the vectors of the 55 quadratic coefficients and of the indicators of the high cells are added. If for some two vectors all coordinates of one are not less than the corresponding coordinates of the other and at least one is greater, the sum of two lines is strictly greater than the other sum. In this check the T are regarded as separate positive variables. There are at most four of them, since one cell of degree five already contributes 3 to h ≤ 6. The 64 one-byte fields have enough room, since even for a line with 11 letters the total number of ordered pairs of different positions is bounded by 110.

### Inequalities by the ranks of the primes

The file orders lists the remaining orders. The first column is the line number of peak, counted from one, the second is the number 10, and then come the labels in decreasing order of the primes.

By the order of the distinct primes qᵢ ≥ bᵢ, where b = (29,23,19,17,13,11,7,5,3,2). In any high cell choose two positions with ranks i,j. Single out in T the terms with both positions and at least one additional position. Hence

    T ≥ Xᵢ Xⱼ (∏ bₖ − 1),

where the product is taken over all other positions of this cell, including repetitions. Also T₁ ≥ T₂ if the first cell dominates the second in the number of positions and in the ranks, as in strong.

The certificates of proof, one for every line of orders, contain either one row of coefficients or ten. In every row the first 14 numbers give a combination of the 14 sums with zero sum of coefficients. The remaining numbers are nonnegative and serve as weights of the inequalities subtracted. First come the bounds by two positions, then the comparisons of the T with each other. The exact order is set by problem in verify.py. With one row the result is used as it is; with ten rows each is multiplied by the corresponding d, from d₀ to d₉, and the results are added.

If all 14 sums are equal, the result cannot be positive. In verify.py the expressions of X in terms of d are substituted and the T are kept as separate positive variables. It is checked that the coefficients of the resulting polynomial are nonnegative and that at least one is strictly positive. This gives a contradiction even when one or several primes attain their lower bounds. The check is entirely in integers. To search for the certificates, find.py uses linear programming, and the coefficients found are converted to integers.

## Summary of the full enumeration

For the 9 763 560 9-sets of masks with a sufficient margin of exponents the possible matrices of the doubled letter are checked. 434 793 lines of the catalogue are obtained in 45.85 CPU seconds on the original machine. The table gives the numbers of lines with a given h and a given maximal degree m. The logs keep an additional breakdown by the number of cells of degree at least three and by the presence of the number 1.

| h | m=2 | m=3 | m=4 | m=5 | Total |
|---:|---:|---:|---:|---:|---:|
|0|12|0|0|0|12|
|1|0|44|0|0|44|
|2|0|632|1|0|633|
|3|0|6693|273|0|6966|
|4|0|51 327|4211|7|55 545|
|5|0|155 047|27 810|99|182 956|
|6|0|139 125|49 207|305|188 637|

The lines are not reduced completely by the symmetries of the board, so some schemes occur more than once. For example, the 632 lines with h=2 and m=3 are the schemes with exactly two cells of degree three; up to the 192 symmetries and the renaming of the single primes they form 617 classes, the same 617 schemes that are built independently in [heavy2](../../heavy2/README.md).

### Local condition for m=5

In the row and in the column through a cell x of degree m at least m−1 separate primes are required outside x if the given line does not contain the number 1, and at least m−3 if it does. Indeed, the remaining five cells must have total degree 11−m. The number 1 is possible on one of the two lines only, so in all at least 2m−4 different prime divisors of P/x are required. There are at most 11−m of them. Hence m ≤ 5, and for m=5 all bounds are attained. The cell x lies off both diagonals, since an additional line would require at least two more separate primes different from the six already used. One of the lines contains 1,ab,cd,e,f outside x, and the other a,b,c,d,ef. Here a,b,c,d,e,f are six different primes. The equality of the sums requires

    (a−1)(b−1)+(c−1)(d−1)=(e−1)(f−1).

The program peakcheck.py checks this structure for every line of peak. The additional equality of the sums is already part of the system of all 14 lines.

## Result for degree five

With the obligatory products on both diagonals and on all rows and columns, the catalogue contains 411 schemes with a cell of degree five. For them 1 491 436 800 orders of the primes are checked, including the groups with a common beginning of the order that are pruned as a whole. After the comparisons 9148 orders remain. Integer certificates are checked for each of them. In 8768 cases one row of coefficients was sufficient, and ten were used in 380. Thus for Ω(P)=11, ω(P)=10 equality of the sums and products on all 14 lines requires m ≤ 4, with no restriction on S.

During the search 92 certificates were additionally recovered through repair.py in two batches. The final file proof is checked as a whole by the command python3 verify.py, and the result is stored in verify.log. The output of order.cpp is in order.log.

## Reproduction

For a full repetition run, in the folder of this check,

    sh run.sh

g++ with C++20, an x86 processor with AVX2 and AVX-512BW, Python 3 with the standard library, cmp and enabled assert checks are needed. In the full check the generator full.cpp is given the parameters 1 1. The first means enumeration of all prefixes, the second switches on the output of all arrangements. The script checks that the catalogue coincides, rebuilds the selections peak and h3, checks the structure of the schemes of degree five, repeats the comparison of all orders and checks the exact certificates of proof. To check the certificates only, the command

    python3 verify.py

is sufficient. The search for the coefficients can be repeated separately, in a copy of the folder, if NumPy and SciPy are available. These commands overwrite proof.

    OPENBLAS_NUM_THREADS=1 OMP_NUM_THREADS=1 python3 find.py
    OPENBLAS_NUM_THREADS=1 OMP_NUM_THREADS=1 python3 repair.py
    mv proof.new proof
    python3 verify.py

The program repair.py handles the cases in which direct rounding or conversion of the coefficients to fractions did not give a certificate. It determines which coefficients can be made strictly positive in one combination. The equations for the other coefficients are reduced to echelon form with exact fractions, the free variables are rounded after scaling, and the basic ones are recovered exactly. Whatever numerical heuristics were applied, all the certificates obtained are checked again in integers.
