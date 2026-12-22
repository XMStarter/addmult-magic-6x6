# Independent check of the certificates for unit10

[fastcert10.cpp](fastcert10.cpp) checks the same conditions as checkfilter.py on four text streams. The orders and the certificates are read line by line, and no linear programming problem has to be solved again. One source file, C++20 and the libraries GMP and GMPXX are enough to build it. The source does not use the search modules.

## Build and run

    bash build.sh
    ./fastcert10 path/g4333 path/o4333 path/p4333 path/l4333

To build it by hand, use the command

    g++ -std=c++20 -O3 -march=native fastcert10.cpp -lgmpxx -lgmp -o fastcert10

The order of the paths is the same as for checkfilter.py. The first file contains the grids, the second the orders, the third the certificates, the fourth the remaining orders. The usual text output of the generator with decimal numbers and ASCII characters is supported. To every order there corresponds one line of JSON in the file of certificates. An entry null requires an exact match with the next line of the file of the remainder. On success the program prints one line with the counters and returns 0. On a data error it returns 1 and prints the number of the grid and the line number of the orders to stderr. With a wrong number of arguments it returns 2. The data checks do not depend on NDEBUG.

To replace the last command of the working script, set the path to the binary and run

    ./fastcert10 "g$k" "o$k" "p$k" "l$k" >"check$k"

Entries null do not exclude the corresponding order. The check does not prove that the original enumeration of the grids and orders is complete. It certifies every exclusion presented and the agreement of the remainder.

## Criterion

All grids are checked, including those that are absent from the list of orders or come after the last order. Every grid has 36 distinct monomials of degree at most four. On each of the 14 lines the symbols 0…8 occur once each and the symbol 9 twice. The comparison of monomials takes repetitions into account and does not depend on the order of the symbols. The list of ranks must be a permutation of 0…9, and the numbers of the grids must be positive and nondecreasing. All files must end consistently.

The 36 monomials contain 6·11=66 factors in all. Degree 0 is possible at most once, degree 1 at most ten times. If n₀ and n₁ are the numbers of such cells, the total excess of the degree over 2 among the monomials of degree ≥3 equals 2n₀+n₁−6≤6. Hence there are at most six such monomials. Their ranks are ordered starting from the largest prime. For every monomial a the mask of those b is built that are at least as long and have every corresponding rank not larger. At most 64 masks are tried, including the empty one. Upper sets are recognised by the equality of the mask to the union of the masks of all its members. For each of them the sum of the weights of the cells must be nonnegative. The empty set passes automatically.

In a leaf twelve integers determine the weights of the lines. Line 0 receives minus their sum, line 11 receives zero weight. The others receive the twelve given numbers in succession. The weight of a cell equals the sum of the weights of its lines.

For the base (19,17,15,13,11,9,7,5,3,2) the constant, linear and quadratic terms of the sum of the weighted monomials are formed. A symmetric matrix M is used that gives the quadratic part as yᵀMy/2. Every pair of positions with ranks i,j contributes its coefficient to both Mᵢⱼ and Mⱼᵢ. When the ranks coincide, the diagonal element is increased twice. Thus the sign condition coincides with the check of Qᵢⱼ+Qⱼᵢ in Python.

The ordinary substitution yᵢ=∑ⱼ≥ᵢ uⱼ gives prefix sums of the linear terms and two-dimensional prefix sums of M. An additional substitution along an edge (i,j) adds the i-th linear coefficient to the j-th. The matrix elements Mⱼₖ with k≠j are increased by Mᵢₖ, and the diagonal element Mⱼⱼ by Mᵢᵢ+2Mᵢⱼ. Symmetry is preserved. In every leaf a strictly positive constant and nonnegativity of all transformed linear and quadratic terms are required.

The tree is parsed without recursion. An inner node has the form [i,j,left,right] with different indices i,j from 0 to 9. The left branch applies (i,j), the right one (j,i). All leaves are obligatory, and the sizes of the lists and the types of the integers are checked. The counter split counts the orders with a branching at the root.

## Guarantee of exactness

Let T be the maximum of the absolute values of the twelve numbers of a leaf. The absolute value of the weight of a cell does not exceed 14T, since a cell belongs to at most three lines and the absolute value of the weight of line 0 is at most 12T. Before the additional substitutions the absolute bounds for the constant, for every linear element and for every matrix element are respectively

    36·14·19⁴·T
    36·14·4·19³·T
    36·14·12·19²·T

They are obtained by summing the absolute values of all terms and therefore cover the intermediate sums. For the matrix the doubling of the six possible pairs is taken into account. Every additional step multiplies the linear bound by at most 2 and the quadratic bound by at most 4. For T≤10⁶ and depth ≤10 all computations fit into signed 64 bits. The bounds are checked by static_assert in the source. The other leaves are parsed and checked through GMP from the very beginning. The compilation option `-DFASTCERT_GMP_ONLY` forces this path in all leaves.
