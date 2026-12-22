# The third range of products

The search covers 2·10⁹ < P ≤ 3·10⁹, S ≥ 547 and x ≥ 240. The structure of the search repeats the [second range](../product2/README.md).

The [divisor filter](../product/BOUND.md) and the [rank filter](../product/RANK.md) left 194 943 products and 137 063 256 pairs (S,P). This gives 858 837 intervals with S ≤ 9083. A sampled [independent check](audit/check.py) for 283 products and 95 839 pairs passed, see the [log](audit/verified).

The fields of the 5-set codes are 6, 7, 9 and 12 bits for the four smallest numbers. They are followed by 16 bits of the sum and 14 bits of the low part of the product. The full product is stored in a 64-bit unsigned type. All bounds are checked by assertions. In the 2×2 blocks the product of the corners does not exceed P², and after squaring it fits into 128 bits. The product of eight known cells does not exceed 9083⁸. For the intersection with six chosen lines the product is at most P³. In the mean-value check, when the powers might exceed 128 bits the corresponding test is skipped, except for m=2, where the right-hand side always fits and the discriminant is checked exactly.

To reproduce, run `bash setup.sh`, `python3 audit/check.py` and `bash run.sh` from the directory product3. The build requirements are the same as for the second range. To continue, one can run `./full i 194943`, where i is the last printed value of index in the log [log3000](log3000); the right end is not included. If an answer appears, check it with the [verifier](../verify.py). The range counts as fully excluded only after a normal exit with the line index=194943 and the final counters.

## The finished computation

The [log](log3000) reached index 194 943 and the final counters, and the process exited with code 0. Out of 137 063 256 pairs, 31 557 872 remained after the check of the maxima and of the number of lines. Then 17 796 952 passed the multiplicity check; they contain 1 693 309 649 lines. 3 121 035 666 starting pairs of a row and a column were checked. The largest group has 1629 lines and 233 values. There are no complete grids, leaves=0. The file sol3000 is empty.

Together with the previous ranges, the check of the sums up to 546, and the published bound for maximum below 240, this gives the necessary condition **P > 3 000 000 000**.
