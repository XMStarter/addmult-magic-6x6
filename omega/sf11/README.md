# Eleven distinct prime factors

Let the common product P be squarefree with exactly 11 primes. A scheme is a filling of the cells with subsets of these 11 symbols. A scheme must satisfy the equalities of the products on all 14 lines. Since the integers are distinct, all the subsets are distinct.

## The number of factors in a cell

Two general bounds are possible here, which also apply to Ω(P)=11 with repeated primes. The notation Ω counts multiplicity.

* If coinciding factors are already merged and m symbols with different names remain on a line, at least 70−m places for symbols are occupied over the whole square. Indeed, only one empty cell and at most m one-symbol cells are admissible. The others require at least two places.
* In a cell x with k=Ω(x), the remaining five positions of every line through it carry 11−k primes. At least k−1 one-symbol cells are needed if the line does not contain the number 1, and at least k−3 if it does. The row and the column meet only in x, where it suffices to consider k>2. Hence 2k−4 ≤ 11−k. All these different one-symbol numbers divide P/x. We get **k≤5**.

For k=5 equality is attained. The number 1 is necessarily present in the row or in the column of x. The cell x lies off both diagonals, since otherwise one more line through it would require new one-symbol numbers. The number P/x consists of six different primes. By the equality in the count, the two 5-sets of the other values have the form

    1, ab, cd, e, f
    a, b, c, d, ef

after renaming the primes. Hence (a−1)(b−1)+(c−1)(d−1)=(e−1)(f−1).

## All schemes

Each of the 11 primes marks a mask, that is, six positions with one mark on each of the 14 lines. Two coinciding masks can be merged into one symbol equal to the product of these two primes. Then 10 symbols remain on the lines, 60 places in all. By the first bound all cells have length at most two. Padding them with ones up to pairs, we get the same multiset of 12 numbers on every line. This variant is excluded by the theorem in `../../howell/README.md`. It remains to consider **pairwise different masks**.

The rows and columns are numbered from zero. Combine the opposite indices i and 5−i into a pair with the number min(i,5−i). We get nine 2×2 blocks with indices r,s from 0 to 2. By the diagonal conditions a mask has two marks in the three diagonal blocks. Both cannot stand in one such block, since a cell on the main diagonal and a cell on the secondary diagonal inside a block share a row or a column. The type k of a mask is the number of the diagonal block without marks.

The blocks with r=k or s=k, except the block (k,k), must have one mark each. Indeed, the row of blocks k contains two marks, and in each of the two columns of blocks exactly one place is left for them. The same holds for the column of blocks k. This distributes all six marks. Thus a mask of type k does not touch the group of 12 cells with −r−s≡k (mod 3). In each of the two other groups it has three marks. Enumeration of the permutations gives 96 masks, 32 of each type.

If a group is touched by m symbols, it contains 3m marks. Since its 12 cells are different, 3m≥22−m, that is, m≥6. Hence there are at most five masks of each type. A permutation of the three pairs of indices, simultaneously on both axes, sorts the multiplicities of the types. With the sum 11 only 155, 245, 335, 344 remain.

### The enumeration algorithm

1. `enumer.cpp` considers all combinations of masks within the types with the given multiplicities. For each of the two groups touched, the 12 subsets, an indicator of the occupied cells and 66 bits of coincidences between the subsets for pairs of cells are stored. Exactly two types take part within a group. The intersection of the two sets of coincidences must be empty.
2. Between two groups a coincidence is possible only for subsets of the common type, including the empty one. In `test` these are two 32-bit sets x,y, with one bit for each of the possible subsets of at most five symbols. Then the intersections between the groups are checked. The two runs differ in the number of empty cells, zero or one.
3. The symmetries form a group of order 192. They are a simultaneous permutation of the three pairs of indices, simultaneous swaps inside every pair, the transposition and the reflection of the columns. `leader` uses the subgroup of order 32 that does not permute the pairs of indices. The masks of the first type can be taken with the smallest numerical code in this subgroup. Then `classes.cpp` compares with all 192 images, keeping the lexicographically smallest among the images with sorted multiplicities of the types. Its code of the first type is minimal for the subgroup, so it has necessarily been considered. The size of an orbit equals 192 divided by the size of the stabiliser.

This gives **61 931 classes** and **11 877 792 schemes** up to these symmetries, without distinguishing the names of the primes. Every line of `catalog` contains the profile, the multiplicities of the types, the flag of the presence of the number 1, the size of the orbit and the 36 cells by rows. The profile lists the lengths from three upwards in nonincreasing order, and the sign `-` means that there are no such cells. The symbols `0123456789A` denote the primes and the sign `_` denotes the number 1. In `profile` the profile is followed by the number of classes and the number of schemes without the number 1, and then by the same two numbers for the schemes with the number 1.

The command `bash run.sh` reproduces the catalogue and compares it and the statistics with the stored files. In addition `check.py` checks all 14 equalities of multisets for every representative, using base 8 for the multiplicities on a line of length 6.

For details on the exclusions by the sums for the profiles 43, 44 and for cells of length 5, see `proofs/README.md`.

The additional check in `proofs/extend.sh` excludes all profiles 444, 4443 and 443. Combined with the preceding conclusions, at most two cells of length 4 remain. If there are two of them, at least two cells have length 3.

[The profiles 4433 and 44333](two4/README.md) exclude two cells of length four. [The cases without the number 1](noone/README.md) and [the profile 4333 with the number 1](one4/README.md) are excluded too. Hence with one cell of length four only 43333 and 433333 remain.

For [43333 with the number 1](one4plus/README.md) all 19 637 735 orders in 6 597 schemes are confirmed, so with a cell of length four only 433333 remains. Without a cell of length four, [3333](many3/README.md) is closed in addition, with 7 191 674 orders in 4 573 schemes. For [seven cells of length three](seven/README.md), 2 494 of the 7 402 schemes remained after two necessary conditions.

The remaining profiles are excluded in the other folders: [433](433/README.md), [333](triples/README.md), [433333](one4last/README.md), [33333 with the number 1](many3/README.md), [seven cells of length three](sevenfinal/README.md) and [333333](sixtriples/README.md). The whole chain for Ω(P)=11 is summarised in [the main description](../README.md).
