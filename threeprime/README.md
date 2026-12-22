# Exactly three prime divisors of the product, S ≤ 1200

The whole range 1 ≤ S ≤ 1200 is considered, with no external lower bound on the maximal cell and no restriction on the size of P other than what follows from S. In all three excluded Ripatti sets the product has at least five prime divisors. Multiplying the numbers of a set by a positive integer preserves these primes.

## Completeness of the list of values

For every prime divisor r of P, the six rows need six distinct multiples of r. The largest of them is at least 6r. The other five distinct positive numbers of the same row add up to at least 15, hence 6r+15 ≤ S. Therefore r ≤ 197. In addition, every cell is at most 1185. By the inequality between the arithmetic and the geometric mean, P ≤ 200⁶ = 64 000 000 000 000.

All triples of primes p < q < r ≤ 197 are enumerated. For every triple the function build looks at every integer from 1 to 1185 inclusive. All powers of each of the three primes are removed from the number in turn. If the remainder equals one, the value and its three exponents enter the list. Zero exponents are allowed in any number, and so is the number 1. If the list does not contain 36 numbers, or if the sum of the 36 smallest exceeds 7200, the triple is excluded. 51 triples remain. The longest list belongs to (2,3,5) and contains 90 values.

## Exact encoding of the lines

Let B = 200⁶. For each of the three primes u we take the base b(u) = 1+floor(log_u B), computed by integer multiplications. In the table, the codes of a number x = p^a q^b r^c and of a 6-set with sum S and product P = p^A q^B₁ r^C have the form

    code(x) = x + 1201·(a + b(p)·(b + b(q)·c)),
    code(line) = S + 1201·(A + b(p)·(B₁ + b(q)·C)).

Adding the codes of six cells gives the code of the line without carries, since S < 1201, P ≤ 200⁶ and the largest exponents are smaller than the corresponding bases. The extreme bases are 46, 29 and 20. The table size is at most 1201·46·29·20 = 32 042 680 elements. The codes fit into an int. All products of the cells of a 6-set fit into uint64_t.

run.cpp enumerates the strictly increasing 6-sets from the list. The outer loop fixes the largest number y. The other five values are chosen among the smaller ones, and the condition that the sum does not exceed 1200 is checked with y taken into account. If the lower estimate in which all missing numbers are replaced by the last chosen one has already reached 1200, no continuation is possible because of the strict increase. In the last loop equality to the sum 1200 is allowed. Thus every 6-set of a given triple is enumerated once per pass. 6-sets whose product has one or two prime divisors may occur for different triples, but they fail the check of three positive exponents. For three prime divisors the triple is unique.

The first pass counts the lines by code. The condition of at least 14 different lines is necessary, since two geometric lines cannot contain the same six distinct numbers. The product must have at least 36 divisors. There must also be 36 divisors not exceeding 1185, and 6S must lie between the sums of the 36 smallest and the 36 largest such divisors. The same test is applied separately to the exponents of each prime, whose sum over the square must equal six times the exponent in P.

In the second pass the lists of suitable lines are filled in batches of 16 000 000 lines. If necessary, the enumeration of 6-sets is repeated for the next batch. The cell indices take 7 bits each, so a whole 6-set fits into 42 bits. The enumeration order keeps the lines sorted by maximum.

## Reduction of the list and the complete search

Every chosen number must occur at least in a row and in a column. Each of the 12 diagonal numbers additionally occurs in a diagonal. Every chosen line contains at least two diagonal numbers, since the diagonals of order 6 do not intersect. While changes are possible, lines with a number of multiplicity below two, or with fewer than two numbers of multiplicity at least three, are removed. By induction, no line of a solution is lost in the process.

For the remaining numbers, prefixes in increasing order are examined. A prefix containing the whole square must contain at least 36 different numbers, 12 of them of multiplicity at least three. The sum of the 36 largest is at least 6S. Every prime divisor must have at least six multiples, and the sum of its exponents must be at least six times its exponent in P. The first sufficiently long prefix gives a lower bound M for the maximum of the square. It is additionally checked that the sum of min(2, number of lines with the given maximum) over all maxima is at least 12. Indeed, one value can be the maximum of at most one row and one column.

In solve.hpp, for every possible global maximum x two lines meeting only in x are considered, with the orientation fixed up to transposition. The other five cells of the first line must lie on crossing lines with a strictly smaller maximum that are disjoint from the second line. The same is necessary for the second line. The existence of these continuations is checked. If for some value there are at most two crossing lines, the narrow version of the bit masks explicitly checks whether both are incompatible with the second line. The additional cuts can only remove pairs that have no continuation.

The search then grows families of six pairwise disjoint rows and six pairwise disjoint columns with a single intersection of every row with every column. The branching picks a cell not yet covered crosswise with the smallest number of options and tries all of them. After every choice at least two disjoint diagonals must remain that cross all assigned rows and columns in one cell each. For every possible pair of diagonals in a complete grid, the two permutations they define must differ by an involution without fixed points. This is exactly what admits an order of rows and columns that turns them into the two diagonals of an ordinary 6×6 square.

When six rows and columns in total have been assigned, blocks.hpp is applied. The sum of the cells not yet covered equals the sum of the cells in the intersection of the assigned rows with the assigned columns, since the sum of all 36 cells is 6S. The products coincide likewise. The known diagonal values can be subtracted from the cells not yet covered. Divisibility and the necessary conditions for the existence of the remaining values are checked.

For two symmetric rows and two symmetric columns the four corners form a block of diagonal cells. On the complementary 4×4 part there remain eight diagonal and eight other cells. The sum over the complement equals 2S plus the sum of the four corners. The sum of the other diagonal values equals 2S minus the sum of the corners. Therefore the sum of the eight off-diagonal cells of the complement is twice the sum of the corners. Similarly, their product equals the square of the product of the corners. In blocks.hpp the already known off-diagonal values are subtracted from, or divided out of, these quantities. What is required is an integer product, the minimal sum of distinct positive integers, the parity condition when the product is odd, and the inequality between the arithmetic and the geometric mean. With two unknowns the discriminant is checked. The main products contain at most nine factors up to 1185 and therefore fit into 128 bits. If an auxiliary estimate overflows, the corresponding cut is skipped.

## Control

audit.cpp enumerates the 6-sets in a different order, from the smallest element to the largest. In each case it directly multiplies and adds the six numbers and checks exact equality with the values recovered from the summed code. It also checks that the 16-bit counter does not saturate. The logs audit.log and stats.log agree in the number of values, the number of 6-sets and the candidate summary for each of the 51 triples.

## Reproduction

g++ with C++20 and a processor supporting the AVX-512 instructions used, including the vector population count, are required. The assert statements must stay enabled.

    bash build.sh
    ./audit 2>audit.log
    ./runner 1 51 0 2>stats.log
    ./runner 3 51 2 >sol3 2>log3
    ./runner 2 2 2 >sol2 2>log2
    ./runner 1 1 2 >sol1 2>log1
    python3 check.py

The first two arguments of runner are the inclusive indices of the admissible triples in lexicographic order, from 1 to 51. Mode 0 only counts the candidates. Mode 1 prints one line P S number_of_lines M per candidate. Mode 2 calls the complete search. With a single triple, two further integer arguments first last can be given for a subrange of job indices from first inclusive to last exclusive, numbered from zero. One job is a pair (P,S) before the sift procedure. The records progress and batch give the number of jobs already processed in a run over the whole triple. To resume, use the index they show as first and the number of jobs as last. Nothing else is needed, because the counting of the lists is reproducible and does not depend on the order in which earlier jobs were solved.

Before the first filter by product, both orders gave 396 521 447 6-sets over all the triples considered. The restrictions on the number of divisors and on the presence of at least 14 lines left 19 312 products, 5 215 813 pairs (P,S) and 256 900 089 lines. The maximum for one pair is 746. After the check of the 36 divisors and their exponents, 4 199 879 jobs remained. After sift, 1 424 401 pairs and 153 868 491 lines remained.

## Limits of the actual run

A common run was used for the triples 3 to 51; its log is log3. It contains 11 triples for which the list of jobs is empty from the start. A separate run with the log log2 was made for (2,3,7). The triple (2,3,5) has the most candidates. The first process had a CPU time limit and stopped after the mark 703 019 in log1. The accepted part corresponds to the indices [0,703019). The remaining half-open interval was run separately, with output in log1_part1. To reproduce with the same two parts instead of the single run ./runner 1 1 2 one can use

    ./runner 1 1 2 0 703019 >prefix.out 2>prefix.log
    ./runner 1 1 2 703019 1070525 >suffix.out 2>suffix.log

The summary counters Ps, tuples, pairs, lines, p1, l1 refer to the first pass over the whole triple and therefore are not added up between the two parts of one triple. The number of candidates after sift for the whole region was obtained by a separate single pass in mode 0. The numbering of the first two triples is confirmed by the logs. The stored version of run.cpp differs from the one of the initial run in the clearing of the indices when whole batches are skipped in the first,last mode. In the first run the whole range was processed and no batches were skipped. The fix was made before the first,last mode was used.

## Conclusion

In the whole region 1 ≤ S ≤ 1200, with exactly three distinct prime divisors of P, no square was found. All 51 triples were processed. In the complete search after the preliminary cuts, 557 016 pairs (P,S) belonged to (2,3,5), another 303 302 to (2,3,7), and the remaining 564 083 to all the other triples. In all four files sol1, sol1_part1, sol2 and sol3 the output is empty. proof.log records the cross-check of the catalogues and ranges. The result is limited to this region and does not settle the problem for arbitrary products.
