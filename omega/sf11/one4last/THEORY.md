# Why a negative result excludes a scheme

The proof does not depend on the sum of the square, on the order of the primes or on a limit on the size of the cells in a numerical representation. The file `work/two` contains only schemes of 36 distinct products with 11 labels, with one occurrence of every label on each of the 14 lines. Every scheme has one cell equal to 1, 11 prime cells, 18 pairs, 5 cells of degree three and one of degree four. The argument remains valid for integer factors greater than one among which at most one is even.

## Equations and the first minimum

Write pᵢ=1+zᵢ and xᵢ=v₂(zᵢ). These xᵢ are nonnegative integers, and at most one of them is zero. From the sum of every line we subtract the sum of the first row. The column with index 5 can be omitted, since the sum of the rows equals the sum of the columns. In the remaining 12 equations F the constant and linear parts cancel. The whole procedure includes both diagonals.

The graph on the 11 labels has an edge for every pair that occurs in a cell. Let m be the minimum of xᵢ+xⱼ over the edges, and T the set of all edges on which it is attained. Every term of degree at least three has a strictly larger valuation, since a label with positive valuation can be removed while two factors from the same cell are kept. Dividing the equalities of the sums by 2ᵐ after the constant and linear terms cancel, we find that the number of pairs from T has the same parity on all 14 lines. The pairs are counted with all their occurrences.

In `Graph` every pair is assigned the mask of its occurrences on the 14 lines modulo 2, normalised by subtracting the bit of the first row. A zero XOR of the masks of the edges of T is required. To enumerate T, take the set L of the labels with xᵢ<m/2. If it is empty, all edges of the subgraph on the labels of level exactly m/2 are at the minimum. Otherwise L is independent. We enumerate the independent sets L and the levels of a weak order on L from the lower to the higher. Every vertex with a neighbour in L has valuation above m/2. It either does not take part or is joined by minimal edges to exactly all its neighbours of the first level of L noticed. Hence when this level is reached the vertex can be removed from consideration, keeping the set of the corresponding edges. Among the other vertices it suffices to choose a subset of level m/2 and to include its whole induced subgraph. The XOR check discards the superfluous masks.

## System of necessary inequalities

For every T we impose xᵢ+xⱼ=m on T, xᵢ+xⱼ≥m+1 outside T, and m≥1. For all comparisons we append a coordinate c and multiply the constants by it. We look for integer x with c=1. The cone with xᵢ≥0, c≥0 serves as a necessary real condition.

The function `cut` stores primitive integer direction vectors of the extreme rays and bit masks of the constraints that become equalities on them. The initial set consists of the coordinate rays. When intersecting with a homogeneous half-space, we keep the rays on the admissible side and add the intersections of the hyperplane with the two-dimensional faces between a positive and a negative ray. For an equality we keep only the rays on the boundary and the new intersections. The minimal face of two rays is given by all their common active constraints and is two-dimensional exactly when there is no third extreme ray on it. A free bit for a new constraint is chosen among the bits that are absent on all rays. A cone without a ray with c>0 can be discarded.

We take the sum of the direction vectors as a trial point. Over the integers we eliminate the monomial variables in F, and if necessary in F together with the equations zᵢF. In the pivot position we choose a term with the minimal value of

    w(a zᴷ) = c·v₂(a) + ∑ᵢ Kᵢxᵢ.

Every row obtained is an identical consequence of the equations, since the elimination uses integer linear combinations and exact division by a common factor. For an integer candidate with c=1 the number of terms at the minimum must be even in every row.

In a row with an odd minimum we choose one minimal term M. For any solution either some term K that was higher before has w(K)≤w(M), or a term that was equal before gets a difference of weights of at least one in absolute value. Otherwise the composition of the minimum has not changed. This gives a list of alternatives of the form h≥0. The function `possible` keeps an alternative if some ray is positive on h, or if h=0 and c>0 hold on it simultaneously. Among the rows the shortest complete list can be chosen. A list whose scan stopped on reaching the length of the best one never replaces the best. Then we check every alternative recursively, adding h≤−1 at c=1 for the remaining ones after it. Such a traversal covers all integer candidates. An empty list excludes the current cone completely. If none of the checks described gives a contradiction and a complete branching, the scheme remains unresolved.

## The next bit

For a trial point (x,c) and a row that passed the parity check, put D=w(a zᴷ)−w(M) for every term a zᴷ, where M is chosen minimal in the row. Divide the terms into the classes D=0, 0<D<2c, D≥2c. For an integer candidate with c=1 the middle class means exactly D=1. In every zᵢ=2^{xᵢ}(1+2uᵢ) it suffices to keep the parity of the unknown uᵢ. After dividing the row by 2^{w(M)} at c=1 and reducing modulo 4 we get

    ∑_{D=0} odd(a)(1+2∑ᵢ Kᵢ uᵢ) + 2·#{D=1} = 0  (mod 4),

where odd(a) is the odd part with its sign. The constant is even. Division by two leaves a linear system over F₂. The check `next4` performs the elimination on binary masks together with the masks of the original rows. If a one appears with a zero left-hand side, removing the contradiction requires a change of the class of at least one term in one of the rows used. For the class 0 the possibilities are D≤−c or D≥c, for the middle class D≤0 or D≥2c, for the last one D≤c. The term M chosen earlier does not change. The inequalities are correct even when the trial point had fractional x/c. If too many complete alternatives remain after the cutting by rays, this check is skipped. Skipping it does not exclude a candidate.

## All sign neighbourhoods

When xᵢ≥c for all i, we try the region of values xᵢ=1 on a set D and xᵢ≥2 outside D for an integer candidate with c=1. The set D is chosen by the equalities xᵢ=c at the trial point. Then z=a+4u, where a=−2·1_D. In the expansion F(a+y)=f+2By+Q(y)+… the matrix B is integer, because F has no linear part. Q is homogeneous of degree two.

If f≠0, then f≡0 modulo 8 is necessary. Write y=4(r+2v) with binary r. Modulo 32 the conditions

    c₀ = f/8,    c₀+Br = 0 (mod 2),
    Bv = (c₀+Br)/2 + Q(r)  (mod 2)

remain. If f=0, then y=0 contradicts the positivity of z. Write y=2ᵏ(r+2v), where k≥2 and r is binary and nonzero. It is necessary that Br=0 modulo 2 and that one of the two right-hand sides

    Br/2 + Q(r),     Br/2

lies in the image of B.

The check `blocked` computes the image of B over all 2ⁿ masks and excludes the region if there is no admissible right-hand side. Otherwise the additional check from DEEP.md is applied. For an excluded region `signcut` adds the alternatives xᵢ=0 or xᵢ≥2 on D and xᵢ≤1 outside D.

## Exactness and safety limits

At most 320 extreme rays are allowed, with the coordinates of each from 0 to 2²⁴. The bound is checked before storing. The degrees of the extended monomials are at most 6. The coefficients of the rows are bounded by 2⁵⁶ in absolute value. In the elimination of rows two products are subtracted in a signed 128-bit type with the bound 2¹¹³ on the result. After that the storage threshold is checked before the reduction to 64 bits. The vector of every half-space applied has a sum of absolute coordinates of at most 6+6+56+3=71. Hence the scalar product with a single ray does not exceed 71·2²⁴ in absolute value, and with the sum of the rays 320·71·2²⁴. When a new ray is formed, the numerator before reduction is bounded by 2·71·2⁴⁸. All these operations fit into signed 64 bits.

The number of different edges is at most 55, and the mask of the edges takes 64 bits. The active constraints are encoded by a 128-bit mask, with a check for exhaustion before an addition. The number of levels in L is at most 11. The maximal size of the matrix is 12(1+11)=144 rows, and 160 bits are allotted for the mask of a set of rows. In the sign check every cell has at most 5 symbols. The sum of the absolute values of all coefficients in one original difference after the shift does not exceed 12·4⁵, since in the expansion of every factor the sum of the absolute values of its constant, its shift and its variable is at most four. Signed 32-bit numbers are used. When the resources are exhausted, the scheme remains unresolved or the particular strengthening is skipped. A positive conclusion that a scheme is excluded is never made without a complete branching.
