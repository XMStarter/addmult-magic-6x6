# A tripled prime and eight single primes

The product P = a³p₁p₂…p₈ on each of the 14 lines is considered. All nine primes are distinct. 2 500 arrangements of monomials are obtained, up to the admissible symmetries and renamings of the single primes. For every solution of the original problem the list necessarily contains a representative, but the sums are not checked at this stage. In the file `grids` every line gives a square row by row; the digits 1 to 8 correspond to the primes p₁,…,p₈ and a hyphen to the number 1.

## 1. Weight restrictions

Give weight one to every occurrence of a and weight two to every occurrence of a pᵢ. The total weight W equals 6·(3+2·8)=114. All possible cells of weight less than four are 1, a, a², a³, the eight pᵢ and the eight apᵢ. The sum of their deficits up to four is 34. Hence for any set of 36 distinct monomials the weight is at least 4·36−34=110. The difference W−110 equals the sum of the deficits of the absent cheap cells and of the excesses of all present cells of weight greater than four. Exactly four units of weight are available for all this.

Every single prime has a mask of six cells, one in every row, column and diagonal. Two masks cannot coincide, otherwise at least five of the six cells with this pair would cost more than four, which is impossible.

For every cell remember only the set J of the single primes that fall into it. There are at most four cells with the same J, because of the four variants of the exponent of a. The empty set J occurs two to four times. If there were at most one such cell, the deficits of the absent cells among 1,a,a²,a³ would be at least 3+2+1=6.

## 2. Construction of the eight masks

Of the 6! permutations we choose the 96 that have one cell on each of the two diagonals. `run.cpp` uses the 192 transformations of rows and columns that preserve the two diagonals as a set. These are a common permutation commuting with the reversal of the order, a possible reflection of the columns and a possible transposition. Every mask is taken to mask zero by exactly two transformations, which is checked directly.

The masks are chosen in increasing order of their numbers, starting with number zero, since the single primes can be renamed. Among the images we consider the lexicographically minimal sorted set. If a partial initial segment has a smaller sorted image, every continuation has a smaller image too: adding the other masks does not increase the first members of the sorted image. It suffices to check the transformations that take one of the masks already chosen to zero. First a quick necessary condition on the pair of the smallest numbers after the transformation is used, then the whole segment is compared.

Suppose that in a partial choice r masks have already fallen into a cell. Then its excess of weight over four is at least 2·max(0,r−2). The sum of max(0,r−2) over the cells does not exceed two. At each choice this sum increases exactly by the number of cells of the new mask that are already occupied at least twice.

In addition consider the cells that currently carry one and the same pair of two chosen labels and no other masks. Let there be k of them. If at the end of the construction exactly b of these cells keep only two labels, the exponents of a in them must be different. Their sum is at least b(b−1)/2. In the other k−b cells at least one new mask adds two units of excess. The minimum of b(b−1)/2 + 2(k−b) over integers b from 0 to k gives the lower bounds 0,0,1,3,5,7,9 for k from 0 to 6. They are added to the already known excess of the cells with three or more labels. If the sum exceeds four, there are no continuations.

## 3. The remaining distribution of the exponents of a

Let c_J be the number of cells with the label set J. The sum of all 36 exponents of a must equal 18. The minimal sum over the groups is

    w = Σ c_J(c_J−1)/2.

If the exponents of every group are replaced by 0,…,c_J−1, there remain 36 distinct monomials of weight 96+w, hence w ≥ 14. We keep only the cases w ≤ 18. To compute w, `run.cpp` takes into account the empty group, the one-element and two-element J, and a possible pair of cells with coinciding sets of size at least three. In addition, in every group at least max(0,c_J−2) exponents are at least two. There are at most six of them in total, since the sum of the exponents in every row equals three. When this bound is checked, one may even restrict to the groups with at most one single label.

|Margin 18−w|8-sets of masks|
|---:|---:|
|0|65 192|
|1|14 966|
|2|2 333|
|3|236|
|4|32|
|Total|82 759|

In `assign.hpp` the value w is recomputed over all 256 possible J. The groups of cells are processed in decreasing order of size. For a group of c cells all placements of c different exponents from 0 to 3 are tried. The excess of the sum over c(c−1)/2 is subtracted from the margin.

On every line the sum of the exponents already assigned cannot exceed three. For the remaining cells an upper bound is used: c−1 is added per cell, and the remaining margin is added once for the whole line. Indeed, the j-th exponent of a group in increasing order, counting from zero, is at least j. The sum of all excesses over j is bounded by the margin, and every j is at most c−1. If the sum on a line can no longer reach three, the branch is discarded. When the margin is zero and only groups of one cell remain, their exponents must be zero.

A 64-bit word stores the 14 sums in four bits each. One group adds at most 0+1+2+3=6, so with a previous sum of at most three there is no carry between the fields. Before the margin is added the bound is capped at three. After the margin is added it does not exceed seven. When the need of a line, which lies between 0 and 3, is subtracted, the first borrow that occurs sets the top bit of the corresponding field. If the bounds hold, no borrow occurs.

## Reproduction

In this folder, with the assert checks enabled, run

    g++ -std=c++20 -O3 -march=native run.cpp -o run
    ./run >grids 2>run.log
    python3 check.py >check.log

For the repeated check `check.py` needs only the Python standard library and `grids`. The script checks the 36 distinct monomials and all 14 vectors of multiplicities independently of the generator. The absence of solutions still requires a separate check of the sums on the arrangements found.

## Exclusion by the sums

**For P = a³p₁p₂…p₈ there are no solutions, whatever the sizes of the factors.** After the check of the products described above we apply the [method of comparisons in positive differences](../README.md) for the nine variables a12345678. In the file [survive](survive) the first two fields give the number of the arrangement, counted from one; they are followed by the indices of the nine letters from 0 to 8 in decreasing order of the values. The indices of the variables d in the certificates go in increasing order. In the 2500 schemes built there are at most five cells of degree three or more and none of degree above four, which is also checked in orders.cpp.

In total 2500·9! = 907 200 000 orders are considered. After the pairwise comparisons 46 586 remain. The program [cert.py](cert.py) checks all 14 exponent vectors from the original positions and expands the polynomial combinations again. Of the [certificates](proof), 41 379 used constant multipliers at the linear combinations of the sums, 5206 linear ones and one quadratic ones. The latter is number 27 303, arrangement 1807. There is no unclosed case. All computations of the check are in integers. To repeat it after grids is generated, the following commands in this folder suffice, with asserts enabled.

    g++ -std=c++20 -O3 -march=native -fno-strict-aliasing orders.cpp -o orders
    ./orders <grids >again 2>again.log
    cmp again survive
    python3 cert.py

The search scripts find.py and repair.py use SciPy. These dependencies are not needed to check the stored [results](verified).
