# 2-adic exclusion of six schemes

Six schemes of the profile 333333 were not closed by integer certificates: one order of the primes remained in each.

| Part | Number of the scheme in the part | Order without a certificate |
| --- | ---: | --- |
| b16 | 49 | 1 5 8 6 2 7 9 10 4 3 0 |
| b25 | 29 | 5 2 1 4 7 8 9 3 10 6 0 |
| b43 | 72 | 7 10 1 5 8 2 6 0 3 4 9 |
| b57 | 75 | 8 2 0 7 1 5 6 9 3 10 4 |
| b64 | 45 | 2 9 1 5 3 10 8 0 4 7 6 |
| b78 | 67 | 2 3 6 10 0 9 7 8 5 1 4 |

Here each of these schemes is excluded as a whole: there are no eleven pairwise distinct primes p₀,…,p₁₀ for which the sums of all 14 lines are equal. The order of the primes, the sum and the product are not restricted. For this reason the files `.fin.xz` have the record `["two_adic"]` for these six orders.

To reproduce, run `bash run.sh` in this folder. Only Python 3 with the standard library is needed. The `assert` checks must be enabled. All computations are exact: integers and fractions, with no numerical solvers. The program `tacheck.py` checks the certificates `bNN_J.json.gz` and prints one line `OK` per scheme; one scheme takes about a minute. The lines of the excluded schemes are written to `../work/two_adic.ok`. The module `validate.py` accepts a record `["two_adic"]` only if the line of the scheme of this order is in that file. The variable `TWO_ADIC_JOBS` sets the number of parallel processes.

## Setting

Let zᵢ = pᵢ − 1 and xᵢ = v₂(zᵢ), where v₂ is the exponent of two. Only the following properties are used.

1. zᵢ is a nonzero integer, so xᵢ is a nonnegative integer.
2. xᵢ = 0 only for pᵢ = 2, and then zᵢ = 1. The primes are distinct, so at most one xᵢ is zero and xᵢ + xⱼ ≥ 1 for i ≠ j.
3. If xᵢ = 1, then yᵢ = zᵢ + 2 is divisible by 4. Moreover yᵢ ≠ 0, since pᵢ ≠ −1.
4. If v₂(a) = v₂(b) for nonzero integers a ≠ b, then v₂(a − b) > v₂(b).

The sum of a line equals Σ ∏(1 + zₛ), where the product is taken over the symbols of a cell. The equations D_k = L_k − L₀ = 0, k = 1,…,13, are built by the program from the line of the scheme. Every symbol occurs once on every line, so the constant and linear terms cancel. Monomials of degree two and three without squares remain in D_k.

The **weight** of a monomial c·∏yᵢ for given valuations equals v₂(c) + Σ v₂(yᵢ). If an odd number of monomials of a polynomial with integer coefficients have the smallest weight, its value is not zero: a sum of an odd number of terms of valuation exactly w has valuation exactly w, and the other terms are divisible by 2ʷ⁺¹.

The regions of valuations are given by linear inequalities with integer coefficients. The valuations are integers, so the negation of a condition h ≥ 0 is h ≤ −1. In all checks the inequalities are considered over the rational numbers. This only enlarges the regions.

## Masks

The **edges** are all pairs that occur in the equations. Let m be the smallest sum xᵢ + xⱼ over the edges and T the set of the edges on which it is attained. By property 2 we have m ≥ 1. The program goes through the edges by a depth-first search: an edge either belongs to T, and then xᵢ + xⱼ = m, or does not, and then xᵢ + xⱼ ≥ m + 1. A branch is discarded only if the system together with x ≥ 0 and m ≥ 1 is infeasible. About twenty thousand masks T per scheme remain.

A mask is **closed by one equation** if in some D_k an odd number of edges of T have an odd coefficient, and the weight of every monomial of degree three is at least m + 1 on the region of the mask. The latter is checked by solving a system and takes the case xᵢ = 0 into account. The other pairs have weight at least m + 1 by the definition of T. Then D_k ≠ 0.

A certificate is needed for the other masks. There are 18, 13, 7, 27, 21 and 19 of them in the order of the table.

## The proof tree

A tree refers to a system: variables y₀,…,y_{f−1} with nonzero integer values, equations G in these variables and a region of valuations v₂(yᵢ). A node has one of two forms.

* `["E"]`: the region is empty. The program checks infeasibility.
* `["N", row, M, S0, alternatives, children]`. The row is a polynomial with integer coefficients. It is checked in exact fraction arithmetic that it lies in the linear span over ℚ of the equations G and of the products yⱼ·G, so it vanishes on a solution. The alternatives are integer vectors h₁,…,h_r, each giving a condition hᵢ·(v,1) ≥ 0. The child with number i handles the region "hᵢ ≥ 0 and hⱼ ≤ −1 for j < i". In the remainder, where all hᵢ ≤ −1, the program checks that the number of monomials in S0 is odd, that the weight of each of them equals the weight of M, and that the weight of any other monomial of the row is strictly larger. Each of these statements is the infeasibility of a system. Then the row is not zero, and there are no solutions in the remainder. There may be fewer children than alternatives if the region is already empty after their negations.

The regions of the children and the remainder cover the region of the node by construction.

## Systems

The program builds all systems and splittings itself. A certificate gives only the trees and the choice of the groups.

**Ordinary mask.** The variables are yᵢ = zᵢ and the equations are D_k. The region: x ≥ 0, the sums on the edges of T are equal, the sum on the first edge is at least 1, and on the other edges the sum is larger by at least 1.

**Splitting into A and B.** For ten masks no tree could be built in these variables. Then the region of the mask is divided into two parts.

* *Case A.* All xᵢ ≥ 2.
* *Case B.* The program enumerates the patterns in which every xᵢ is 0, is 1 or is at least 2. A pattern is taken if it is compatible with the region of the mask, contains at most one zero and does not consist of the conditions xᵢ ≥ 2 alone. For every pattern a substitution is made: zᵢ = 1 for xᵢ = 0, zᵢ = yᵢ − 2 for xᵢ = 1, zᵢ = yᵢ for xᵢ ≥ 2. By properties 2 and 3 all yᵢ are nonzero and v₂(yᵢ) ≥ 2. The region of the system is given by these inequalities only.

**The near piece and the far pieces.** A certificate may specify groups: a base b and a set of numbers m. All of them must have the same shift. The near piece: the valuations of all yₘ are equal to the valuation of y_b. The substitution is yₘ = y_b + wₘ. By property 4 we have v₂(wₘ) ≥ v₂(y_b) + 1, and wₘ ≠ 0, since the primes are distinct. The far pieces: for every pair (m, b) and every sign there is a separate system in the original variables with the condition v₂(yₘ) ≥ v₂(y_b) + 1 or v₂(y_b) ≥ v₂(yₘ) + 1. If none of the conditions of the far pieces holds, the valuations in all groups are equal, and this is the near piece.

## A lemma for one leaf

In the scheme b43 no. 72, for the mask T = {04, 05, 45, 46, 56} a leaf of case B remains: x₀ = x₄ = x₅ = x₆ = 1 and the other xᵢ ≥ 2. An exact family of solutions of the equations with p₀ = p₄ = p₅ = p₆ = −1 and arbitrary p₈ passes through it, so the comparison of weights does not work here. The record `{"lemma": "72"}` is accepted only for this mask and this leaf. The statement is checked by the function `lemma` on the equations of the scheme itself.

Let yᵢ = zᵢ + 2 for i in {0, 4, 5, 6} and yᵢ = zᵢ otherwise. Then all v₂(yᵢ) ≥ 2 and yᵢ ≠ 0. Denote t = y₈, denote by w the other ten variables, and let k = min v₂(wᵢ) ≥ 2. The equations G in these variables have degree at most one in every variable. The program checks that G has no monomials depending on t alone. Then G = J(t)·w + R, where all monomials of R have degree at least two in w, and therefore v₂(R) ≥ 2k.

* **k ≥ 13.** For every t ≡ 0 (mod 4) modulo 2¹³ the program finds a 10×10 minor of the matrix J(t) that is not divisible by 2¹³. The determinant modulo 2¹³ depends only on the residue of t. Let M be the corresponding submatrix. From M·w = −R, by Cramer's rule det(M)·wᵢ is divisible by 2²ᵏ for every i. For i with v₂(wᵢ) = k we get k + 12 ≥ 2k. This is a contradiction.
* **k from 2 to 12.** Let w = 2ᵏw′ with a primitive vector w′, and H = G(2ᵏw′, t)/2ᵏ. The program enumerates all solutions of H ≡ 0 modulo 2ʲ⁺¹ with primitive w′ and t ≡ 0 (mod 4), lifting them one bit at a time. Bit 0 is enumerated completely. For j ≥ 1 and a solution Y modulo 2ʲ we have H(Y + 2ʲu) ≡ H(Y) + 2ʲ·Σ uᵢ ∂H/∂yᵢ(Y) (mod 2ʲ⁺¹), so the new bits u form the solution set of a linear system over the field of two elements. All its solutions are enumerated and checked by substitution. For every k the set of solutions becomes empty at the eighth bit at the latest.

## Exact check of the systems

The module `exactlp.py` solves systems of rows r·(x,1) ≥ 0 and r·(x,1) = 0 by the simplex method in integers. Every answer is checked independently of the course of the method.

* "Feasible": an integer vector π with a positive last coordinate is presented for which π·r ≥ 0 on every row and π·r = 0 on the equalities.
* "Infeasible": multipliers, nonnegative for the inequalities, are presented with which the sum of the rows equals (0,…,0,−d) with d > 0.

The check of both kinds of evidence is built into the module and is performed at every call. All prunings of branches, empty nodes and comparisons of weights rely only on the answers "infeasible".

## The certificate

A file `bNN_J.json.gz` contains an object with the fields:

* `line`: the line of the scheme in the format of `work/bNN.raw`;
* `plain`: the trees of the ordinary masks; the key is the sorted list of the edges of T in JSON notation;
* `stuck`: for the masks with a splitting, `A` and a dictionary `B` over the patterns of case B, where 0, 1 and 2 mean xᵢ = 0, xᵢ = 1 and xᵢ ≥ 2. Every piece has the form `{"tree": …}`, `{"groups": …, "near": …, "far": …}` or `{"lemma": "72"}`.

The program requires a certificate for every mask not closed by one equation and for every pattern of case B. Superfluous records are not read.

## Result

| Scheme | Masks | With a certificate | Systems | Nodes | Empty nodes |
| --- | ---: | ---: | ---: | ---: | ---: |
| b16 no. 49 | 19 777 | 18 | 42 | 8 228 | 3 705 |
| b25 no. 29 | 20 973 | 13 | 13 | 1 237 | 879 |
| b43 no. 72 | 21 341 | 7 | 11 | 555 | 97 |
| b57 no. 75 | 21 813 | 27 | 98 | 11 604 | 5 046 |
| b64 no. 45 | 21 347 | 21 | 84 | 9 851 | 2 669 |
| b78 no. 67 | 19 179 | 19 | 19 | 709 | 308 |

The trees were built by a separate generator with the library cddlib, which is not part of the package. The first check of the same trees was done by another program with the solver HiGHS and gave the same numbers of masks, nodes and empty nodes. `tacheck.py` uses neither the generator, nor cddlib, nor HiGHS. The program `mkcert.py` assembles the files `work/bNN.cert.gz` for the six parts and does not take part in the check.
