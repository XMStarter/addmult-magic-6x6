# Squarefree product and the profile 433

The common product P has eleven distinct prime factors, none of them repeated. Exactly one cell contains four factors and two cells contain three each. The other cells contain at most two factors. These three distinguished cells are called high. The numbers may be arbitrarily large.

## Coverage of the schemes

From the full catalogue sf11 the program extract.py selects all 368 classes of the profile 433, of which 17 are without the number 1 and 351 with it. When the file input is prepared, the number 11 is added before every record. The other 36 words represent the cells of the square by rows. The digits and the letter A denote the primes with numbers from 0 to 10, and an underscore denotes the number 1. All 14 products coincide, and different cells have different sets of letters. This part is checked by check.py on all 368 records. The conditions on the products of the two diagonals are used in the construction of the catalogue itself. The proof for this profile does not require a preliminary exclusion of schemes by modular conditions.

## Comparison of the sums

For every scheme the 11! decreasing orders of the primes are considered. Suppose that in one such order the primes are q₀>⋯>q₁₀. Put

    Xᵢ=qᵢ−1,  dᵢ=Xᵢ−Xᵢ₊₁  for i<10,  d₁₀=X₁₀.

All d are positive. When the cells are expanded as products of 1+Xᵢ, the sum of the constant and linear parts over any line equals 6+Σ Xᵢ. There remain the pairwise products XᵢXⱼ from every cell and, for every high cell, an additional quantity T. It equals the sum of the products over three or more positions of this cell, that is, it gives one term in a cell of degree three and five in a cell of degree four.

In order.cpp two nonempty initial segments s ⊆ t of one order are taken. Consider on a line the number of ordered pairs of different positions within one cell in which the first letter is from s and the second from t. Since Xᵢ=dᵢ+⋯+d₁₀, this number equals the coefficient of d_{|s|−1}d_{|t|−1} in the quadratic part for s ≠ t, or twice the coefficient of the square for s=t. The count is carried out on all 14 lines. A pair of nested sets is encoded by 11 ternary digits. Every digit equals the sum of the membership bits for s and t.

For every pair s,t the array cmp contains all comparisons "not less than" of these numbers for pairs of different lines. When the next letter is added, the comparisons are intersected with the conditions for all preceding initial segments and for the current one. The array fut[s,t] stores the intersection of cmp[s,r] over all r ⊇ t. For s=t all cmp[u,r] with t ⊂ u ⊆ r are included in addition. These intersections are computed through the one-letter extensions in decreasing order of the bit masks. Hence a comparison that survives for all future extensions is valid for any complete continuation of the order.

If the first line dominates the second in all quadratic coefficients and contains all its high cells, the sum of the first line is strictly greater. Indeed, all coefficients of the difference are nonnegative, and the two formal sums cannot coincide. Different lines consist of different sets of formal monomials, and the substitution through X and d is invertible. In the check fast this criterion is applied already to a partial order if the comparison survives for all its continuations.

On a complete order strong admits a more general comparison of the high cells. After the common high cells are removed, we try to match every remaining high cell of the second line with a separate cell of the first that has at least as many factors and has corresponding factors that are not smaller when compared in decreasing order. Then to every term of T of the second line there corresponds a separate term of the first with coefficients that are not smaller after the expansion in d. A failure of the greedy matching does not exclude the order.

Finally, double.hpp takes sums of two lines with repetition allowed. For each of the 105 pairs the vectors of the 66 quadratic coefficients and of the three indicators of the high cells are added. If one vector dominates another coordinatewise with at least one strict inequality, the corresponding sum of two lines is strictly greater. The numbers of pairs on one line fit into a signed byte, since 11 letters give at most 110 ordered pairs. The sums over two lines are compared as unsigned bytes.

The file orders contains, for every order not excluded by these comparisons, the number of the scheme in input counted from one, the number 11 and the order of the labels of the primes in decreasing order.

## Certificates

For b=(31,29,23,19,17,13,11,7,5,3,2) we have qᵢ≥bᵢ. Choosing two positions with ranks i,j in a high cell, we keep only the terms of T that contain these positions. This gives

    T ≥ Xᵢ Xⱼ (∏ bₖ − 1),

where the product involves all other positions of the cell.

Suppose two high cells have lists of ranks u and v sorted in increasing order. If |u|≥|v| and uᵣ≤vᵣ for all r<|v|, then

    T(u) ≥ T(v) ∏ b_{uᵣ}    over |v| ≤ r < |u|.

For equal lengths this is a termwise comparison with the empty product equal to 1. For a cell of degree four and a cell of degree three, the two terms of T(u) that contain the first three positions add up to X_{u₀}X_{u₁}X_{u₂}q_{u₃}. This proves the stated lower bound.

In proof.gz one JSON record corresponds to every line of orders. An ordinary certificate contains one or eleven vectors. The first 14 numbers of every vector give a combination of the 14 sums with zero sum of coefficients. The other numbers are nonnegative and give the weights with which the differences of the left-hand and right-hand sides of the inequalities are subtracted from the combination. First come the bounds by two positions, then the comparisons of two high cells. The order is set in prepare of the program check.py.

If there is one vector, the resulting expression is used. If there are eleven, each expression is multiplied by the corresponding d, from d₀ to d₁₀, and the results are added. If all 14 sums are equal, the result must be nonpositive.

The verifier substitutes the expressions of X in terms of d, keeping the three T as separate positive variables of nominal degree two. The pairwise coefficients are written as a matrix Q, where the entry in position (i,j) is the coefficient of XᵢXⱼ. Summation over the prefixes in both coordinates gives the coefficients for d, after which all coinciding monomials are taken into account, including those arising from a permutation of the indices. Nonnegativity of all coefficients and strict positivity of at least one are incompatible with a nonpositive value.

A certificate [i,j,A,B] gives a splitting into two cases. For dᵢ≥dⱼ put dᵢ=eᵢ+dⱼ and apply A. For dⱼ≥dᵢ replace dⱼ symmetrically and apply B. Both branches are checked. Nested splittings of the new variables are allowed. At the level of the matrix Q the substitution is carried out by adding row i to row j and then column i to column j in the first case, and the other way round in the second. After the substitution the difference eᵢ or eⱼ may be zero, so it is checked that there is a strictly positive coefficient at a monomial without any of the potentially zero variables. This condition also covers the boundaries of both cases.

### Shift of the gaps for the last two orders

Two records with the label s use a full expansion in nonnegative variables. Put

    a=(21,19,17,15,13,11,9,7,5,3,2),
    qᵢ=aᵢ+uᵢ+⋯+u₁₀.

Such a representation is possible for every strictly decreasing set of eleven primes. Indeed, q₁₀≥2 and q₉−q₁₀≥1. For 0≤i≤8 both primes qᵢ and qᵢ₊₁ are odd, so qᵢ−qᵢ₊₁≥2. Subtracting these minimal gaps gives uᵢ≥0.

The certificate gives twelve vectors of 14 integer coefficients with zero sum. The first gives a combination of the sums of the lines, the others give similar combinations with the multipliers u₀,…,u₁₀. If all 14 sums are equal, the resulting polynomial is zero. The check test_shift expands every cell directly as a product of the qᵢ. All terms with the same monomials in u are added, up to degree five. For both orders all coefficients are nonnegative and the constant term is strictly positive. This excludes equality of the sums, including the case when some uᵢ vanish.

## Reproduction

To repeat the check, run from this folder

    sh run.sh ../catalog

The path to catalog is given relative to the folder of the script or as an absolute path. Linux, g++ with C++20, an x86 processor with AVX2 and AVX-512BW, cmp and Python 3.10 or newer with the standard library are needed. The assert checks must be enabled. The script reproduces input and orders, compares them byte by byte and checks every line of proof.gz with integers of arbitrary length. To check the certificates only, run python3 check.py.

To repeat the search for the certificates in a separate copy of the folder, with NumPy and SciPy available, run sh search.sh. The program rewrites orders and proof.gz. The following steps are applied.

1. fast.cpp looks for a combination with constant weights through the first phase of the simplex method.
2. split.cpp checks splittings by one pair of indices for the remaining orders. Then liftfast.cpp tries linear weights for the 14 sums, and deep.cpp uses nested splittings.
3. finish.py applies linear weights and additional bounds for T to the remaining orders. The subprograms find.py and repair.py look for numerical solutions and convert them to integers, recovering zero coefficients where necessary through exact elimination with rational numbers. The file extra may contain certificates already known, by the number of the order.
4. last.py builds combinations for the remaining two orders by means of the shift of the gaps. The system of nonstrict linear inequalities requires nonnegativity of every coefficient and positivity of the constant term. quick.py is applied to recover the exact coefficients.

The numerical search serves only to propose integer weights and may give different results with different versions of the libraries. The proof uses the certificates checked separately in check.py.

## Result

A repeated run of run.sh confirmed the catalogue of 368 schemes and all 57 300 orders that remained after the comparisons. The following certificates are checked for them.

|Kind|Number|
|---|---:|
|Constant weights|51 776|
|Linear weights|1 215|
|One or several splittings|4 307|
|Full expansion through shifted gaps|2|

The last two orders are in lines 55 652 and 55 653 of the file orders. Both belong to scheme no. 350. The output of the check is stored in verified. For a squarefree product of eleven primes the profile 433 is excluded, with no restriction on the sum S.
