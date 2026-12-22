# Adaptive order of the starts

This is the version compact4 with an additional choice of the starting label by the share of 6-sets that contain a number ≥ M. The generator of S,P and of the 6-sets, the intersection check, the restriction on both diagonals, the 2×2 identities and the final involution check are inherited from compact4. All the mathematics assumes 36 distinct positive integers.

## Running

GCC with C++20 and AVX-512, VL, VPOPCNTDQ are required. Build with assert enabled. The verified capacity is 8192 6-sets and 256 different labels per group for S ≤ 700. The parameter M is passed in from an external proof of a lower bound on the maximum. To search without such a bound, use M = 1.

    COMPACT_HEADERS=1 bash build.sh
    ./wide 566 566 240 0 >sol566 2>log566

The last command is an example of a complete search for S = 566 and M = 240, with the minimal threshold for P equal to zero. The program exits at the first grid found. The profiling mode of build.sh uses only a share of the groups of S = 478; the counters before and after profiling must coincide. A complete search on large sums needs more memory than the tests. In the prepared build all control counters [before](train) and [after](after) the profile-guided optimisation coincided.

## Justification

In a group of n 6-sets let H of them have maximum ≥ M. For n > 1000 and 20H ≥ 9n the list of labels for the starts includes all numbers ≥ M and, in addition, the numbers with initial frequency at most 100. In the other groups only the numbers ≥ M are chosen. The candidate with the smallest score is chosen as in compact4. In groups with n > 500 the score of a label x is the sum, over all remaining 6-sets with x, of the products of the two smaller current frequencies among the other five numbers. In small groups the current frequency of x itself is taken.

While there is a label that occurs in a single 6-set, that 6-set is removed. In an actual grid every number occurs at least in a row and in a column, so such a removal cannot be the first to affect its lines. If no label ≥ M remains, no further starts are needed. Otherwise we choose the next label x, check all pairs of available 6-sets whose only intersection is x, and then remove the lines containing x. For any admissible grid, the first removal that affects it happens exactly at the choice of x. Its row and its column through x are still available and are checked. This is why x may be chosen below M. Only the orientation of the pair depends on transposition.

In [order.hpp](order.hpp) the 6-sets available at each choice are a prefix of the order reverse to the removal. The array pivot marks the explicitly chosen starting labels. After x is removed, no other 6-sets with the same x exist, so extraneous 6-sets grouped by their last number cannot join the group of a start. In [solve.hpp](solve.hpp) the final check additionally requires the presence of a number ≥ M. The thresholds 1000, 45% and 100 affect only the order of the search.

[Control tests](test.log) and an [independent check](verify.log) of the reconstruction of grid no. 15311 with a known defect of one diagonal were carried out. For it, a separate test build corrects the formula for the sum of a block. The result 27/28 serves as a check of the search mechanism. Additional [threshold checks](check_adapt.py) cover 28 positive examples with prescribed lines, 6 negative ones with a cycle of length 6 between the diagonals, and 6 negative ones with the whole grid below M. All tests passed. The control scripts `check.sh` and `verify_control.py` need the file example15311.txt, which is not included in the repository.

On two partial samples of S = 560 the number of nodes for the same set of groups dropped from 38 046 352 to 35 009 476, and on a sample of S = 566 from 25 582 736 to 25 182 694. The total reduction is 5.40%. These are branching counters; the time to prepare the 6-sets stays the same. The samples do not exclude either sum as a whole.
