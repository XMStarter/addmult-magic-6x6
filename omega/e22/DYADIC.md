# Binary filter on the equalities of the sums

The input of `saturate.cpp` is the file `grids` from the [enumeration by products](README.md). The output `left2` lists the line numbers of the input file, counted from one, for which the following test did not exclude equality of the sums. The check is entirely one-sided. If the search limit is exhausted at some stage, this test does not exclude the branch. A later test may still exclude it.

## 1. From the sums to the nonlinear terms

Denote the nine distinct primes by pᵢ and put Xᵢ=pᵢ−1>0, λᵢ=v₂(Xᵢ). No cell may contain two occurrences of the prime 2. Otherwise a line with this cell contains exactly one even number, and by the parity of the sum every row has one even number. Each of these six cells then contains the factor 4. Merge it into one new symbol. Of the 66 original occurrences of factors 60 remain, although 36 distinct monomials in nine symbols require at least 70−9=61 occurrences. Here we use that there can be at most one number 1 and nine monomials of length one.

Expand every monomial as a product of the 1+Xᵢ with multiplicities. The sums of its constant and linear terms along a line are the same on all 14 lines. The nonlinear terms remain. Join by edges the indices that occur together in one cell. Loops correspond to squares. Put

    m = min(λᵢ+λⱼ) over all edges ij.

We have m ≥ 1. Every term of degree at least three has valuation strictly greater than m, since one letter with positive valuation can be split off, leaving at least one pair inside. Hence, when the nonlinear terms are divided by a number of valuation m and the sums are reduced modulo 2, only the pairs of valuation m matter. A pair in every cell is counted with its multiplicity. The values λᵢ cannot be bounded above in advance. The following change of variables handles them without a bound.

## 2. Groups and scales

All fractions after the change have odd denominators. The words "even" and "odd" for such fractions refer to the parity of the numerator in lowest terms.

Split the indices into three parts.

* N consists of the indices with λᵢ < m/2. It is an independent set of the graph.
* H is the set of all neighbours of N.
* F is the set of the other indices. They have λᵢ ≥ m/2 and no neighbours in N.

The program enumerates all independent N and, on each, all ordered partitions into nonempty groups of equal λᵢ in increasing order. In group j choose the representative with the smallest index. Denote the X of this representative by Bⱼ. Let B₀=1, the groups being numbered from 1. Introduce the variables zⱼ=Bⱼ/Bⱼ₋₁. Every Bⱼ is now written as a product of initial z. Denote the last Bⱼ by B; if N is empty, B=1.

All z after the first are even. The first z is even too, except in the variant in which the corresponding prime equals 2. Then the first group consists of one element and z₁=1 is fixed. Both variants are considered. To an index i of group j there corresponds

    Xᵢ = Bⱼ Uᵢ,

where Uᵢ is odd. For the representative Uᵢ=1, and its place among the variables is taken by zⱼ.

Choose a positive scale D with v₂(D)=m. For i in H let k(i) be the number of the first group of its neighbours in N. Write

    Xᵢ = D Uᵢ / Bₖ₍ᵢ₎.

Since λᵢ + v₂(Bₖ₍ᵢ₎) ≥ m, the denominator of Uᵢ is odd. If Uᵢ is odd, the minimum m is attained exactly on the edges from i to the group k(i), among all edges from i to N. If Uᵢ is even, none of them belongs to the minimum. On the other edges touching H the minimum is impossible.

There are three cases for the choice of D. In the code the last, tenth, variable denotes t.

* Mode 0. If F is empty, all minimal edges go between N and H. Take i with odd Uᵢ, the smallest such index in H, and put D=XᵢBₖ₍ᵢ₎. Now Uᵢ=1 is fixed. We have D=B²t with an even positive t.
* Mode 1. If F is nonempty and m is even, take D=B²t² and write Xᵢ=Bt Uᵢ for i in F. The valuation of t equals m/2−v₂(B)>0. If F has at least one odd Uᵢ, choose the smallest such i and put t=Xᵢ/B, thereby fixing Uᵢ=1. Otherwise any positive power of two of the required valuation can be taken. The minimal edges on F join vertices with odd Uᵢ. If N is empty, at least one such edge is required.
* Mode 2. If F is nonempty and m is odd, take D=2B²t² and Xᵢ=2Bt Uᵢ for i in F. A positive power of two t with exponent (m−1)/2−v₂(B) ≥ 0 will do, including t=1. The code allows both parities of t. There are no minimal edges on F.

These variants of the choice of t are needed to prove that all cases are covered. In the check all positive fractions with the required parity and an odd denominator are allowed, which only enlarges the set of solutions.

After division by D every nonlinear term becomes a monomial with integer coefficients. It suffices to check an arbitrary pair contained in it. For an edge from group j to i in H the quotient contains Bⱼ/Bₖ₍ᵢ₎ with j ≥ k(i). For two vertices of H it contains D/(Bₖ₍ᵢ₎Bₖ₍ₗ₎). For H and F the factor B/Bₖ₍ᵢ₎ takes part, and for two vertices of F the coefficient 1 or 2 remains. All other factors are already monomials with integer coefficients.

## 3. The first digit and the lifting

For every N and every ordered partition of it the parities of U on F are enumerated. In mode 1 this determines the contribution of the minimal edges inside F. For every i in H one parity bit of Uᵢ switches on all minimal edges from i at once. Reducing to the first line by subtracting its sum from the others gives 13 linear equations over the field of two elements. The elimination method `Lin` enumerates all solutions, skipping the absence of minimal edges. By the formulas above all parities of the variables and the fixed ones are known. In every branch the equality of the sums is also checked directly on the substituted monomials.

Let G be the vector of these 13 differences of polynomials, v the vector of residues found modulo 2ʰ for h ≥ 1, and J the matrix of the derivatives of G with respect to the variables that are not fixed, at the given parities, reduced modulo 2. The continuations v+2ʰw correspond to the solutions of the linear system

    Jw = G(v)/2ʰ  modulo 2.

Indeed, the terms of the expansion of order at least two contain the factor 2²ʰ, and minus equals plus in the field of two elements. The matrix J is the same for all liftings of a given set of parities. If the system is inconsistent, the branch drops out. The limit on the number of visits applies to one run of the lifting on one set of parities. If it is reached, this run does not exclude the set.

## 4. Additional polynomial conditions

If the original lifting kept a set of parities, `saturate.hpp` substitutes the fixed ones and merges equal monomials. The matrix of the coefficients of the 13 differences is formed. The columns are ordered first by the power of the scale variable and then by the divisibility of their coefficients by two. Using unit pivots, elimination is carried out by integer row operations. From every resulting equation the common monomial and the common power of two are taken out. Since all ten variables are positive at an original solution, the division preserves the solution. The lifting of section 3 is repeated on the resulting system with the same parities.

## 5. How formal solutions with a nonpositive coordinate are excluded

Sometimes the residues lift to any depth because of a whole family of zeros of G at which some variable is zero or negative. The following lemma suffices to exclude this.

Fix the parities and the fixed ones. Split the other columns of J into basic and free ones so that the basic columns are linearly independent over the field of two elements. If two solutions in fractions with odd denominators coincide in the free variables and in the parities of the others, they coincide completely. Indeed, suppose they coincide modulo 2ʰ. Then the difference of the next bits satisfies the homogeneous system Jw=0. In the free coordinates the difference is zero, hence it is zero in the basic ones too, by independence. Induction gives equality modulo all powers of two, and consequently for the rational numbers themselves.

`tangent2.hpp` looks for an affine map v=A(s), where s are the free variables. For every free column the corresponding kernel vector of J with a single one in the free part is taken first. It is lifted modulo a small power of two through the derivatives at a known approximation. All corrections affect only the basic coordinates. After signed representatives are chosen, these columns still give the identity matrix on the free coordinates and zero on the fixed ones. The constant term of the map is found by subtracting the linear part obtained from the approximation and reducing to signed representatives. Hence the free coordinates of the map equal s, the fixed ones equal 1, and after the original free coordinates are substituted the parities coincide with the given ones.

Two conditions are required simultaneously for the map to be used.

* The equality G(A(s))=0 is checked as an exact polynomial identity. The code expands all monomials and compares integer coefficients in all 14 coordinates.
* In one of the coordinates of the map all coefficients, including the constant one, are nonpositive.

If there were an original solution, we would substitute its positive free coordinates into the map. By the lemma the result coincides with the original solution, but one coordinate is nonpositive. Hence the whole set of parities is excluded, not only the approximation reached. The way the map is found does not matter for correctness. If the map could not be verified, the test keeps the branch.

## 6. Integer implementation

On the checked input data the maximal degree of a cell is five. There are at most five cells of degree three or higher, since the sum of the excesses of the degrees over two is at most five. Hence the original system has fewer than 180 nonlinear terms even before coincidences are merged, and the 13 rows after elimination have fewer than 2 400 terms. An independent set N contains at most six letters. Otherwise, in a graph on nine letters with two possible loops, at most 38−21=17 different pairs would remain, although the board has at least 36−1−9−5=21 cells of degree two. Consequently, after the change of variables and the division by D the degree of a monomial is at most 5·(2·6+3)−(2·6+2)=61. For n groups the more precise bound is 5(2n+3)−(2n+2), which increases with n. For mode 0 the bound is smaller still. Six bits of the machine word are allotted to every exponent.

The lifting uses unsigned 32-bit arithmetic, that is, residues modulo 2³² are taken automatically. The command line for this check requires precision up to 2⁷ only. In the integer elimination, growth of the coefficients beyond 10⁶ keeps the branch. In the expansion of the map the number of terms is limited to 4096 and the absolute value of an intermediate multiplier to 2⁴⁰. Beyond these limits the exclusion by a map is not applied. The coefficients of the map are bounded by 16 in absolute value, and the intermediate products and sums fit into signed 64 bits.

## Reproduction

From the folder with the file `grids` run

    g++ -std=c++20 -O3 -march=native saturate.cpp -o sat
    ./sat 7 110 <grids >left2 2>sat.log

The first parameter sets the depth of the lifting and the second the number of visits per attempt. All unresolved branches go to the output list. An optional third parameter limits the number of input lines and is not used in the full check.

In the full run 301 225 arrangements were considered in 48.11 seconds of CPU time; 179 678 of them were excluded and 121 547 remained. The list [left2](left2) gives the numbers of the remaining lines, counted from one, and the [log](sat.log) contains intermediate totals. Further filters may be applied to these lines only. To obtain the corresponding arrangements in the same order run

    awk 'NR==FNR {k[$1]=1; next} FNR in k' left2 grids >grids_left2
