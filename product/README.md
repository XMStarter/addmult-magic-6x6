# Products up to one billion

**Result.** For S ≥ 544 and maximal entry x ≥ 240, every P ≤ 1 000 000 000 is excluded. The [run](log1000) finished without a complete arrangement. Combined with the searches for smaller sums and with Morgenstern's published bound for x < 240, this gives the necessary condition P > 1 000 000 000 with no restriction on S. It is not a general proof that no square exists.

## Two independent ways to restrict the problem

The [selection of products](BOUND.md) uses the first 30 divisors of P, the fact that the entries are pairwise distinct, and the upper bound S ≤ 4092. This leaves 88 374 possible products; the whole list [e544](e544) was checked a second time [in Python](audit.log). An [additional estimate](RANK.md) was developed separately; its cuts are not needed for the proof up to one billion.

The second part of the computation builds the admissible 6-sets from matching pairs of 5-sets. Take any of the 14 lines, let x be its largest number, t = S−x and q = P/x. At least one more line passes through the cell x and meets the first line only in that cell. This gives two disjoint 5-sets with sum t and product q. The second 5-set **may contain members larger than x**. Only the first one must lie entirely below x.

With B = 10⁹ it is necessary that

    q ≤ 6B/544,   t < 4092,   q·max(1,544−t,ceil(t/5)) ≤ B.

[gen.hpp](gen.hpp) and [full.cpp](full.cpp) enumerate the 5-sets a<b<c<d<e of positive integers under these restrictions. The encoding fields of the first four members and of t are checked by assertions. The key is the pair (q,t), grouped by the high bits of q. The low-bit fields and t are sorted inside a group. For each key that has disjoint 5-sets we keep two thresholds. The first is the minimum, over all pairs, of the smaller of the two maxima. The second is the minimum of the larger one. If p is the largest prime divisor of q, then one of the 5-sets contains a number that is at least 2p, hence t ≥ 2p+10.

## Finding a common point

In the coordinates (S,P) a key defines the line P = q(S−t). We consider the integers x = S−t strictly above the first threshold that satisfy B ≥ P ≥ 253000(S−140). The latter estimate follows from the [inequality on 30 numbers](BOUND.md). Every prime divisor of P must have six distinct multiples in the square, hence 6p ≤ S−15.

For every S the [algorithm](group.hpp) maintains the list of active lines. At least six different keys with the same P are needed, because the maxima of the six rows are distinct. First we count the coincidences by hash, saturating at 6. Collisions can only leave extra candidates. Then the exact values of P are compared inside the sorted list.

One key can account for the maximum of a row and of a column at the same time only when x is above the second threshold. Therefore the number of keys plus the number of such double keys must be at least 12. The upper estimate of the total number of possible lines must be at least 14. The absolute maximum must be the maximum of both a row and a column and must satisfy x ≥ 6·max{p prime, p divides P}. The largest candidate for this role gives the upper limit xmax for all the numbers.

## Arranging the cells

[attach.hpp](attach.hpp) applies [e544](e544) and, for the remaining pairs (S,P), collects all lines with x ≤ xmax and a 5-set below x. Uniqueness of the maximum rules out duplicated 6-sets. We iteratively remove a line that contains a number occurring only once in the whole list. All 36 numbers must occur at least twice, and the 12 numbers of the two disjoint diagonals at least three times.

The [search by rare numbers](../search/s446-572/rare/README.md) is used with enlarged index arrays. When the row and the column through the maximum are chosen, two disjoint possible diagonals must remain from the very beginning. The 2×2 identities and the restrictions from the complementary rectangles are checked when six rows and columns in total have been chosen. As in the main search, the permutation of the second diagonal relative to the first one must consist of three transpositions.

[blocks.hpp](blocks.hpp) uses __uint128_t integers. For S ≤ 4092 and m ≤ 9 the sum s in the rectangle check is at most 3S. In the two-block check m ≤ 8 and s ≤ 4S. Both upper bounds for s^m are below 2¹²⁸. The product of the intersections does not exceed P³, the square of a block product does not exceed P⁴, and each is below 2¹²⁸. In the mean-value check the product of the remainder and m^m does not exceed s^m whenever an admissible continuation exists, so it fits as well. If the left-hand side overflows on an invalid branch, unsigned multiplication can only let that branch through to the later checks. These estimates have to be revisited if the range is changed.

| Stage | Count |
|---|---:|
| 5-sets | 81 098 960 |
| Keys with a pair of disjoint 5-sets | 4 148 861 |
| Keys with a non-empty working interval | 1 852 608 |
| Pairs (S,P) with six or more keys | 14 492 897 |
| Pairs after the checks of the maximum and of the number of lines | 12 906 207 |
| Pairs after the selection by divisors | 7 312 902 |
| Pairs passed on to the arrangement stage | 4 549 350 |
| Complete grids | 0 |

## Reproduction

On Linux with GCC, AVX-512, VL, VPOPCNTDQ and Python 3, run from this directory

    g++ -std=c++20 -O3 candidates.cpp -o candidates
    ./candidates 1000000000 544 >e544
    python3 audit.py 1000000000 544 e544
    g++ -std=c++20 -O3 -march=native -fno-strict-aliasing full.cpp -o full
    ./full 1000000000 544 >sol1000 2>log1000

Do not disable assert. The expected outcome is an empty file sol1000 and a last line with leaves=0. This run is specialised for the stated bound. No conclusion should be drawn from an empty solution file alone, without the complete log and a successful exit of the program.
