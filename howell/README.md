# Pairwise products and deformations of degree two

**Theorem.** Suppose every cell of a 6×6 square contains the product of two real numbers. Assume that on each of the 14 lines the six pairs together contain one and the same multiset of 12 factors. The factorisation of a cell is the same whether the cell is regarded as part of its row, its column or a diagonal. If all line sums are equal, the square has repeated values.

Coinciding factors, zero factors and negative factors are allowed here. The factors are not required to split into two Latin squares. The equality of the 14 products follows from the condition on the multiset. The converse does not hold in general, so even over the integers this result does not settle problem 6a completely.

**Corollary.** The required square cannot be obtained from a constant nonzero table if the entries depend polynomially on one common parameter with degree at most two and the products of all 14 lines coincide identically. It is enough to require the equality of the sums at one end point, at which all 36 values must be distinct.

Indeed, move the initial value of the parameter to zero and divide all polynomials by the common initial constant. If the polynomial of a cell is irreducible over the reals and has degree two, it divides the product of every row. Then every row contains a polynomial of degree two that is a multiple of it, and this polynomial coincides with the original one because of the normalisation at zero. This gives a repetition. Otherwise all polynomials can be written as (1+at)(1+bt), with a or b equal to zero where necessary. Unique factorisation in t gives the same multiset of nonzero slopes on every line, and the number of zero slopes is determined by the complement to 12. After the final value of the parameter is substituted, the theorem applies. A common denominator that does not vanish at the initial and the final point is also allowed, provided that the degrees do not exceed two after it is removed.

## Classification of the schemes

Assume that the 36 values are distinct. Then the unordered pairs of numbers in the cells are all distinct as well. Suppose the common multiset has n different numbers and one of them has multiplicity m. Over the six rows it occurs 6m times. At most n−1 pairs with other numbers are possible, and one pair with itself, which gives two more occurrences. Thus 6m ≤ n+1.

If m ≥ 2, we have n ≤ 11, hence m=2 and n=11. The doubled factor is paired with itself and with all the other ten. In the remaining cases there are 12 different numbers, each occurring once on every line. In the latter case the problem gives a Howell design H(6,12) in which the diagonals are perfect matchings on the 12 symbols as well.

A single symbol occupies one cell in every row, column and diagonal. There are 96 such masks. Any two masks meet in at most one cell. A cell lies in at most two masks. `designs.py` enumerates both possibilities.

* For 12 masks every cell is covered twice. The procedure `rec` chooses a cell that is not yet fully covered and has the fewest variants left, and branches over the masks containing it. When the next variant is chosen, the previous variants for the same cell are forbidden. This keeps the branch with the first of the new symbols chosen for the cell.
* For ten single masks one cell is not covered. Every mask has exactly one cell that is not covered by another mask. The other cells are covered twice. The procedure `run` chooses the masks in increasing order of index, checking that for each chosen mask all its cells but one can still be covered.

The admissible symmetries are the simultaneous permutations of rows and columns that commute with the reversal of the order, the transposition and the reflection of the columns. This gives 192 transformations in total. They are transitive on the 96 masks, which is checked by the program. Therefore we may require that mask number zero is present and then take all images of the schemes found.

64 schemes are obtained for 12 masks and 192 for ten. For each of the latter the program establishes that it is contained in one of the schemes with 12 masks. Assigning the value of the doubled factor to the two added symbols gives back the original arrangement. So it suffices to check the schemes on 12 symbols with values that may be equal. They form four symmetry classes.

## Order of the values and comparison of two lines

Fix a class and arrange the values of the 12 symbols in nondecreasing order x₀,…,x₁₁. Let dᵢ = xᵢ₊₁ − xᵢ for 0 ≤ i ≤ 10. Every line has a symmetric 12×12 permutation matrix M which swaps the two ends of every pair of this line. Twice the sum of the line equals xᵀ M x. Let Bᵢⱼ be the number of ones of M in the rectangle of rows 0,…,i and columns 0,…,j. Then for two lines A and C

    2(sum of A − sum of C) = Σᵢⱼ (Bᴬᵢⱼ − Bᶜᵢⱼ) dᵢ dⱼ.

This follows from xₖ = x₁₁ − Σᵢ≥ₖ dᵢ. All terms with x₁₁ vanish because every symbol occurs once on every line.

If the matrix of the differences of B has one weak sign, equality of the sums implies equality of the two matrices B at all pairs of boundaries at which dᵢ and dⱼ are positive. These are the ends of the groups of equal values. At the last boundary 11 the rectangle sums coincide too, since M is a permutation matrix. Taking differences of neighbouring rectangle sums after merging equal values, we get equal numbers of oriented pairs of any two values on the two lines. Hence the sets of six products coincide too. But two different lines have at most one cell in common, which is impossible with 36 distinct values. This argument covers weak orders without assuming that all factors are different.

In `order.cpp` the orders are enumerated up to the renamings of the symbols that preserve the scheme and up to the reversal of the whole order. Reversal changes neither comparability nor the possibility of equal sums. For example, all numbers can be replaced by their negatives, which preserves every product. For the renamings the lexicographically first order of the orbit is kept, and the stabiliser of the prefix is taken into account at every step. It is checked that the number of such orders multiplied by the size of the group equals 12!. Then the orders are removed whose reversal, after an admissible renaming, is lexicographically smaller. In `test` the difference of the rectangle sums for a pair of lines is accumulated over the rows of M by adding or subtracting one on the interval between the two positions of the partners. An order is excluded if for some pair positive and negative differences did not both occur.

|Class|Size of the stabiliser|Orders up to reversal|Orders checked|Remaining|Certificates of degree 2|Of degree 3|
|---|---:|---:|---:|---:|---:|---:|
|0|12|39 916 800|19 964 160|320|312|8|
|1|12|39 916 800|19 971 840|303|302|1|
|2|8|59 875 200|29 949 120|142|73|69|
|3|24|19 958 400|9 983 040|82|62|20|
|Total||159 667 200|79 868 160|847|749|98|

## Integer certificates for the remaining 847 orders

Every line of the file `perm.txt` gives the number of a class and an order of the 12 symbols. The corresponding line of `proof.txt` contains one or eleven vectors c of 14 integers. The sum of the coordinates of every vector c is zero. Hence if the line sums S₀,…,S₁₃ are equal, then Σ cₗ Sₗ = 0. For a single vector we expand this polynomial in the variables d. For eleven vectors c⁽ⁱ⁾ we expand the polynomial of degree three

    Σᵢ dᵢ Σₗ c⁽ⁱ⁾ₗ Sₗ.

For each arrangement `check.py` substitutes the xₖ directly in terms of the differences, dropping the cancelled terms with x₁₁. For every polynomial all coefficients turn out to be nonnegative. At least one positive coefficient is found at a monomial in strictly positive variables. To establish dᵢ > 0 it suffices to find a third symbol that forms pairs with both neighbouring symbols of the order: if the two neighbouring values were equal, these two cells would coincide. Consequently the polynomial is strictly positive, which contradicts its vanishing. All 847 orders are excluded.

## Reproduction

The full check requires Python ≥ 3.10, g++ with C++20 and `cmp`. Run `sh run.sh` in this folder. The script repeats the generation of the schemes, compares the result with `cases.h`, compiles the enumerator of the orders, compares its output with `perm.txt` and checks every certificate. On the original machine the full enumeration of the orders took about 28 seconds of CPU time. A quick check of the classification and of the final 847 certificates only is done by the command `python3 check.py`. The `assert` statements of Python must not be disabled.

The file `generate.py` gives an additional way to search for the certificates through NumPy and SciPy. When run, it overwrites `proof.txt`. Floating point is used only to suggest the integer coefficients. All mathematical checks in the main script use integers.
