# Ternary filter for the schemes with two doubled primes

The product P = a²b²p₁⋯p₇ is considered, where the nine letters denote **distinct primes**. A line of the input file contains 36 words by the rows of the square; the digits 1,…,7 denote p₁,…,p₇ and a hyphen denotes the number 1. It is assumed that each of the 14 products has already been checked as an identity in the letters and that the 36 words are distinct. The output is the list of the numbers of the schemes that the test did **not exclude**, numbered from 1. Any stop by depth or by the number of liftings keeps the case for further study.

## The system of equations

For a position c introduce a column v(c) of 13 integers. Take the indicators of membership of the position in the six rows, the six columns and the main diagonal, and subtract from each the indicator of the second diagonal. If f(c) is the product of the symbols of the cell, we need

    Σ v(c) f(c) = 0.

Below uᵢ denote the values of the nine primes, Xᵢ = uᵢ−1 and λᵢ = v₃(Xᵢ). Every λᵢ is a finite nonnegative integer. The constant and linear terms in X cancel by the condition on the products. In the nonlinear part only the cells of length at least two remain, with the polynomial

    E(c) = ∏ (1+Xᵢ) − 1 − Σ Xᵢ,

where the symbols of the cell are listed with repetitions. Every pair of positions of a word is called an edge ij. Multiple edges and loops are counted. Denote the minimum of λᵢ+λⱼ over the edges by m. The cases m = 0 and m > 0 are checked separately.

### Arithmetic

In `chart.cpp` a vector over the field of three elements is packed into 64 bits. The lower 32 mark the coordinates +1 and the upper 32 the coordinates −1. The functions `neg` and `add` implement the change of sign and the coordinatewise addition. For a coordinate with two equal nonzero inputs the opposite sign results, and with two different nonzero inputs zero. `Basis` performs Gaussian elimination on the first 13 coordinates. To keep track of the variables, unit vectors are appended in positions 13,…,21. After a vector b with zero additional coordinates is reduced, a remainder 0 in the first 13 positions means that the last positions give a solution of Jx = −b. When dependent columns are added, the additional coordinates give a basis of the kernel. If there are additional free columns without marks, this is the kernel in the marked variables after the unmarked ones are eliminated.

For two checks of the rank over the rationals, `Rank` modulo the prime 1 000 000 007 is used. For the columns v(c) all minors of order r ≤ 13 do not exceed 13^(13/2) < 10⁹ by Hadamard's inequality. In the integer Jacobian of the sign branch the columns of the seven single symbols contain numbers of absolute value ≤ 2, and those of the two doubled ones ≤ 4. Any of its minors has order ≤ 9 and is bounded above by 3⁹·2⁷·4² < 10⁹. The rank is exact in both checks. The arithmetic of `Rank` uses the difference of two 64-bit products of residues modulo a number < 1 000 000 007.

We need the following fact. Suppose an integer matrix J has the same rank over the rationals and modulo 3. Then any integer vector of the rational linear span of its columns belongs, modulo 3, to the span of the reduced columns. Indeed, choose basic columns and rows with a determinant not divisible by 3. By Cramer's rule the coefficients at these columns have denominators not divisible by 3.

## The branch m = 0

`unit` enumerates the values of the primes modulo 3. At most one symbol z can be zero, in which case it equals exactly 3. The other symbols give signs εᵢ = ±1. The branch is needed only when one word has two positions with uᵢ ≠ 1 modulo 3. This is what `touches` is for. Repetitions of one symbol are included.

Instead of the values of all cells, in the check mod 3 it suffices to take into account the masks of the zero and the negative words. When +1 is replaced by −1 the sum changes by −2 ≡ 1, and when it is replaced by 0, by −1. Hence the zero mask and the negative mask must give the same vector of sums `eval`. Next, in the nonzero coordinates we write uᵢ = εᵢ Wᵢ with Wᵢ ≡ 1. The derivative of a cell with respect to Wᵢ at the point of ones is the sign of the cell multiplied by the multiplicity of the letter. With z = 3 fixed, the derivatives of the words with z vanish modulo 3, and in the difference of the sums after division by 3 the terms from the words with a single letter z remain. If the lifting from modulus 3 to 9 fails, the branch is excluded. If z is present, the lifting up to 81 is checked in addition in `Chart`.

If there is no z and the sums are exactly equal at the sign point, `tangent` applies. Full column rank of J modulo 3 gives uniqueness of the lifting of this point to any power of 3, which is incompatible with prime values. If the rank drops compared with the rational one, the branch is kept. In the remaining case of positive rank r < 9 two tests are used.

* Lift a basis of the kernel to integer vectors h₁,…,h_d with coordinates 0, ±1, where d = 9−r. Substitute Wᵢ = ∏ tⱼ^hⱼᵢ. Grouping the cells by the exponents of the resulting monomials and taking the signs into account, we check the exact identity of equal sums. If it holds, these substitutions exhaust the solutions in the neighbourhood W ≡ 1. Indeed, start with tⱼ = 1. Suppose a solution already coincides with a substitution mod 3ᵏ, k ≥ 1. The difference of two solutions divided by 3ᵏ lies mod 3 in the kernel of J. Multiplying the tⱼ by 1+3ᵏcⱼ we get an arbitrary correction of this kind, and the substitution remains an exact solution. This gives an approximation of the original solution modulo all powers of three. Since d < 9, there is a nonzero integer dependence between the columns of the matrix h. For all these substitutions, and hence for the solution, the corresponding monomial in W is identically 1. After the signs are removed, this contradicts the distinctness of the primes by unique factorisation. For negative exponents the denominators are coprime to 3.
* Otherwise write W = 1 + 3ᵏY, where k ≥ 1 is as large as possible. Modulo 3 the vector Y is nonzero and lies in the kernel of J. The quadratic part of the equations in Y must belong to the image of J modulo 3. Indeed, after division by 3²ᵏ all terms of higher degrees are multiples of 3, and the linear part JY/3ᵏ is an integer vector of the rational image of J. The fact about ranks of the previous section applies. The nonzero kernel vectors are enumerated up to sign.

## The branch m > 0

In every nonlinear cell the minimum of the sum of the valuations of two positions is positive. The terms of degree three and higher have a strictly larger valuation, since the third smallest valuation is at least one. The leading contribution of every cell after division by 3ᵐ reduces to the sum of the products of signs αᵢ αⱼ over its edges with λᵢ+λⱼ = m, where αᵢ = Xᵢ/3^λᵢ mod 3.

### Successive projections

At each step there is a set D of cells already removed, empty at first. The quantity m is now determined by the remaining cells. If there are none, the scheme is kept. For the columns of the removed cells the rational rank and the rank mod 3 are compared. If they differ, the scheme is kept. If the columns are linearly independent mod 3, this already proves that the ranks coincide.

The contribution of the remaining cells divided by 3ᵐ must belong, modulo 3, to the span of the columns of D. Indeed, it is an integer vector and equals a linear combination of the removed columns with rational coefficients. Hence the fact about ranks applies. Having found the admissible leading signs, we remove **all** cells with at least one edge at this minimum, even if the leading terms cancel completely inside a cell. For the remaining cells the minimum has strictly increased. This allows the check to continue independently of the unknown subsequent digits of the removed cells. At depth 4 the recursion may be stopped, and the case then remains.

### Enumeration at a fixed minimum

The code `Cone` enumerates the mutually exclusive types of positions of the valuations relative to m/2, without bounding the exponents themselves above. In the remaining graph let L be the set of the letters with λᵢ < m/2. It is an independent set, loops being forbidden too. Its equal valuations are grouped into levels ordered from the smaller valuation to the larger. The last level has number 1, the last but one number 2, and so on. `lowsets` enumerates all such ordered independent levels.

A letter of L at level h is assigned the code −h. A letter j outside L that is adjacent to L has the lower bound βⱼ = m−min λᵢ, where the minimum is taken over its neighbours in L. The code q[j] is the number of the level of the neighbour with this smallest valuation. It is positive. The other letters form M; they have code 0 and bound m/2. For every letter outside L there are two variants.

* If the valuation attains the bound, we take its nonzero sign. This is the set `act` for positive codes and `mid` for zero codes.
* If the valuation is strictly greater than the bound, the leading coefficient is set to 0.

The codes order all the attained valuations and bounds. The leading edges are exactly the edges with opposite codes and two nonzero coefficients. First `lowsigns` and `middle` enumerate the signs in L and the coefficients among 0, ±1 in M. The signs of the other letters enter linearly and are obtained by solving a system with the columns of D eliminated. The whole kernel is enumerated. At least one leading edge is required. At the first step the common sign can be chosen arbitrarily because the quadratic terms are homogeneous. In the check of the next digit below this is taken into account for the terms of odd degree.

After m is increased, the old levels of L remain an initial segment of the new levels, in the old order. All former letters of `mid` form the next level as a whole, since these are all the letters with valuation exactly m/2. From the equalities and strict inequalities between the attained valuations the relations `eq`, `pre` and the known signs are remembered. If the valuation of i was known earlier and that of j strictly exceeded its bound, which is not less than the valuation of i, then λⱼ > λᵢ is remembered. At the following steps only explicit violations of these relations are excluded. In particular, a predecessor of a letter i, or a letter equal to it, cannot have a valuation strictly above a bound that is already not less than the attained valuation of i. These restrictions do not require the distances between neighbouring levels to be known in advance.

### Additional checks at the first step

If for every cell its leading sum vanishes separately, one can pass to the projection at once. Otherwise, when D is empty, an additional check is made in `lift`.

**If L is empty.** Then m is even and `mid` is nonempty. For the first chosen letter z its sign is normalised to +1. Take τ = X_z and Yᵢ = Xᵢ/τ, so that Y_z = 1 and τ is a multiple of 3. All Y are integers in 3-adic arithmetic. The reduction of Y modulo 3 equals the vector a of the chosen coefficients. Substitute into the system and divide by τ². This gives the polynomials

    H(Y,τ) = Q(Y) + τ C(Y) + τ² F₄(Y) + ⋯

with the homogeneous parts of the original equations. Their Jacobian at the point (a,0) consists of the eight derivatives of Q with respect to the variables Yᵢ, i ≠ z, and the column C(a).

If Q(a) = 0 exactly and the rank of all nine columns mod 3 equals 9, then (a,0) is the only lifting, which requires τ = 0 and is impossible. If the eight columns of derivatives are independent mod 3, `mid` contains at least two letters and H(a,τ) vanishes identically in τ, then for every fixed τ divisible by 3 the only lifting of Y is a. Then Xᵢ = 0 for some i, or all Xᵢ take at most the two values ±τ. Both variants are impossible. In the other cases the lifting up to modulus 81 is checked.

**How the lifting is checked.** For polynomials F with integer coefficients at a point x with F(x) ≡ 0 mod d, where d = 3, 9 or 27, a correction x + d·u must satisfy J u ≡ −F(x)/d mod 3. The matrix J is the same modulo 3 along the whole path. The procedure `Chart` enumerates the corrections over a basis of the kernel and checks the existence of a lifting at all three steps. The limit of 48 evaluations per run of `Chart` merely leaves the branch when it is exceeded. In the branch m = 0 the original equation and the fixed prime three are used. In the branch m > 0 with L empty, H is computed. For a word the product over the current prefix has the form 1 + τs + τ²v. Multiplying by 1+τy we update v ← v(1+τy)+sy and s ← s+y. This avoids division when τ = 0.

**If L is nonempty.** A necessary condition for the digit after the leading one is checked, that is, after the original system is divided by 3ᵐ, modulus 9 is taken as well. For the letters of L and their neighbours the scales are 3^λᵢ and 3^βⱼ respectively. For M with even m the scale is 3^(m/2). The derivatives of the leading products with respect to these normalised variables form the matrix `jac`. For odd m there are no attained bounds in M and the derivatives inside M are zero. The free next digits contribute to the system mod 3 an arbitrary vector of the image of `jac`.

First, for every edge with opposite codes we take the ordinary integer product of the chosen coefficients 0, ±1. The vector of sums over the columns v(c) is a multiple of 3. Its quotient by 3 has to be corrected by the contributions of the terms of valuation m+1. All possibilities are listed below. Superfluous combinations may be accepted, since the task is only to reject.

1. Between L and its neighbours, a contribution beyond the derivatives may come from the edges to the neighbouring level if the valuations of the levels differ by exactly one. All edges for one gap enter simultaneously. The array `gap` collects these sums, and adding or skipping each of them is enumerated.
2. For even m, edges from `mid` to the attained letters with code 1 are possible in addition, if the nearest lower level is at distance one from m/2. Zero and this common contribution `even` are tried.
3. For odd m, two valuations not smaller than m/2 give the sum m+1 only if both equal (m+1)/2. Among the neighbours of L this is possible only for the attained letters with code 1, and then either for all such letters or for none. In M any subset with such valuations and all its signs are enumerated. All edges on the chosen letters are summed, including loops.
4. In a triple with ordered valuations x ≤ y ≤ z we need x+y ≥ m, so x+y+z = m+1 gives z ≤ 1. Only (0,1,1) for m = 1 and (1,1,1) for m = 2 remain. In the first case the leading codes are −1,+1,+1; in the second all are zero and attained. The contributions correspond to `c1` and `c2`. Because of the free common sign, both orientations and the absence of a contribution are tried. For degree four or higher an excess of valuation of at least two is unavoidable, since a cell has at most one position of valuation zero.

The branch is kept for the projection if at least one total residue lies in the image of `jac`.

## Check of the input and of the ranges

On every line the total length of the words is 11. The longest cell has length at most 7, since at most one of the other five is empty. In `tangent` the sums of signs on a cell therefore lie between −7 and 7 and, after 8 is added, fit into four bits. The array of 512 elements in `lift` is sufficient, since there are at most eight gaps between nine levels. The ordinary integer sums in `Chart` are computed modulo 81, and the intermediate values fit into the type int. No floating-point rounding is involved in any decision.

## Reproduction

Under Linux with g++, in the folder of this filter, run `bash run.sh path/to/grids`. By default `../grids` is expected. The script checks the number of input lines and compares the output with `left3`. The same order of the input arrangements is required. The separate command after compilation is

    ./chart 301225 < ../grids > actual3 2> actual3.log

In `log3` the first line contains the numbers of calls for every depth of projection. The second states for which reason the program first kept a scheme, and how many schemes are excluded. These categories need not be mutually exclusive properties of the schemes themselves.

| Result | Number of schemes |
|---|---:|
| Input | 301 225 |
| Kept at depth 4 | 340 |
| Kept in the sign branch without a fixed prime three | 5 567 |
| Kept in the branch with a fixed prime three | 11 453 |
| Kept at the other stops of the projection | 5 027 |
| Excluded | 278 838 |
| Kept in total | 22 387 |

The whole check took about 71 CPU seconds on the original machine. Combined with the list `left2` of the binary filter, 17 009 schemes remain. The intersection of the two lists of original numbers is obtained by the command

    awk 'NR==FNR{x[$1]=1;next} $1 in x' ../left2 left3 >both

## Tightening on the 22 387 remaining schemes

The command `bash run-tight.sh path/to/grids` repeats the check with `tight.cpp` on the schemes of `left3`. We return to the original line numbers in `left3t`. Only two additional checks in the branch m = 0 are applied. The two sources can be compared by the command `diff -u chart.cpp tight.cpp`.

### Unique lifting for u_z = 3

If the rank in the eight other variables equals eight mod 3, there is at most one correction at every next step. `exact3` carries out the steps up to modulus 3¹². The absence of a correction excludes the branch. Otherwise, for every coordinate we try to find a rational value with the same residue whose numerator, in absolute value, and positive denominator are at most 32. The denominator is not divisible by 3.

A rejection after such a search is made only if all 13 equalities are confirmed **exactly** over the rationals and one of the values found is fractional or smaller than two. Then an exact solution is known, and it is the only one in the given neighbourhood by the uniqueness of the lifting to any power of 3. It does not fit distinct primes. If the fitting or the exact check fails, the branch remains. For the check of the equalities the denominators are removed by multiplying by their common product with multiplicities. One term does not exceed 32¹¹ = 2⁵⁵ in absolute value, and a difference of sums does not exceed 12·2⁵⁵ < 2⁶³. The residues in the lifting are multiplied in a 64-bit type with reduction modulo 531 441 after every factor.

### Additional check of a family at the sign point

`familyQ` uses exponents lying in the kernel of the integer Jacobian over the rationals. As in `tangent`, the rank r modulo 3 equals the rational rank and 0 < r < 9. One can choose integer kernel vectors whose reductions give a basis modulo 3. For this it suffices to solve the system with r pivot variables on a minor invertible mod 3, take the free coordinates to be unit vectors and multiply the solutions by the determinant of the minor.

To check the identity with these exponents, the vectors themselves need not be built. Two words give the same monomials in the parameters if and only if the difference of their exponents lies in the row space of the Jacobian over the rationals. This is equivalent to the rank not changing when such a difference is added to the rows. For the extended matrix the earlier Hadamard bound still holds, since the additional coordinates do not exceed two in absolute value. The classes can be compared exactly by reduction modulo the large prime 1 000 000 007. When each pivot column is processed, one and the same linear elimination is applied to all words, including the scaling when the element to be removed is zero. Equality of the remainders is equality of the classes modulo the row space. Then the integer sums of signs over every group are checked, as for the original family. If the identity holds, the argument on unique factorisation excludes the branch.

### Result of the tightening

On the 22 387 schemes a further 8 073 were excluded. 14 314 of the 301 225 original schemes are kept. The tightening took about three CPU seconds. Combined with the list of the binary filter, 9 992 schemes remain. The intersection command uses the original line numbers

    awk 'NR==FNR{x[$1]=1;next} $1 in x' ../left2 left3t >botht
