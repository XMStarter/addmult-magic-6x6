# A certificate by 2-adic valuations for six schemes

The file `six` contains the lines 85905, 90614, 128445, 137272, 138340 and 139609 of the table `g33333`, numbered from 1. In each of these schemes equality of the sums on the six rows, the six columns and both diagonals is impossible for any ten distinct primes. No restrictions on S or on the order of the primes are needed. Moreover, it is enough that the ten factors are integers greater than one and at most one of them is even.

## Check

Run `python3 -B solve.py` from the folder of the certificate. The standard library of Python 3.10 or newer is sufficient. To compare with the whole table, pass the path to `g33333` as the only argument. The line `OK` with the six numbers is the confirmation. Every intermediate line shows the number of the scheme, the number of the mask counted from zero, the number of nodes processed on the original and on the extended equations, and the CPU time. There are 43 masks in total. An abnormal exit, including one caused by exceeding the node limit, gives no certificate.

## The first minimum

Denote the factors by pᵢ and introduce the auxiliary variables zᵢ=pᵢ−1 and xᵢ=v₂(zᵢ). All xᵢ are finite nonnegative integers, and at most one of them is zero. The script checks the 36 distinct monomials and all 14 lines. On every line the factors 0,…,8 occur once each and the factor 9 twice. When the sums are expanded in z, the constant and linear parts cancel. In `pivot.py` we build the 12 differences F between the sums on the lines and on the first row. The last column is redundant because the sum of all rows equals the sum of all columns. In a cell i99 the term zᵢz₉ is taken twice.

In the graph the edges ij are all pairs in the cells, with a possible loop 99. Let m be the minimum of xᵢ+xⱼ over the edges and T the set of all minimal edges. Any triple has a strictly larger valuation, since a term with positive valuation can be removed from it. After dividing by 2ᵐ and passing to parity, mark modulo 2 on each of the 14 lines the number of pairs from T, counted with multiplicity. All marks must coincide.

The list of possible T in `first.py` is built without enumerating all orders of the primes. The vertices with xᵢ<m/2 form an independent set L. If it is empty, all minimal edges form a subgraph on the vertices of level m/2. Otherwise we enumerate L and the weak orders on it. Every vertex with a neighbour in L has valuation above m/2. It either does not take part or is joined by minimal edges to exactly all its neighbours on the lowest level for it in L. For the remaining vertices it suffices to choose a subset on the level m/2. The parity condition discards the superfluous T. The numbers of masks kept are 7, 7, 9, 7, 3, 10.

## Cutting off cones

In `solve.py`, for every T we impose the equalities xᵢ+xⱼ=m on T and the inequalities xᵢ+xⱼ≥m+1 outside T. If T contains a pair of different symbols, we add m≥1. For all comparisons we append a coordinate c and multiply the constants by it. We look for integer x with c=1, and the nonnegative cone with c≥0 serves as a necessary real condition.

The function `cut` stores primitive integer direction vectors of the extreme rays and bit masks of the constraints that become equalities on them. The initial set consists of the coordinate rays. When intersecting with a homogeneous half-space, we keep the rays on the admissible side and add the intersections of the hyperplane with the two-dimensional faces between a positive and a negative ray. For an equality we keep only the rays on the boundary and the new intersections. The test for a two-dimensional face is exact, since the minimal face of two rays is given by all their common active constraints and is two-dimensional exactly when there is no third extreme ray on it. A cone without a ray with c>0 can be discarded.

We take the sum of the direction vectors as a trial point. Over the integers we eliminate the monomial variables in F, and if necessary in F together with the equations zᵢF. In the pivot position we choose a term with the minimal value of
w(a zᴷ)=c·v₂(a)+∑ᵢ Kᵢxᵢ.
Every row obtained is an identical consequence of the equations, since the elimination uses integer linear combinations and exact division by a common factor. For an actual candidate with c=1 the number of terms at the minimum must be even in every row.

In a row with an odd minimum we choose one minimal term M. For any solution either some term K that was higher before has w(K)≤w(M), or a term that was equal before gets a difference of weights of at least one in absolute value. Otherwise the composition of the minimum has not changed. This gives a list of alternatives of the form h≥0. The function `possible` keeps an alternative if some ray is positive on h, or if h=0 and c>0 hold on it simultaneously. For every row the shortest complete list can be chosen. A list whose scan stopped on reaching the length of the best one never replaces the best. Then we check every alternative recursively, adding h≤−1 at c=1 for the remaining ones after it. Such a traversal covers all integer candidates. An empty list excludes the current cone completely. If no row gives an odd minimum, the program stops with an error.

## The special case 139609

For one mask of 14 edges all xᵢ with i∈D={2,4,5,6,8,9} are equal to d, and the others are strictly greater than d. This consequence is checked on all rays. Since m=2d≥1, we have d≥1. For d≥2 the general method is applied.

If d=1, then z≡a modulo 4, where r is the indicator of D and a=−2r. Substitution gives F(a)=0. In the expansion F(a+y)=2By+Q(y)+C(y) the forms Q and C are homogeneous of degrees 2 and 3. The matrix B is integer. The function `signed` computes the coefficients and the whole image of B modulo 2 on the 1024 input vectors. The kernel consists exactly of 0 and r.

If z≠a, let k=minᵢ v₂(zᵢ−aᵢ)≥2. Dividing the equation by 2^{k+1} shows that (z−a)/2ᵏ belongs to the nonzero class of the kernel modulo 2. Hence z−a=2ᵏ(r+2u). One more division by 2 gives modulo 2

    Bu = Br/2 + [k=2] Q(r).

Neither right-hand side lies in the image of B. Thus d=1 is excluded too, since z=a contradicts the positivity of z.
