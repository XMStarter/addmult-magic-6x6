# Sums up to 400

**Result.** Among the squares of order 6 of 36 distinct positive integers with maximal entry ≥ 240 and magic sum S ≤ 400 there is no solution. No upper bound on the product was imposed separately. These two bounds and the finiteness of the computation are essential.

According to [Christian Boyer's site](http://www.multimagie.com/English/SmallestAddMult.htm#AddMult6), Lee Morgenstern excluded in 2023 the solutions with maximal number below 240. Accepting his result, we get the necessary condition **S ≥ 401**. The branch with maximum below 240 was not recomputed here. This conclusion does not establish the existence of a solution for S = 401 and makes no claim of priority.

## Reproduction

On Linux with GNU C++20 and Python 3 run `sh run.sh`. The script runs the control tests and then seven runs. When comparing the results with the logs, ignore the CPU time. Compiling with assert disabled is not recommended, because the checks include the control of the sizes of the bit masks.

The arguments of sum are the lower and upper bounds of S inclusive, the lower bound of the maximal entry and the lower bound of the product. The latter is zero in all runs. The parameters are tuned for the stated region. For arbitrary sums and larger sizes the representation of subsets would have to be changed.

## Why this search suffices

Denote the maximal entry by x. The row and the column containing x have a single common cell. After x is removed they are disjoint 5-sets with the same sum t = S − x and product q = P/x. Since the other numbers are positive and distinct, t ≥ 15, hence x ≤ S − 15 and S ≥ 255. For every prime p dividing P every row contains a multiple of p, and all six multiples are distinct. Consequently 6p ≤ x. This necessary condition is applied both to x and to q.

1. The function setup in sum.cpp enumerates the increasingly ordered 5-sets for every t. Grouping them by product, it keeps the groups with at least one pair of disjoint 5-sets. Going through x gives all possible (S,P). Repeated pairs are removed.
2. For every S all increasing 6-sets with this sum and one of the remaining products are enumerated again. For fixed four smaller numbers the last two have the form e and t′−e with e < t′/2. The product e(t′−e) increases with e, so it is safe to end the loop once the largest P is exceeded. The hash table compares the products themselves. All computations with products are exact. In this region even 400⁶ fits into uint64_t.
3. In solve.hpp the 6-sets of every pair (S,P) are represented by masks. For an assumed maximum x only the 6-sets with numbers ≤ x are used. At least 14 different 6-sets are required, at least 36 numbers must occur twice or more, and at least 12 must occur three times or more. The latter correspond to the cells of disjoint diagonals. All pairs of 6-sets R,C with the single common cell x are tried. They need not be ordered in two ways because of transposition.
4. Every remaining row contains exactly one number of C other than x and none of R. It can be named uniquely by that number. The columns are symmetric. Both diagonals must cross R and C exactly once each; the case of the cell x common to R and C is allowed. The other 25 numbers must occur both among the row candidates and among the column candidates. While this condition fails, the candidates containing unsupported numbers are removed. With fewer common values no continuation is possible.
5. The backtracking search always chooses the row or column with the fewest remaining options. Lines of the same kind must be disjoint, lines of different kinds must meet in exactly one number. Every choice also discards the diagonals that do not cross the chosen line exactly once. If fewer than two diagonals remain, the branch is closed.
6. In a complete grid, for two disjoint transversals D and E rename the columns so that D is the main diagonal. The transversal E then defines a permutation of the indices. It can be turned into the anti-diagonal exactly when it consists of three transpositions, since a simultaneous permutation of rows and columns conjugates this permutation to the order reversal. The check is done by verify. In the main search no complete grid with two admissible transversals remained even before this last check.

## Logs

| Interval of S | Log | Distinct (S,P) | Pairs R,C after the initial cuts | Recursion nodes |
|---|---|---:|---:|---:|
|255–350|log|383 020|1 436 490|2 115 283|
|351–370|log2|683 455|5 206 851|22 254 349|
|371–380|log3|573 195|6 053 206|41 692 538|
|381–390|log4|777 780|10 152 746|93 422 349|
|391–394|log5|377 652|5 667 509|63 153 744|
|395–397|log6|310 648|4 982 798|58 471 412|
|398–400|log7|335 133|5 704 275|74 037 769|
|**Total**| |**3 440 883**|**39 203 875**|**355 147 444**|

In every log the counters are cumulative within the run. In total 276 591 355 6-sets fell into the groups of the pairs (S,P) considered, including the groups with fewer than 14 6-sets.

## Control

* audit.cpp independently enumerates all 5-sets by recursion, without a preliminary filter by primes. For the seven end values of S it compares the multisets of the candidates P even before the repetitions are removed. All coincided, see audit.log.
* test.cpp and test.py feed 14 prescribed 6-sets of labels, shuffled at random, to the combinatorial part and compare all 14 reconstructed 6-sets. Each of the 36 positions of the maximal label was checked 10 times. All 360 tests passed, see test.log. The labels in these tests need not give equal sums and products.
