# The fourth range of products

The search covers 3·10⁹ < P ≤ 4·10⁹, S ≥ 547 and x ≥ 240. The [third computation](../product3/README.md) describes the number representation and the search scheme. The [divisor filter](../product/BOUND.md) and the [rank filter](../product/RANK.md) left 228 650 products, 1 086 237 intervals and 212 383 889 pairs (S,P), with S ≤ 11 703.

This series adds [necessary conditions for the starting pair](speed/README.md). Since the row and the column meet in the largest entry, through each of the other five numbers of either line another crossing line with a smaller maximum must pass. Every row and every column necessarily contains two cells that lie on at least three lines, because they cross both diagonals. Both diagonals are required before the first recursive descent.

The computations use exact integer arithmetic. The product of the four corners of one block is bounded by P², and its square is at most (4·10⁹)⁴ < 2¹²⁸. Eight other cells give a product below 11 703⁸ < 2¹²⁸. Every 5-set has a product of at most 6·4·10⁹/547, so the previous field sizes still apply. The code checks the limits on the packing, on the number of values and lines, and the order in which the lines arrive. If a limit is exceeded, the computation of the corresponding part is not counted.

Run `bash setup.sh` and `bash run.sh` from the directory product4. The build requirements are the same as for the [second range](../product2/README.md). To continue, one can run `./full i 228650`, where i is the last printed value of index in the log [log4000](log4000). The right end is not included. If an answer appears, check it with the [verifier](../verify.py). The range counts as fully excluded only after a normal exit with the line index=228650 and the final counters.

The run finished normally. The [log](log4000) reached index 228650; among the 212 383 889 pairs, 37 505 294 had enough lines to be checked, and 20 445 896 reached the solver. The maximum is 1954 lines and 236 labels. There were no complete arrangements. The output [sol4000](sol4000) is empty.
