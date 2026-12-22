# Two doubled and seven single primes

The product P = a²b²p₁…p₇ is considered. All nine primes are distinct. In `grids` every line gives a square row by row; the digits 1 to 7 denote p₁,…,p₇ and a hyphen denotes the number 1. The enumeration in `fast.cpp`, `pair.hpp`, `acc.hpp` guarantees distinct monomials and the required product on each of the 14 lines. In 18.25 seconds of CPU time 301 225 arrangements are built after 2 648 544 984 comparisons of pairs. The equality of the sums is checked separately.

## Weight bound

An occurrence of a or b is given weight one, an occurrence of a pᵢ weight two. Over the six rows the total weight is W = 6·(4+2·7) = 108. The only possible cells of weight less than four are

|Weight|Cells|Total deficit up to four|
|---:|---|---:|
|0|1|4|
|1|a, b|6|
|2|a², ab, b², the seven pᵢ|20|
|3|a²b, ab², the fourteen apᵢ and bpᵢ|16|

Hence the minimal weight of 36 distinct monomials is at least 4·36−46=98. There are ten units of margin in all. In other words, the sum of the deficits of the absent cells of the table and of the excesses of the present cells of weight greater than four equals 10.

Let J be the set of the single primes pᵢ in a cell. Let c_J be the number of cells with this set. The exponents of a and b give one of nine different pairs (α,β), where 0 ≤ α,β ≤ 2. Hence c_J ≤ 9. The empty J has at least three cells. Otherwise the total deficit of the absent monomials with empty J would be at least 18−(4+3)=11.

The sum of the exponents of a and b in a group of size c is bounded below by the sum of the c smallest numbers among 0,1,1,2,2,2,3,3,4. The minima for c from 0 to 9 are

    F(c) = 0, 0, 1, 2, 4, 6, 8, 11, 14, 18.

If S₀ = Σ F(c_J), then S₀ ≤ 24, since the square contains 12 occurrences of a and 12 occurrences of b. On the other hand, 84+S₀ ≥ 98. The expression on the left is the weight of 36 distinct monomials when every group c_J is replaced by the cheapest variants. Hence the margin L = 24−S₀ satisfies 0 ≤ L ≤ 10.

## The seven masks of the single primes

Every single prime gives a permutation of six cells with exactly one cell on each diagonal. There are 96 such permutations. The seven masks are different. Indeed, if two coincide, at least five cells besides their common pair contain at least three prime factors. But the sum of the excesses of the degrees over two for the cells of degree at least three equals 2z+f−6, where z indicates the presence of the number 1 and f is the number of primes in separate cells. Because two masks coincide, f ≤ 7, so 2z+f−6 ≤ 3.

We permute the rows and the columns by one and the same permutation commuting with the reversal of the order. The reflection of the columns and the transposition are also allowed. There are 192 transformations in all that preserve the pair of diagonals. Every mask is taken to mask zero by exactly two of them, which is checked by the program. We choose the masks in increasing order of their numbers starting from zero and keep the lexicographically minimal sorted 7-sets in the orbits. If an initial segment already has a smaller sorted image, the branch is discarded, since new masks can only decrease the first members of the sorted image. The check first uses the pair of the smallest numbers after the transformation and then the rest of the segment.

In a partial choice, in every cell with r primes already chosen we account for the consumption 2·max(0,r−2) of the margin. The sum of max(0,r−2) does not exceed 5. Besides, if k cells currently carry exactly the same pair of chosen primes, at least F(k) more is consumed in them. Indeed, if at the end of the construction exactly two labels remain in v of these cells, the group of their exponents of a,b needs at least F(v). The other k−v cells add at least 2(k−v) for new single primes. For k ≤ 6 we have F(k) ≤ F(v)+2(k−v). These groups are pairwise disjoint and disjoint from the cells with r ≥ 3 already accounted for.

After the complete 7-sets are checked by the size of the empty group and by the value of S₀, 3 188 812 variants remain.

|L|7-sets|
|---:|---:|
|0|1 910 880|
|1|893 484|
|2|302 008|
|3|70 648|
|4|10 754|
|5|1 038|

## Masks of the doubled primes

The exponents of a form a matrix with sum 2 on each of the 14 lines. As in the [check of three doubled primes](../independent/README.md), the matrix is a sum of two permutation matrices, since a bipartite multigraph of degree two splits into even cycles. Enumerating the pairs of permutations with sum exactly 2 on each diagonal gives 14 763 different matrices. The same matrices serve for b.

For each of these matrices we compute a conditional lower bound on the consumption of the margin. In a group of size c let α take the values 0,1,2 respectively c₀,c₁,c₂ times. If any of these three numbers exceeds three, it is impossible to make all pairs (α,β) different. Otherwise β must take cᵢ different values at every fixed level α=i. Hence, in excess of F(c), at least

    D = c₁+2c₂ + Σᵢ cᵢ(cᵢ−1)/2 − F(c)

is needed. The number D is a nonnegative integer. For a matrix that can be completed, the sum of D over all groups does not exceed L.

`acc.hpp` implements a preliminary acceleration of this check. Any group with J ≠ ∅ is a subset of one of the 96 masks. For every nonempty subset of a mask a bit vector of the doubled matrices with D=0 is built in advance. A variant with L ≤ 3 can have at most L groups with nonzero D. Denoting by Vⱼ the set of the matrices with at most j such groups, adding a new group that has zero consumption for the matrices U gives the updates, in decreasing order of j,

    Vⱼ ← (Vⱼ ∩ U) ∪ Vⱼ₋₁,     V₀ ← V₀ ∩ U.

At the start all Vⱼ contain all matrices. For L ≥ 4 the preliminary filter is not used. After that, in both cases, the condition ΣD ≤ L is checked exactly, including the group with empty J.

## Final joining

To every pair of cells belonging to the same group J one bit is allotted. There are at most 48 such pairs, since C(c,2) ≤ 2F(c) for c ≤ 9 and S₀ ≤ 24. In the matrix of the exponents of a the pairs of cells with equal α are marked. In the matrix of the exponents of b the coincidences of β are marked in the same way. All monomials are distinct if and only if the bitwise intersection of the two words obtained is empty.

It suffices to consider pairwise different matrices once, up to the exchange of a and b. If their matrices are the same, ab can be merged into one formal symbol. Eight symbols and 9 occurrences on every line would remain, 54 in total. With 36 distinct monomials in eight symbols at least 70−8=62 occurrences are needed. The case of equal matrices is excluded.

## How to repeat

A C++20 compiler and a processor supporting AVX-512F and BMI2 are required. When the program is run without arguments the traversal is complete; an additional positive argument sets the number of 7-sets for an incomplete control run only. The assert statements must remain enabled.

    g++ -std=c++20 -O3 -march=native fast.cpp -o fast
    ./fast >grids 2>run.log
    python3 check.py >check.log

To check the arrangements already printed, Python 3 and `grids` are sufficient. The script checks that the 36 monomials are distinct and checks all 14 exponent vectors independently of the generating program.

## Comparison of the sums

[The binary filter](DYADIC.md) leaves 121 547 schemes and [the ternary one](three/README.md) leaves 22 387. By [intersection](pick.py) 17 009 schemes remain. The main file three/left3 is used below, without the tightening by the file left3t.

[fastorder.cpp](fastorder.cpp) applies the method of positive variables [described for eight labels](../README.md). On every scheme all 9! orders are checked. An additional strict comparison, implemented in [double.hpp](double.hpp), is used. If the sums of all lines are equal, the sums of any two lines are equal too, even when one of them is repeated. There are 105 pairs with repetition. Represent every line by a vector of the 45 coefficients of the quadratic terms and at most five indicators, one for every cell of degree three or more. An indicator corresponds to the polynomial of all terms of degree three or more that arise in the given cell. For every label r we have r−1>0, so all these polynomials are positive. In the quadratic part the coefficients of the squares are doubled for all lines simultaneously, which does not change the comparisons.

Such vectors are added in pairs. If one of them is componentwise not less than another and strictly greater in at least one position, equality of the sums is impossible. A comparison of unsigned bytes checks this condition directly. The length of a cell does not exceed five, and the total length on a line is 11. Hence the number of ordered pairs of positions inside one cell, summed over a line, is at most 4·11=44, and at most 88 in the sum of two lines. There are no carries out of a byte. The file orders.sh runs the filter of the orders again after the two modular filters. The indices of the letters in every order are counted from zero in the alphabet ab1234567. The first column is the number in the file both, counted from one, and the second is the number in the original grids, counted from one.

## Exclusion of the last orders with all degrees

The separate addition of two lines in the space of coefficients excluded 164 671 orders. [After all comparisons](orders.log) 70 223 orders remained. [proof](proof) contains one certificate for every line of [survive](survive). If o is the decreasing order given in the line, the differences are numbered in reverse. For the letter o[k] we have

    X = p−1 = d₀ + … + d₈₋ₖ.

The differences d are strictly positive. In every cell the product of the 1+X over all occurrences of the letters is expanded. The constant and linear parts are the same on all lines. All terms from degree two up to the degree of the cell itself are treated, including repeated occurrences of the same letters.

A certificate record is a list of pairs. The first component of a pair lists the indices of the differences d that are multiplied together. The empty list denotes 1. The second contains 14 integer coefficients with zero sum. We form the corresponding linear combination of the sums of all 14 lines, multiply it by the given monomial and add over the record. The result is zero if all 14 sums are equal. [The checking script](cert.py) computes all coefficients of the polynomial in integers from the original arrangement. They are nonnegative and at least one is positive. Hence the expression is positive, a contradiction.

All 70 223 orders are [fully checked](verified). In 50 586 cases constant coefficients were sufficient. In a further 19 636 coefficients of the first degree were used. One case needed coefficients of the second degree. There is no restriction on the values of the primes. Consequently **a product with exponents (2,2,1⁷) is impossible**.

After the generator and the binary and ternary filters are reproduced, run

    bash orders.sh
    python3 -B cert.py

The certificates themselves were obtained with batch.py with the parameter 18000 and increment.py with the parameters proof 70223. They resume the search at the end of the existing file proof; to repeat the search from scratch one can use an empty copy of this file in a separate folder. No external packages are needed to check the stored coefficients. [An additional audit](audit/README.md) checks the input schemes and the linear algebra of the ternary filter.
