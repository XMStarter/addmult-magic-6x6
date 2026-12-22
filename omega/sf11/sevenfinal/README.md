# Eleven primes, the number 1 and seven triple products

Here P is a product of 11 distinct primes. Among the 36 cells there are the number 1, one cell for each of the 11 primes, 17 products of two primes and 7 products of three primes (triples). The check imposes no upper bound on the primes, on the sum or on the product.

Of the 7 402 schemes of this profile in the catalogue `sf11/catalog`, the preceding binary and ternary filters left 2 494. The file `grids` contains exactly these 2 494 schemes with the header 11 in every line. The numbers here are counted from one in the order of this file. The symbols 0,…,9,A denote the primes and the sign `_` denotes the number 1. All 14 lines are included from the beginning of the check. On every line all 11 symbols must be present exactly once, and all 36 cells must be different as monomials.

**All 2 494 schemes passed on are excluded.** Of the 99 552 499 200 original orders, the successive comparison of pairs of lines left 29 795 391. The first set of certificates excluded 29 687 299 orders by one combination and 58 646 more after a splitting. Exact polynomial certificates are checked for the other 49 446. The accelerated check processed 45 342 ordinary records, and 4 104 records are additionally checked in Python. Together with the preceding two filters this excludes the whole profile of 7 402 schemes.

## Reproduction

Run `bash run.sh` from this folder. For an additional comparison with the list passed on by the preceding binary check, give a single argument with the path to its folder. It must contain the files `input` and `joint.ids`.

    bash run.sh ../seven

Bash, GCC with C++20 support, GMP with the C++ headers, Python 3 with enabled assert checks and gzip are needed. A linear programming solver is not required for the check. The package in this folder certifies only the conclusion for `grids`. To combine it with the other schemes, the preceding proofs for the binary and ternary filters are required.

## Order of the primes and comparison of the lines

The program `order.cpp` builds the orders of the symbols in decreasing order of the corresponding primes. Before every order it writes the index of its scheme. Let q₀ > … > q₁₀ denote the primes in the chosen order. Introduce Xᵢ = qᵢ − 1. When the sums of the lines are expanded, the parts 6 + ΣXᵢ coincide. There remain the terms XᵢXⱼ over all pairs of letters that fall into one cell, and for every triple also the product of its three Xᵢ. Denote by H(U) the number of pairs of the given line that are contained entirely in U. For two nested initial segments U ⊆ V the expression

    H(U) + H(V) − H(V ∖ U)

is the coefficient of the corresponding two gaps Xᵢ − Xᵢ₊₁ (the last gap is X₁₀). For equal segments it is twice the coefficient of the square. All gaps are strictly positive. To compare two lines, a common triple is cancelled if there is one. If after that both sides have triples and at least one side has more than one, the comparison is skipped. Otherwise W(U), the number of letters of the triples of the line in every initial segment, is compared too. If each side has exactly one triple left, domination of all W means a coordinatewise comparison of the sorted letters of the two triples. If all remaining triples are on one side, the sign of their difference is known from W on the full segment. Thus the quantities compared must give differences of both signs for every pair of lines checked. The differences cannot all be zero, since the nonempty groups of letters of a line and its single letters are uniquely recovered from the pairs inside the cells, and all 36 monomials are distinct.

In `order.cpp` the masks `val(U,V)` mark the signs for this pair of segments. The signs from W are included for U=V. The mask `fut(U,V)` additionally includes all `fut(U,V∪{i})` for i outside V. If U=V, all `fut(V∪{i},V∪{i})` are added too. The table is computed in decreasing order of V. For the chain of segments already chosen, all signs `val` on its pairs are accumulated. Every future pair either has its first segment U already in the chain and is therefore covered by `fut(U,V)` for the last current V, or has both segments larger than V and is therefore covered by `fut(V,V)`. If, with this union taken into account, the required sign is still missing for some necessary comparison, the remaining order cannot be completed. This early check is carried out on the first 64 pairs of lines. The other 27 are checked after a complete order is built. A pair of nested subsets is encoded by 11 ternary digits. The values of H are bounded by 22 and those of W by 11, so even differences of three such differences fit into a signed byte in the comparison. The bits of the seven triples are encoded in 32-bit masks.

## Shift of the gaps

For all remaining orders

    b = (21,19,17,15,13,11,9,7,5,3,2),
    qᵢ = bᵢ + uᵢ + … + u₁₀,    uᵢ ≥ 0

apply. Indeed, q₁₀ ≥ 2, the last difference is at least one, and the other differences are at least two, since both quantities compared are odd.

Denote the full sums of the lines by F₀,…,F₁₃ in the order "rows, columns, the two diagonals". From a set of 12 numbers we form the weights v on the lines 1,…,10,12,13, put v₁₁ = 0 and take v₀ equal to minus the sum of the numbers. For equal sums v·F = 0. It suffices to prove v·F > 0 using the nonnegativity of all u and a strictly positive constant term. This admits the cases of zero gaps after the shift.

The first file `proof2.gz` has one line per order. In the simplest case this is 12 integer weights. The constant, linear and quadratic parts are checked directly. The remainders of the triples are

    Rᵢⱼₖ = (qᵢ − bᵢ)(qⱼ − bⱼ)(qₖ − bₖ) ≥ 0.

If the sorted indices of a triple A are coordinatewise not larger than those of B, then R_A ≥ R_B. For any positive threshold t the set of the triples with R ≥ t is closed upwards under this domination. It is checked that the sum of the weights of the cells over every upward closed set is nonnegative. The weight of a cell equals the sum of the weights of the lines through it. Integrating over t from zero to the maximum of R, we get a nonnegative weighted sum of all remainders.

In a record `[i,j,A,B]` the two regions uᵢ ≥ uⱼ and uⱼ ≥ uᵢ are checked. In the first the substitution uᵢ ← uᵢ + uⱼ is made, where the new uᵢ is a nonnegative difference. In the second the symmetric substitution is made. The domination of the remainders is preserved, since the substitution guarantees nonnegativity for the original variables. A record `null` means that the order is passed on. The program `cert.cpp` checks all proofs and, at the same time, the exact agreement of the orders passed on with the list `left.gz`. For small weights signed 64-bit integers are used, with the bounds written out in the code. GMP is used in the other cases.

## Full expansion

In `proof.gz` every order of `left.gz` gets a separate record with its number, counted from one. The main type of proof is a choice of weights that depend linearly on u. For t₀ = 1 and tⱼ = uⱼ₋₁ with j > 0 the expression

    G = Σⱼ tⱼ (vⱼ·F)

is computed. The number of the order is followed by a list of the nonzero vectors vⱼ, in which every row starts with the index j and contains 12 more integer weights. For the type `quad` the expression Σₐ,ᵦ tₐ tᵦ (vₐ,ᵦ·F) is computed, where the weights are preceded by the indices a and b. The program `check.py` expands the sums and products directly and checks the positivity of the constant term and the nonnegativity of all other coefficients over integers of arbitrary length. For linear weights the degree is at most four, so the exponents of the variables can be encoded by separate digits in base eight. For quadratic weights sorted lists of indices are used. It is checked that all orders are covered completely and without repetitions.

Besides the splitting `["cut",i,j,A,B]` by two gaps, a splitting `["min",A,B]` by the smallest of the primes not yet fixed is possible. If L free values q₀,…,qₗ₋₁ remain, the branch A fixes qₗ₋₁ = bₗ₋₁ and removes uₗ₋₁. The branch B raises bₗ₋₁ to the nearest prime above the current lower bound and uses the differences 2 for the other free values.

## Check that uses integrality

The label `fall` denotes the same polynomial as `quad` and requires a check in another basis. For u₀,…,u₈ we put d = 2, and for u₉ and u₁₀ we put d = 1. In the first case both bounds of the neighbouring primes and the neighbouring primes themselves are odd, so the gap after the shift is even. In any case u is a nonnegative integer multiple of d. With the smallest value fixed, the rule is applied to the remaining gaps only.

We use the falling factorials with this step,

    [u]₀ = 1,   [u]ₖ = u(u−d)…(u−(k−1)d).

Each of them is nonnegative on the admissible u. If some factor is negative, one of the preceding factors is necessarily zero. Hence a positive constant term and nonnegative coefficients of all products of such factorials are sufficient. The program `check.py` multiplies the gaps and the primes directly in this basis. The multiplication uses the identity

    u [u]ₖ = [u]ₖ₊₁ + kd [u]ₖ.

The checking program performs operations with integers only. The pivot columns chosen by the linear programming solver and its result for the dual problem are not needed for the check.

## The fast checking code

The program `affinecheck.cpp` goes through all 49 446 records of the second stage in order. For simple affine certificates with weights of at most 30 decimal digits every multiplication and addition is done with sign in 128 bits. The absolute value of a cell weight is less than 14·10³⁰, the number of contributions to any coefficient is at most 36·12, and every factor in the polynomial of a cell is at most 9261. The resulting absolute value is less than 5.61·10³⁷, which is less than 2¹²⁷. The other records are passed unchanged to `extra.py`, which checks them through `check.py`. If desired, `python3 -B check.py` can be run in addition for a complete repeated expansion of all 49 446 records in Python.

## How the certificates were found

The command `bash search.sh` repeats their search separately in the subfolder `rediscovery`. The implementation is adapted from the method for four and five triples in `many3`. The size of the table of upward closed subsets is increased to 128, and the reserve of columns of the simplex tableau to 224. The program `accelerate.cpp` applies one splitting. In `reuse.hpp` the previous linear combination of the sums is tested directly on the cells. If the remainders of the triples have negative weights, we try to cover them by positive weights of dominating triples. If this fails, the general search is used. In any case all weights written are checked anew in `cert.cpp`, where all closed subsets of triples are considered independently for every order checked.

Then `compact.cpp` finds affine weights. For the other orders it tries additional splittings. For this profile the main search gave 49 155 records of the 49 446, and the refinement 275 more. At the last stage `adapt.py` builds up to 936 vectors of coefficients. There are 12 vectors for each of the 78 monomials of degree at most two in the 11 gaps. They give the columns W. The 144 columns for the affine weights are included first. If after scaling there remains a vector y ≥ 0 with y₀ = 1 and zero scalar product with every chosen column, up to 80 columns with the largest absolute scalar products with y are added to the problem. The solver uses the previous simplex basis. In the approximate variant 0 ≤ y₀ ≤ 1 is taken with minimisation of −10¹⁰ y₀ + Σᵢ>₀ yᵢ.

When the zero optimum is reached, the module `dixon.py` with the subprogram `inverse.cpp` uses the set of active constraints indicated by the solver to recover an integer vector of weights. For this it solves a square system with the right-hand side (1,0,…,0) modulo 32749, lifts the solution through the powers of this number and finds a common denominator of the rational solution. The coefficients chosen are checked every time by an exact expansion of all equations. Reproducing the search requires NumPy and SciPy with the interface `scipy.optimize._highspy._core`. The choice of a particular simplex basis may differ. For the proof it suffices to check the integers written, independently of how they were obtained.

The order no. 5750 is checked by a splitting into q₁₀ = 2 and q₁₀ ≥ 3 with falling factorials in both branches. The order no. 11057 uses such factorials without a splitting. In the repeated search the splitting indicated is chosen for no. 5750 at once. It does not affect the completeness of the check.
