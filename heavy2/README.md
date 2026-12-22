# Two entries with three prime factors

Let Ω(n) be the number of prime factors counted with multiplicity and k=ω(P) the number of distinct prime divisors of the common product P. The following conditions are considered here:

* Ω(P)=11 and k ≥ 9,
* exactly two cells T and U have Ω=3,
* all other cells have Ω ≤ 2.

A scheme fixes the sets of prime factors of every cell without the values of the primes themselves. First all schemes satisfying the conditions on the products and on distinctness are built. Then the equalities of the sums are checked without any restriction on the sizes of the primes. No catalogue of known near-magic squares is needed.

|k|Multiplicities|Schemes without 1|Schemes with 1|Schemes in total|
|---|---|---:|---:|---:|
|9|two exponents 2 and seven 1|129|143|272|
|10|one exponent 2 and nine 1|373|244|617|
|11|eleven 1|84|29|113|
|Total||586|416|1 002|

Renamings of primes of the same multiplicity and the 192 symmetries of the board are identified here. In the files `g9`, `g10`, `g11` the number k is followed by 36 words with the labels of the primes, by rows. The labels 0 to 9 and A denote the primes, and an underscore denotes the number 1. The repeated labels are the last ones by number.

## Conditions on the arrangements

Every prime with exponent a in P has 6a occurrences in the square. Outside the two triples only the prime itself, k−1 pairs with another prime and the square of the prime are possible. This is at most k+2 occurrences. For a ≥ 3 we have k ≤ 9, so on the whole board at most 9+2+6=17 occurrences are possible instead of at least 18. Hence the exponents are 1 or 2. For k=9 each of the two repeated primes must occur in at least one triple, since only 11 occurrences are possible outside them.

On every line with t triples and z cells equal to 1 there are exactly 1+t−2z prime cells. In particular, if the square contains the number 1, its row and its column contain at least one triple each. These are different triples. The number 1 then stands at the intersection of the row of T and the column of U, or vice versa. In total there are eight prime cells without the number 1 and six with it.

A symbol that occurs once on every line is placed along a permutation mask with one position on each diagonal. There are 96 such masks. For every pair of masks there is at most one common cell outside T and U, since otherwise a pair of primes is repeated. Three masks can meet only in T and U.

`setup.py` lists the symmetries: the simultaneous permutations of rows and columns that commute with the reversal of the order, the transposition and the mirror reflection of the columns, 192 transformations in total. With their help the 630 pairs of positions of T and U reduce to 14 classes. For every class the possible positions of the number 1, or its absence, and the set L of the cells with one prime are enumerated in addition. In every row the required number of positions is chosen at once, and the possibility of meeting the requirements of the columns and diagonals is checked at the same time. Among the arrangements obtained, representatives are kept under the symmetries that preserve the pair T,U. This gives 189 variants.

## Generators

### For k=11

`cover.cpp` builds the 11 masks at once, without fixing the number 1 and L beforehand. Three masks are required for each of the positions T,U. Outside these positions the numbers of masks do not exceed two. If a mask already chosen has j cells outside T,U in which there is no second symbol yet, at least j−1 of them must receive a second symbol. Otherwise the prime would be repeated as the value of a cell. These additional symbols must be distinct. If j−1 equals the number of places left for masks, every future mask must cover one of these j positions. If more than one position is already inaccessible to every admissible mask, the branch is excluded. Besides, at most five symbols may have no separate prime cell at all.

At every step a set of admissible masks is chosen from which a solution is obliged to take at least one. These are the masks through an incompletely filled triple, or, for j ≥ 2, the masks through one of the j positions, or the whole set of admissible masks. On passing to the next variant the previous variants of this set are removed. Therefore the branch with the first mask of the continuation sought is preserved. At the end the program checks directly that the sets of the triples are different, that there are no repeated prime cells and that there is at most one number 1. 20 928 schemes are found before symmetries and 113 after.

### For k=9,10

Let s=11−k be the number of primes with exponent two. `repeat.cpp` builds the 11−2s masks of the primes with exponent one in increasing order of their numbers. Each of the 189 variants of the position of the triples, of the number 1 and of L is used. A mask cannot occupy the cell of the number 1 and must meet L at most once. On L the masks do not meet. Every triple contains at most three masks. For s=1 every triple needs at least one mask, since the repeated symbol has multiplicity two only. For s=2 the two triples together admit at most four occurrences of masks, because both repeated symbols are obligatory.

In the remaining positions of pairs and of L the following pruning rules are used.

1. If L still has V empty places, future masks will take at least max(0,V−s) of them.
2. Suppose the pair positions contain j cells with one and the same single symbol that has not received a partner yet. At most s of them can receive a repeated symbol. At least max(0,j−s) different new masks are necessary. The sum of these lower bounds over the chosen symbols gives the minimum of new occurrences in pair positions that are already partially occupied.
3. Of the completely empty pair positions only s(s+1)/2 can do without further covering by masks, since otherwise a pair of two repeated symbols is repeated. For covering the others at most six positions per future mask are available, minus the occurrences already required by the first two items.

The masks are completed in `fill.py`. For s=1 all missing symbols are uniquely determined. For s=2, in a cell with d missing factors the first repeated symbol may appear from max(0,d−2) to min(2,d) times. In a group of cells with the same set already chosen and the same d these numbers must be different. It is checked that exactly two occurrences of the first repeated symbol can be reached on every line. Exactly two occurrences of the second one then follow automatically. Of the two variants related by swapping the repeated symbols, the lexicographically smaller one suffices. They cannot coincide, otherwise all occurrences of these primes outside the triples would represent one and the same pair and a cell would be repeated.

Every scheme is checked on all 14 multisets and all 36 cells. Before the remaining symmetries are removed there are 292 schemes for k=9 and 674 for k=10. The symmetry key consists of the sorted masks of the single symbols and the sorted full exponent vectors of the repeated symbols. It is compared over the transformations of the board that preserve the positions of T,U as a set, the position of the number 1 and L.

## Comparison of two lines for every order of the primes

Introduce yᵢ=pᵢ−1>0. In the sum of a line expand every cell as a product of brackets 1+yᵢ, taking repeated symbols with their multiplicities. The terms of degree zero and one are the same on all lines. What remains is the quadratic part from all pairs of factor positions over the cells. In addition every triple on the line contributes Y, the product of its three y.

For a given strict decreasing order of the y take the differences d of neighbours, including the difference between the last value and zero. All d are strictly positive, and every y is the sum of the corresponding tail of the d. For a given line let H(A) be the number of unordered pairs of positions inside one cell with both labels in the initial segment A of this order. Repeated labels are counted as separate positions. For nested initial segments A ⊆ B the coefficient at the corresponding two differences d, if the segments are different, equals

    H(A) + H(B) − H(B ∖ A).

For A=B this is twice the coefficient, which does not matter for the sign of the comparison.

For every prefix A let W(A) be the number of occurrences of the symbols of A in the triples on the given line. If the difference of W for two lines is nonnegative for all prefixes, the difference of the cubic parts is nonnegative too. Indeed, common triples cancel. If triples remain on one line only, it is the first of the two. Otherwise two different triples are compared. The prefix inequalities mean that, in sorted order, each of the three values y of the first triple is at least the corresponding value of the second triple. The first product is then strictly greater than the second. This argument also holds when a prime is repeated in a triple.

Therefore, for every pair of lines, both signs must occur among all the differences of the quadratic coefficients and the differences of W. Otherwise one sum is strictly greater than the other. All differences cannot vanish simultaneously. If the differences of W are zero, the lines contain the same triples. After these are cancelled, at least two ordinary pairs remain on each line. Two different lines have at most one common cell and therefore give different polynomials in the pairwise products. The passage from y to d is invertible.

`order.cpp` carries out this comparison for the 91 pairs of lines. Two 64-bit words store the presence of positive and negative differences for the first 64 comparisons. For a pair of nested segments A ⊆ B the index is given in base three by the sum of the indicator vectors of A and B. The table val contains the signs for this pair, including W for A=B. The table fut also contains the signs possible when B is continued. For A=B continuing both segments is allowed in addition. The table is built in decreasing order of the bit mask of B, uniting the results for all ways of adding one label. In the recursion rec the signs already obtained are united with the possible signs of continuation for all initial segments of the current order. If at least one of the two signs is absent in any comparison, the branch is excluded. For the remaining 27 comparisons complete orders are used.

## Certificates for the remaining orders

The file p with the number k lists the number of a scheme, counted from one, and the order of its labels by decreasing prime. To every line there corresponds a JSON line in the file proof with the same number k. In the quadratic parts the positive differences d are used. For the cubic parts two more positive variables Z₀,Z₁ are introduced. The numbers 0 and 1 of the triples are determined by the order of reading by rows.

If the sorted triples are incomparable coordinatewise, we put Zᵢ²=Yᵢ. If triple i dominates triple j on all initial segments, we put Zᵢ²=Yᵢ−Yⱼ and Zⱼ²=Yⱼ. In both cases the variables are strictly positive and the expression for every Y is quadratic. No other dependence of Z on d is needed in these certificates.

Every vector of a certificate contains 14 integer coefficients for the rows, the columns, the main and the second diagonal, with zero sum. Hence if all 14 sums are equal, the corresponding linear combination of the sums vanishes too. The following formats of certificates are used.

* One vector gives one linear combination. After the variables are substituted, a polynomial of degree 2 is obtained.
* k vectors give the sum of the linear combinations multiplied by d₀,…,dₖ₋₁ respectively. A polynomial of degree 3 is obtained.
* k(k+1)/2+2 vectors give the sum of the linear combinations multiplied by dᵢdⱼ for i ≤ j in lexicographic order, then by Z₀² and Z₁². A polynomial of degree 4 is obtained.
* A record [i,j,A,B] gives a splitting into two cases. For dᵢ ≥ dⱼ we substitute dᵢ=eᵢ+dⱼ in the original sums and then apply the certificate A. In the second branch the roles of i,j are swapped in the same way and B is applied. The new variable e may be zero.

In every certificate all coefficients of the resulting polynomial are nonnegative, and at least one is positive at a monomial in strictly positive variables. In particular, after a splitting this monomial does not contain the possibly zero variable. This contradicts the required vanishing. The check is done on the schemes themselves, in integers. The search for the certificates used linear programming; it does not have to be repeated for the check.

## Results for all three numbers of distinct primes

|k|After pairwise comparisons|Degree 2|Degree 3|Splitting|Degree 4|Full expansion|Bounds on primes|
|---|---:|---:|---:|---:|---:|---:|---:|
|9|1 378|1 273|103|2|0|0|0|
|10|42 735|38 096|4 549|83|7|0|0|
|11|113 292|98 860|14 127|245|50|7|3|

In the format `["full", data]` every term is given by a monomial in d and a vector of 14 coefficients. [The check](fullcheck.py) expands the cubic products completely. In the format `["lower", data]` the [bounds on the primes](primebounds/README.md) by their position in the order are applied. Nonnegative quantities are subtracted from the combination of the equalities. Strict positivity of the result contradicts the equality of the sums.

All orders for all 1 002 schemes are excluded. Together with the [bound on the number of primes](../omega/README.md) and the [necessity of two cells of degree three or more](../heavier/README.md) this gives a general condition for Ω(P)=11. The excess h=Σ max(0,Ω(x)−2) is at least three. By the equality h=2z+f−6, where z indicates the presence of the number 1 and f is the number of prime cells, the board needs at least seven prime cells if the number 1 is present and nine if it is absent.

## Repeated check

Run `sh run.sh` under Linux with g++, Python 3.10 or later and cmp. The script builds the 1002 schemes again and compares them with g9, g10, g11. Then it repeats the selection of the orders and checks every integer certificate for k=9, 10 and 11. Temporary files are created in a temporary directory.

To check the certificates only, `python3 fastcheck.py 9`, `python3 fastcheck.py 10` and `python3 fastcheck.py 11` are enough. The direct certificates of degrees 2 and 3 are expanded by summing coefficients over prefixes. For the splittings and for degree 4 the direct expansion through `check.py` is used. All certificates can be checked by direct expansion by replacing fastcheck.py with check.py. The assert checks must not be disabled.
