# Sums 446 ≤ S ≤ 572 with maximal entry ≥ 240

Every sum from 446 to 572 was searched completely, without any restriction on P; no complete grid appeared. The sums were run one at a time by a sequence of solver versions. All versions enumerate the same set of pairs (S,P) and 6-sets and differ only in the order of the search and in the necessary conditions used to cut branches.

| Sums | Folder | Version |
|---|---|---|
| 446–447 | old | original algorithm with two diagonals |
| 448 | profile | the same, with statistics of the branching levels |
| 449–454 | search | adds the 2×2 block identities |
| 455–480 | fast | adds parity of the product, the discriminant for two unknowns, both sides of a closed block; complementary rectangles by direct division |
| 481–529 | three | the condition t = S−x ≤ x is dropped; union of compatibility masks when two or three diagonals remain |
| 530–532 | pivot2 | branching on numbers already in a row but not yet in a column, and vice versa |
| 533–544 | packed | every candidate line stored in one 64-bit word, then the pivot2 solver |
| 545–559 | [rare](rare/README.md) | coverage check and priority of rare numbers |
| 560–564 | [eight](eight/README.md) | choice of the next line by eight cells |
| 565–572 | [adapt](adapt/README.md) | adaptive order of the starting labels |

The per-sum summary lines are collected in [../RESULTS.tsv](../RESULTS.tsv). `logN` in a folder is the log of the run that started at sum N; in old, profile, search and fast one log covers several sums and its counters are cumulative. The files `solN` are the solution outputs; all are empty.

## The complete search

The row and the column containing the maximum x give two disjoint 5-sets with the same sum S−x and product P/x. Every prime divisor p of P has at least six distinct multiples in the square, whence 6p ≤ x ≤ S−15. We enumerate such 5-sets, obtain the admissible pairs (S,P) and generate all 6-sets with the given sum and product. For S ≤ 480 an unsigned 64-bit word suffices for the intermediate product of six numbers.

For every crossing in x, the existence of two disjoint diagonal candidates is required from the first step. Each diagonal must have exactly one common cell with every row and every column. Among the other ten lines the one with the fewest options is chosen. We check that an admissible pair of diagonals remains and narrow the sets of options by the intersection masks. In a complete grid, after one diagonal is identified with the main one, the other must define an involution without fixed points. Only such permutations are conjugate to the order reversal. No complete grid arose in these runs.

### The block identities

Pair the rows as (1,6), (2,5), (3,4) and the columns likewise; the nine combinations of these pairs are 2×2 blocks, and a block on the block diagonal consists of four diagonal cells. Two facts are used as necessary conditions on a partial grid.

* *Complementary rectangle.* When six rows and columns in total have been chosen, the cells not yet covered have the same sum and the same product as the cells in the intersections of the chosen rows with the chosen columns, because all 36 cells add up to 6S and multiply to P⁶. Known diagonal values can be removed from the uncovered part.
* *Two symmetric rows and two symmetric columns.* Their four corners are diagonal cells. On the complementary 4×4 part the eight off-diagonal cells have sum equal to twice the sum of the corners and product equal to the square of the product of the corners.

From such a sum s and product z of m unknown distinct positive integers the solver requires divisibility, the minimal possible sum m(m+1)/2, the parity condition for an odd product, the inequality z·mᵐ ≤ sᵐ between the means, and for m = 2 an exact discriminant test. If both diagonal labels of a chosen column lie in two already chosen rows, these rows are opposite, and their four diagonal labels form a diagonal block; another column must then take either two or none of the labels of this block.

In `fast` and later, the sum check of the intersections uses direct division instead of packed exponent vectors. With six chosen lines an intersection has at most nine cells, and 480⁹·9⁹ < 2¹²⁸ leaves room for the exact comparison of the powers. For S ≤ 550 both 550⁶ < 2⁶⁴ and 550⁹·9⁹ < 2¹²⁸ still hold. Where an auxiliary estimate could overflow for larger S, the corresponding cut is skipped, so that an overflow can never exclude a branch.

### Sums above 480

The version `three` drops the condition t = S−x ≤ x. Even when t is larger than x, both actual 5-sets are kept in the enumeration. 5-sets with an element larger than x can give extra products; the actual maximum of every line is checked when the grid is assembled. As soon as two or three admissible diagonals remain in a node, from depth 2 on, the union of the compatibility masks over all disjoint pairs is built, and every subsequent line must belong to this union. The separate block check for a pair still applies.

In `pivot2`, at every step all numbers that already lie in a chosen row but not yet in a chosen column, and vice versa, are determined, and the search branches on the candidates through such a number. `packed` stores every possible line in a 64-bit word with ten bits per number and unpacks it before calling the pivot2 solver; for S ≤ 550 six fields take 60 bits.

## Controls

* `test.log` in every folder: 360 random arrangements with distracting lines, in which the values play the role of labels, are reconstructed correctly.
* The second part of `test.log` is a control on a known near-miss with 27 of the 28 conditions, the square with S = 632 found by K. Boonsiriseth, C.J. Quines and S. Raphael in 2023 (shown on multimagie.com; entry no. 15311 of the public catalogue of [JorisT78](https://jorist78.github.io/addmult-6x6-results/)): in a test copy of the solver the block formulas are corrected by the actual defect 144 of the sum of the anti-diagonal, and all 922 ways of choosing at least one row and one column with six lines in total, in both orders of the diagonals, must pass; the last part reconstructs the grid from its 14 lines. The working versions contain no such correction. The input file of this control is not included in the repository.
* [audit](audit): an independent check of the generator. It builds all 5-sets recursively, without cuts by prime factors, and checks the required products on the full values. For all sums 446–585 the lists of candidate products coincide with those of the solver, including multiplicities (`log` for 446–480, then `log520`, `log540`, `log550`, `log570`, `log585`). This checks the stage that builds the candidates (S,P), not the arrangement search.

## Reproduction

In the folder of a version, on Linux with GCC and AVX-512 including VPOPCNTDQ and VL:

    g++ -std=c++20 -O3 -march=native -fno-strict-aliasing sum.cpp -o wide
    ./wide 500 500 240 0 >sol500 2>log500

The arguments are the lower and the upper sum inclusive, the lower bound of the maximal entry and the lower bound of the product. Keep assert enabled. `rare`, `eight` and `adapt` also have `build.sh` with profile-guided optimisation; it runs a partial training sample before and after and requires the counters to coincide. A sum counts only if the program exited normally and printed its complete line `S=`.
