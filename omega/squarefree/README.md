# Lower bound on the sum for a squarefree product

**Statement.** If 36 distinct positive integers form a square of order 6 with equal sums S and equal products P over the six rows, the six columns and both diagonals, and P is squarefree, then necessarily S ≥ 1901.

This is a restriction on S. For a squarefree P with exactly eleven prime divisors all sums are excluded [separately](../sf11/README.md). The case of a squarefree P with twelve or more prime divisors and unbounded S remains open.

## Bounds of the enumeration

Let S ≤ L = 1900. Every entry divides P and is given by a subset of its n prime divisors. Over the rows these subsets contain 6n occurrences of primes in total. Among the 36 cells the empty subset is possible once, and there are at most n one-element subsets. Hence 6n ≥ 70−n, that is, n ≥ 10. For n = 10 equality holds and all cells contain at most two primes. Pad every cell with ones up to two factors. Every line now carries ten primes and two ones; such a scheme is excluded by the theorem on pairwise products of the folder `howell`.

For n ≥ 14 the product is at least 43# = 13 082 761 331 670 030. This exceeds B = ⌊L⁶/6⁶⌋ = 1 008 356 502 914 951, whereas P ≤ B by the inequality between the arithmetic and the geometric mean. So n = 11, 12, 13 remain.

Let q be the largest prime divisor of P. There are six different cells qc, one in every row and every column. The different cofactors c are squarefree. At least one of them is not less than 7, since there are only five squarefree positive numbers smaller than 7. Hence q ≤ L/7.

If x is an entry of a line sought, then

    x(L−x)⁵ ≥ 3125P.

For x > L/6 the left-hand side decreases. Hence for 7q > L/6 it is necessary that (L−7q)⁵ ≥ 3125(P/q)/7. In the program the integer quotient (P/q)/7 on the right is taken before the multiplication by 3125, which only weakens the requirement. For a fixed P/q it suffices to check the condition first at the smallest admissible q, since the left-hand side decreases as q grows.

## Partitions of the factors

The function `rec` enumerates in increasing order all prime divisors except the largest and then enumerates increasing q. To check that a continuation is possible, the product of the smallest available primes is taken. The early return is correct, since when the first of them increases the subsequent ones grow as well. For a given set of n−1 primes the table X stores the products over all bit masks, including 1 for the empty set.

The function `solve` enumerates all c with x = qc < L that satisfy the arithmetic-mean bound for the other five cells. The function `gen` splits the primes not contained in x into five subsets. At every step the subset with the largest of the remaining primes is chosen. A subset without primes can only be the last one. This gives all unordered partitions without repetitions. With k cells left at least k−1 primes are needed. For the remaining product R and the allowed sum T it is necessary that Tᵏ ≥ kᵏ R. If the partitions for a given c have already been computed at a smaller q, they can also be used at a larger q with the restriction L−qc on the sum. The last cell is stored as the mask of c with an additional top bit for q.

Through any cell qc there pass a row and a column, which leave different 5-sets with the same sum t = S−qc. For every c only those t are counted that occur at least twice. A possible S must appear for at least six different c. The pruning `best+j+1<6` uses an upper bound on the number of c after j+1 more candidates are processed. For the sums that pass this check, **all** admissible lines are included in the further list, even when there is a single 5-set for a particular c.

## Compatibility of the lines

The code of `verify`, `viable`, `big`, `star`, `starL` uses the intersection check of the program for two prime divisors. The absolute values of the cells are replaced by their bit masks. For one P this is a one-to-one correspondence.

1. 14 different lines are necessary. There must be at least 36 cells with at least two occurrences and at least 12 with three occurrences, since the diagonals do not meet. A line with a cell that occurs once can be removed.
2. Initially all remaining lines are regarded as candidates for rows or columns. From this list we successively remove the lines that lack five lines disjoint from them, or for which some cell has no line meeting the given one exactly in this cell. The true 12 rows and columns survive at every step, since they confirm each other.
3. The diagonals are checked among all lines after step 1. For every cell of a diagonal there must exist at least two lines of step 2 that meet the diagonal only in this cell.
4. We enumerate the row with the smallest index among the 12 true rows and columns, transposing the square in thought if necessary. Then the five other rows and the six columns have larger indices. The recursion enumerates all sets of six pairwise disjoint columns with the required intersection points. Every chosen column must meet each of the five other rows and each of the two diagonals in exactly one point. The lists of possible rows and diagonals shrink at every choice. For a true square these lists would always contain at least five and two lines respectively. Depth six was never reached.

For lists of up to 64, 128 and 1024 lines different implementations of the same bit sets are used. A longer list would mean an unresolved case and would be printed. The maximal actual length after step 1 is 340.

## Reproduction

Under Linux with g++ and libstdc++ run `bash run.sh`. This version uses the method `_Find_first` of libstdc++. The search is run for L = 1900 and takes about 13 CPU seconds on the original machine. The script checks that there are no unresolved cases and compares the log with the reference `log1900`, ignoring only the CPU time.

| n | Sets with six possible c before the check of coinciding sums | Pairs (P,S) with six suitable c by coincidences | Passed step 2 |
|---|---:|---:|---:|
| 11 | 1 549 034 | 2 732 017 | 1 844 |
| 12 | 88 296 | 353 605 | 12 399 |
| 13 | 64 | 290 | 0 |
| Total | 1 637 394 | 3 085 912 | 14 243 |

In the log, `support` and `left` are given separately for every n, while `built`, `tuples`, `good`, `doubles`, `active`, `overflow` and the last `max` are accumulated over all n already processed. The number of `overflow` events is zero. The output file `f1900` is empty.

All comparisons are in integers. For the power L⁶ and the fifth power of a sum a 128-bit unsigned type is used. In the right-hand sides of the inequalities of `admit` the product R does not exceed B/31, so 3125R < 1.02·10¹⁷ fits into a signed 64-bit type. A mask does not exceed 8191. The maximal values of the counters `stamp` and `epoch` are 1 637 394 and 818 792 respectively.
