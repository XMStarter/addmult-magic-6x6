# The fifth range of products

The check of 4·10⁹ < P ≤ 5·10⁹ for S ≥ 550 and x ≥ 240 follows the [method of the fourth range](../product4/README.md). The table sizes and the [arithmetic check](audit/README.md) were recomputed for the new bound. After the first stage 597 950 products remained; after the second, 254 454 products, 1 279 731 intervals and 290 539 920 pairs (S,P). In the [log](range.log) the largest sum after the filter is 15 240.

A [branch for 512 labels](extra.hpp) was added to the usual check on 256-bit masks. It is called when the previous capacity is exceeded and uses the same logic. The conditions for continuing and building are the same as for the [third range](../product3/README.md). To rerun, execute `bash setup.sh` and then `bash run.sh` in the directory product5. To continue, one can run `./full i 254454`, where i is the last printed value of index in the log log5000. The range may be considered excluded only after a normal exit with the line index=254454, the final counters and a check that the output is empty.

## Completion

The [computation](log5000) reached index 254 454 and exited normally; the file sol5000 is empty. Out of 290 539 920 pairs (S,P), 41 740 236 remained after the first conditions, and 22 224 936 pairs were passed to the intersection check. The largest group contained 1915 lines. The largest number of different labels is 258, so the 512-label branch was used as well. No complete arrangement of rows and columns with the required intersections of both diagonals was obtained. This finishes the range and gives P > 5·10⁹ when the previously checked sums and maxima are taken into account.
