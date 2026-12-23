# Two prime divisors

For a square of order 6 with 36 distinct positive integers, let S and P be the common sum and product on the 14 lines. When P has at most two prime divisors, the following necessary conditions are obtained.

* P has exactly two prime divisors.
* **P > 10¹⁸ and S > 50 000**, by two finite searches.
* If P = pᴬqᴮ with p < q, then A ≥ 7 and B ≥ 4. Moreover, A ≥ 8 outside the case (2,3), and B ≥ 5 for p > 2. These restrictions need no upper bound on P.

All of this remains true after the 36 numbers are divided by their common GCD. Hence both numerical bounds also apply to a primitive square. The proof does not use the Ripatti sets. It does not exclude solutions outside the regions checked.

A supplementary bound on the largest cell for P ≤ 10¹⁸, which is not used in the proof below, is given in [BOUND.md](BOUND.md) with the script `second.py`.

## Reproduction

On Linux with g++, GMP, the header gmpxx.h and Python 3, run `sh run.sh`. The two calls of the program `anchor.cpp` are expected to give empty standard output. Cumulative counters are written to `results18.log` and `results50k.log` as the prime pairs are processed. The script `control.py` independently checks the numerical bounds, the lists of prime pairs, the numbers of product variants enumerated and the control counters from the logs. It does not duplicate the enumeration of 5-sets and intersections. The script `small.py` belongs to the separate proof at the end.

|Region|Prime pairs|Variants p,q,A,B|Pairs P,S with six maxima|After the row and column check|After the diagonal check|After choosing a row and columns|
|---|---:|---:|---:|---:|---:|---:|
|P ≤ 10¹⁸|13|4 614|3 304 963|1 253|1 068|0|
|P > 10¹⁸, S ≤ 50 000|273|44 555|1 447 758|861|745|0|

The product variants in the table include zero exponents. The last two lines of the logs record the index of the last pair with the counters and a summary of the run. Every candidate accepted after the filters would be printed for subsequent checking. In neither region was a check of complete squares needed.

## Coverage of the search

If P equals 1 or a power of a single prime p, then all the numbers are distinct powers of p, possibly including 1. The representation of the sum in base p uniquely determines the set of six distinct summands. Two rows with the same sum would require repeated numbers.

With two primes p < q every number has the form pⁱqʲ. The product of the 36 smallest such numbers does not exceed P⁶. To find the first 36 it suffices to take 0 ≤ i,j ≤ 35. The left-hand product does not decrease when either prime increases. This gives a finite list of pairs, because in the second run we also have P ≤ ⌊50 000⁶/6⁶⌋ by the inequality between the arithmetic and the geometric mean. The largest second primes are 37 for p=2 and 7 for p=3 in the first run, and in the second run they are 1669, 37, 7 for p=2,3,5 respectively. The next primes no longer pass. The loop bounds in the C++ code are certainly sufficient, which `control.py` checks independently.

The product of the 36 smallest numbers of the form 2ⁱ3ʲ exceeds 37 916 487 141⁶. A stronger initial bound P ≥ 46 438 023 168 is obtained from the sums of the weights hi+kj over all cells. The sum of the 36 smallest weights does not exceed 6(hA+kB). It suffices to try 1 ≤ h,k ≤ 10 and 0 ≤ A,B ≤ 36, since larger exponents give P ≥ 2³⁷. The C++ code uses the weaker bound from the product.

From every row single out the maximum, which is larger than S/6. The product of the remaining 30 numbers is at least the product of the 30 smallest numbers of the form 2ⁱ3ʲ, which exceeds D⁶ for D = 76 000 000. Therefore S < 6P/D. These comparisons are carried out over the integers.

## Obtaining the lines

1. Let x be the maximum of any of the 14 lines. After x is removed, a 5-set T with product Q = P/x and sum t = S−x remains. Another line crossing the first one exactly in x gives a 5-set T′ disjoint from T with the same t and Q. For a row one can take a column, for a column or a diagonal a row. The numbers of T are smaller than x, while the numbers of T′ may be larger than x, but each is smaller than t < 5x.
2. For all P and divisors x an upper bound X of the possible x for the given Q is computed. Necessarily x⁵ > Q and x ≤ 6P/D. Under the sum restriction L also (L−x)⁵ > 5⁵Q. Hence for Q it suffices to enumerate only the 5-sets with all elements ≤ 5X and with the general restrictions on every cell. Under the restriction L their sum is smaller than L.
3. The routine `five` builds every such 5-set in decreasing order. At a step with k remaining elements and product R, a divisor v with vᵏ > R and a strict upper bound from the previous element is chosen. After the next-to-last choice the last divisor is unique. For every t, the 5-sets T with maximum below X that have at least one disjoint 5-set T′ in the full group are kept.
4. For every P and divisor x, all stored 5-sets with maximum below x from the group Q = P/x are substituted. Grouping by S = x+t gives the list of possible lines. The rows have six different maxima, which immediately cuts off some of the groups. For given x and S, Q and t are unique, so the number of indices in `aux` for S equals the number of distinct maxima.

## Compatibility of the 14 lines

Every cell occurs in at least two lines, and the 12 distinct cells of the diagonals in three. Groups that lack these counts or contain fewer than 14 lines are discarded. Lines with a number occurring only once are removed.

In `viable` the set of possible rows and columns is reduced until it stabilises. Every such line needs five other lines disjoint from it and, for each of its six numbers, at least one line crossing it exactly in that number. The actual 12 rows and columns survive every step. For every cell of a possible diagonal, two different lines of this set crossing the diagonal only in that cell are required. At least two possible diagonals are necessary.

Finally, the one of the 12 actual rows and columns with the smallest index can be regarded as a row after transposition. We enumerate it together with six pairwise disjoint columns of larger index, each through its own number of this row. At every step at least five other possible rows of larger index must remain that are disjoint from the first one and cross every chosen column in exactly one number. Two possible diagonals crossing the first row and every chosen column in one number are also needed. Already these necessary conditions fail for every group.

The largest group size is 100 in the first search and 111 in the second. The mask limit 128 is not reached. If it were exceeded, the program would print the group as a candidate. The counter `overflow` equals zero. By the bounds above, the cell values and sums fit into 64 bits, and the products up to ⌊50 000⁶/6⁶⌋ and the necessary multiples fit into 128 bits. Powers are checked with a cut-off before any overflow. GMP is used for the 36 initial numbers.

## Exponents without an upper bound on the product

First divide the numbers by their common GCD. The product still has two prime divisors, because the case of a single prime is impossible. The exponents of the new product do not exceed the original ones.

In no cell does the exponent of a given prime equal its full exponent in P. Otherwise, removing this cell from its row and its column would give two disjoint 5-sets of different powers of the second prime with equal sums. This is impossible by uniqueness of the representation.

Moreover, the exponent of the smaller prime p in a cell does not reach A−1. Otherwise, after the cell is removed, both 5-sets consist of four different powers of q and a number pqʲ. For q > p+1 there is no carry and the representation in base q determines both parts uniquely. For (p,q) = (2,3) a carry is possible only if 3ʲ stands next to 2·3ʲ in the sum. Then this pair is replaced by 3ʲ⁺¹ with no further carry. Of the four original powers at least three positions keep non-zero digits. The second 5-set can contain none of these three original powers, and it can contribute only one additional position by means of 2·3ᵏ with a possible carry. Equality is excluded.

Consider the cells not divisible by one of the primes, r. They exist after the normalisation. If r ∤ S there are at least six of them, one in every row. If r | S there are at least two of them in every occupied row and every occupied column. Hence there are at least four of them, and exactly five are impossible, because then at most two rows and two columns are occupied.

For r = p these cells are powers of q with exponents from 0 to B−1. Hence B ≥ 4. For B = 4 they form a 2×2 rectangle. The neighbours of q³ in its row and its column must be 1 and q, otherwise the sum of the exponents exceeds 4. Then 1+q³ ≡ q+q³ ≡ 0 (mod p), whence q ≡ 1 and p = 2.

For r = q we get powers of p with exponents 0,…,A−2. Already A ≥ 5. Let A ≤ 7; then there are at most six such cells. If q ∤ S, there are exactly six, with exponents 0,…,5, one in every row. All of them have the same residue modulo q, which is impossible for 1 and p.

If q | S the following shapes are possible.

* Four cells form a rectangle. In every pair of neighbours the residues are opposite. For d equal to the order of p modulo q, the exponents of neighbours differ by d/2 modulo d. All four distinct exponents therefore lie in one class modulo d/2, and their range is at least 3d/2 and at most 5. Consequently d = 2, so q divides p+1 and (p,q) = (2,3).
* Six cells with exponents 0,…,5 lie two in each of three rows and three columns, or form a 2×3 rectangle, possibly transposed. The rectangle is excluded because 0+…+5 = 15 > 2A. In the 3×3 case the cells form a cycle of length six in the bipartite graph of rows and columns. The residues along the cycle alternate in sign. In particular, p and 1 are equal up to sign modulo q, and again (p,q) = (2,3).

It remains to exclude A = 5,6 for p = 2, q = 3. Then there is a rectangle of four powers of 2, and the exponents of neighbours have opposite parity. The exponent 4 is impossible, because its neighbours would be 1 and 3, and 4+3 > 6. Hence the four numbers are 1,2,4,8. After a transposition, the row through 8 contains 4 and the column through 8 contains 1.

### A finite search with carries in base 3

Remove 8 from the row and the column. Two disjoint 5-sets with equal sums and products remain. On each side the sum of the exponents of 2 equals R = A−3. At digit b the script `small.py` enumerates a vector c of R+1 digits. The value cᵢ says whether 2ⁱ3ᵇ enters the row with a plus sign, the column with a minus sign, or is absent. For b = 0 there is only +4−1. At every step the carry plus Σ cᵢ2ⁱ must be a multiple of 3, and the next carry is obtained by dividing by 3. The restrictions on the number of cells and on the sum of the exponents of 2 in each 5-set are taken into account.

An empty digit with zero incoming carry is temporarily skipped. The words obtained are finite, because there are at most ten non-empty digits, and along a chain of empty digits a non-zero carry is divided by 3. At the end a zero carry is required. Then the equality of the sums of the exponents of 3 is taken into account. Let Δ be the difference of these sums for the compressed word. Every insertion of a gap before a digit with zero carry adds to Δ the signed number of all subsequent cells, including that digit itself. If Δ ≠ 0 and no insertion changes it in the required direction, the word is impossible.

For A = 5 no word is obtained. For A = 6, of the eight words one remains, with Δ = 0 and places for gaps before digits 2 and 5 with increments +1 and −1. Hence the gaps have the same length d−2, where d ≥ 2. Putting x = 3ᵈ and y = 3x², we read off the complete lines

* row 8, 4, x, 2x, 9x, 3y,
* column 8, 1, 3, 12x, y, 2y.

Hence S = 12+12x+9x² and B = 5d+4. Consider the line through 4 and 2. The other four numbers must add up to 6+12x+9x². If they are written as 2ᵃ3ᵇ, the sums of the exponents are 3 and 5d+4 respectively. All b ≥ 1. For d = 2,3 the script checks all quadruples with b ≤ 2d+2, since every summand is smaller than 3²ᵈ⁺³.

Let d ≥ 4. Order b₁ ≤ b₂ ≤ b₃ ≤ b₄ ≤ 2d+2. Modulo 9 we have b₁ = 1, and from the sum of the exponents b₂ ≥ d−1. Hence the first number is at most 24 and is congruent to 6 modulo 27. It equals 6. The remaining sum 12x+9x² has exponent of 3 exactly d+1, whence b₂ ≤ d+1 and b₃ ≥ 2d. The two largest summands are multiples of x², and the second summand is at most 4·3ᵈ⁺¹ = 12x < x². Hence it equals 12x, which already occurs in the column through 8. This contradiction completes the proof.
