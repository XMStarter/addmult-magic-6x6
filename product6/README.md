# The interval 5·10⁹ < P ≤ 6·10⁹

The working region is S ≥ 556 with maximum x ≥ 240. The [previous computation](../product5/README.md) explains the algorithm. The tables were enlarged to 23 900 and the product accumulator in candidates.cpp to 320 bits. To reduce memory, [full.cpp](full.cpp) first counts the number of records needed in every group and then reserves the exact group size. The list itself is formed in a second pass, and the equality of the sizes is checked. When the common array is built, space is reserved in advance to lower the peak memory use during reallocations. The reserve is not an upper bound.

    bash setup.sh
    bash run.sh

The first approximation left 662 279 products; after the check through the ranks of the divisors there [remained](range.log) 275 396 products, 1 453 535 intervals and 371 238 065 pairs (S,P). The largest S is 18 207.

The [final log](log6000) reached index 275 396. 371 238 065 pairs were checked, 44 979 323 passed the first filter, and 23 490 211 reached the arrangement check. The largest group has 2109 6-sets, and the largest number of distinct values is 263. 9 403 134 932 search nodes were processed. The file sol6000 is empty, leaves=0, and the exit code is 0. The [arithmetic check](audit/README.md) was carried out separately.
