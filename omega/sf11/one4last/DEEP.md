# Lifting from a neighbourhood of a sign centre

This step in `deep.cpp` continues the check of the regions modulo 4. For D={i : xᵢ=1}, with all xᵢ≥1, put a=−2·1_D. We have z=a+y, where the yᵢ are divisible by 4. The expansion is built directly for all 12 original polynomials F. They express the equalities of the sums on the rows, the columns and both diagonals.

First we try the cheap check from `THEORY.md`. If it is not sufficient, we exclude the region by deep lifting. For F(a)≠0 it suffices to substitute y=4u, where u may be even in all coordinates. If F(a)=0, then y=0 contradicts the positivity of z. Write y=2ᵏu with k≥2 and at least one odd coordinate of u.

To increase the precision we reduce F(a+y) by integer linear combinations, cancelling the common divisor of the rows. We prefer the lowest degree of the monomial, then the smallest valuation of the coefficient. This is implemented by the weight 64·degree+valuation, since only coefficients with valuation up to 56 are admissible. In every nonzero row R(y)=∑ bₘ yᵐ the pivot term p has the minimal degree and the minimal valuation among the terms of this degree. For every k checked we form

    Hₖ(u) = 2^(−d) R(2ᵏu),    d = minₘ (k·|m| + v₂(bₘ)).

This is a polynomial with integer coefficients. We check it modulo 32, that is, with a precision of L=5 bits. To cover all k≥2, we choose K≥2 so that for every row and every term of higher degree

    K·(|m|−|p|) ≥ L + v₂(bₚ) − v₂(bₘ).

Then for k≥K the minimum d is attained at p, and Hₖ modulo 32 does not depend on k. Thus the function `Deep::check` checks only K and the numbers 2,…,K−1. For an inexact centre k=2 alone is sufficient.

For every k the function `excludes` finds all residues u modulo 2, skipping the zero one for an exact centre. For every mask it computes the vector of the left-hand sides by summation over subsets. A monomial modulo 2 equals one exactly when its support is contained in the set of the odd coordinates. The Jacobian J is computed by formal differentiation, taking repeated factors into account. For every root r modulo 2ᵇ with 1≤b<5 all its lifts have the form r+2ᵇv and must satisfy

    J(r)v = Hₖ(r) / 2ᵇ   (mod 2).

The sign of the right-hand side is irrelevant. Modulo 2 the Jacobian depends only on the initial residue. Hence the table of the images of all v and the lists of preimages are built once per initial residue. If at least one root remains after the lifts, or a safety limit is reached, this method declines to exclude the region. The absence of roots at all steps k excludes the whole sign class.

In the modular computations the original coefficients are divided by exact powers of two and replaced by residues 0…31. The exponent d of the power of two in the formula for Hₖ does not require forming the number 2ᵈ. The terms with k·|m|+v₂(bₘ)−d≥5 are zero modulo 32 at once. The others get the factor 1, 2, 4, 8 or 16. The bound 2⁵⁶ from `THEORY.md` for storing the coefficients after the elimination of rows is preserved. In the computation of Hₖ there are at most C(16,5)=4368 monomials, the degree is at most 5, and the coordinates and coefficients are at most 31. The sum is bounded by 4368·31⁶ < 2⁴². Signed 64 bits are sufficient for it. The maximal index of the table of preimages does not exceed 4095.
