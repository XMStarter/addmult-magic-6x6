# The next range of products

The search covers 10⁹ < P ≤ 2·10⁹, S ≥ 547 and maximum x ≥ 240. For the first bound on P see the [previous computation](../product/README.md).

The [divisor filter](../product/BOUND.md) and the [rank filter](../product/RANK.md) leave 143 884 products and 66 383 311 pairs (S,P). This gives 576 894 intervals with S ≤ 5718. The exact data files can be recreated with `bash setup.sh`; they are not needed in the archive. The intermediate totals are in [candidate.log](candidate.log), [range.log](range.log) and [size.log](size.log).

## Changes in the search by 5-sets

[glue.hpp](glue.hpp) computes the divisors x that could be the maximum of some line. This requires 6x ≥ S+15. For t = S−x it means t ≤ 5x−15. For every value q = P/x the largest admissible t is computed in advance. This speeds up the first stage and keeps both 5-sets with common t and q, even if the second line contains a number larger than x.

Instead of enumerating all intersections of the lines (q,t) we use a direct index by q. We go through the admissible P and x, select all matching q and check whether S = x+t lies in the intervals. If x does not exceed the second threshold of the previous method, one of the lines crossing in it must contain a number larger than x. Hence S ≥ x+(x+1)+10 = 2x+11. After that the same checks are applied: the number of maxima, the number of lines, the coverage of all values and the compatibility of the two diagonals.

The largest sum for which the 5-set codes are computed is 8045; the fields are checked by assertions. In the [block check](blocks.hpp), for S ≤ 5718 we have (3S)⁹ < 2¹²⁸ and (4S)⁸ < 2¹²⁸. The product of the four corners does not exceed (S/2)⁴ by the inequality between the arithmetic and the geometric mean, since the corners belong to two rows. Therefore even after squaring and multiplying by m^m with m ≤ 8 it does not exceed (4S)⁸. In the intersection of the chosen rows and columns, when their numbers add up to six, the product is at most P³, and P³·9⁹ < 2¹²⁸ holds. With two unknowns, 4z ≤ s² ≤ (4S)² < 2³¹ has already been checked before the switch to 32-bit numbers.

## Reproduction and continuation

From the current directory run `bash setup.sh`, then `bash run.sh`. A GCC compiler with C++20 and AVX-512, VL, VPOPCNTDQ is required. Keep assert enabled. The progress log is [log2000](log2000). To continue a partial run, start the built program as `./full i 143884`, where i is the last printed value of index. The indices start from zero and the right end is not included. If the log is incomplete, nothing can be concluded about the remaining P. A finished computation must have the line with index=143884, the final counters and a successful exit. If the file sol2000 is not empty, check the square separately.

## The finished computation

The [log](log2000) reached index=143884. Out of 66 383 311 pairs, 22 028 972 were selected by the number of possible maxima and lines, and then 13 188 185 were passed to the solver. The number of trial pairs of a row and a column through the maximal entry was 1 942 739 820. There are no complete grids, leaves=0. Among the pairs checked the maximum is 1330 different 6-sets and 204 values, which fits the masks.

Together with the previous range, the check of S ≤ 546 with largest entry at least 240, and Morgenstern's published bound for maximum below 240, this gives the necessary condition **P > 2 000 000 000**.
