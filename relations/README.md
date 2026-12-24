# Relations between the 14 lines

Two general facts about every solution of enigma 6a. The proofs use no bound on S, P or the entries.

**Notation.** The 36 cells are indexed by c, a line L is a set of six cells, 1_L is its indicator. A *relation* is a nonzero combination w = Σ λ_L·1_L of the 14 line indicators with Σ λ_L = 0. The simplest relations are the differences 1_L − 1_L′ of two lines. A matrix is called *magic* here if its 14 line sums are equal; negative entries and repetitions are allowed.

## 1. At least three changes of sign

**Lemma.** Let x be a 6×6 square of 36 distinct positive real numbers in which the 14 lines have equal sums and equal products, and let w be a relation. Arrange the cells with w_c ≠ 0 in decreasing order of x_c. Then the sign of w_c changes at least three times along this sequence.

*Proof.* Put φ(t) = Σ_c w_c·x_c^t. With the common sum S and the common product P,

* φ(1) = Σ λ_L·S = 0,
* φ(0) = Σ λ_L·6 = 0,
* φ′(0) = Σ_c w_c·log x_c = Σ λ_L·log P = 0.

So φ has at least three real zeros counted with multiplicity: a zero at 1 and at least a double one at 0. The numbers log x_c are distinct and w ≠ 0, hence φ is not identically zero. By Descartes' rule for exponential sums, Σ c_k·e^{μ_k t} with μ₁ < … < μ_n and nonzero c_k has at most as many real zeros, counted with multiplicity, as there are changes of sign in c₁,…,c_n. ∎

The rule is proved by induction on the number of changes. Without a change there is no zero. If the sign changes between μ_k and μ_{k+1}, choose μ between them. The function e^{−μt}φ(t) has the same zeros as φ, and its derivative is e^{−μt} times the exponential sum with the coefficients c_k(μ_k−μ), which has one change less. By Rolle's theorem the derivative loses at most one zero.

**Corollary 1.** For two lines L and L′ the cells of L \ L′ and of L′ \ L, arranged by size, form at least four alternating groups.

**Corollary 2.** If for two lines there are exactly three changes, then the line that contains the largest cell of the symmetric difference has the larger sum of squares and the smaller sum of reciprocals.

*Proof of 2.* Let that line be L and w = 1_L − 1_L′. Now φ has no other zeros, the zero at 0 is exactly double, that at 1 is simple, and φ(t) > 0 for large t. So φ > 0 for t > 1, and φ < 0 both on (0,1) and for t < 0. Take t = 2 and t = −1. ∎

The lemma is a consequence of the exact equalities. For a search over sets with exact sum and product it is therefore no filter. It is useful where the equalities are replaced by estimates.

`signs.py` tests both statements on all sets of six numbers 2^i·3^j with a given product. For 2¹²·3⁷ there are 7215 pairs of sets with equal sums, for 2¹³·3⁹ there are 44 875; no violation occurs, and the value three is attained.

## 2. The lattice of relations is saturated

**Proposition.** Let W be the lattice spanned by the differences of the line indicators in ℤ³⁶. It has rank 12, and if n·u ∈ W for an integer vector u and an integer n ≠ 0, then u ∈ W.

*Proof.* The sum of the rows equals the sum of the columns, so the 13 differences 1_L − 1_L₁ have rank at most 12. `lattice.py` finds 12 of them and 12 cells for which the 12×12 determinant is −1, see [lattice.log](lattice.log). So these 12 differences are independent and span W: the remaining one is a rational combination of them, and by Cramer's rule in these cells the coefficients are integers. The same argument shows that an integer vector u with n·u ∈ W is an integer combination. ∎

Consequences:

1. **Integer magic matrices.** Arbitrary integers in the 24 cells listed in lattice.log extend in exactly one way to an integer magic matrix.
2. **The torus.** The nonzero complex 6×6 arrays x with equal line products form a connected torus of dimension 24, since they are the homomorphisms from the free group ℤ³⁶/W to ℂ*. Every such x is exp(m) entry by entry for a complex magic matrix m.
3. **Roots of unity.** If the entries of such an array are n-th roots of unity and ζ is a primitive one, then x_c = ζ^{m_c} for an integer magic matrix m.
4. **Characters.** Let q be prime and χ a multiplicative character modulo q of order q−1. For entries prime to q, the equality of the products of χ over the 14 lines says exactly that the discrete logarithms of the entries form a magic matrix modulo q−1. By the proposition every magic matrix modulo q−1 is the reduction of an integer one. So this condition alone excludes nothing beyond the fact that the products are congruent modulo q.
5. **Factorisation of the product equations.** The equation x^{u⁺} = x^{u⁻} with u ∈ W splits into factors over a cyclotomic field only if u = n·u′ with n > 1. Then u′ ∈ W, and for arrays with equal products only the factor x^{u′⁺} − x^{u′⁻} vanishes. Splitting the equations in this way gives no new condition.

Points 3 to 5 explain why roots of unity, characters and factorisation in cyclotomic fields, applied to the product conditions only, do not lead to an obstruction.

## Reproduction

    python3 lattice.py
    python3 signs.py 12 7
    python3 signs.py 13 9

All arithmetic is exact. Each command takes at most a few seconds.
