# Products with the two primes 2 and 3

**Result.** Up to multiplication of all entries by a common number, there are only finitely many solutions of enigma 6a whose entries are all of the form 2^i·3^j. The proof gives no bound for them and does not show that there are none. Independently of this, the exponents of 2 and 3 in P are bounded in terms of each other, and the exponents of the entries are bounded in terms of the ratio of the largest to the smallest entry.

| Statement | Uses |
|---|---|
| Theorem 1: a large gap in the exponents splits the square into two halves of 18 cells | the [lemma on parts](../parts/README.md) |
| Theorem 2: there are no halves for the primes 2 and 3 | Proposition 5.2 of Bajpai and Bennett, and the computations of this folder |
| Theorem 3: 2^a ≤ (6·3^b)^1020 and 3^b ≤ (6·2^a)^1020 for P = 2^a·3^b | Theorems 1, 2 |
| Theorem 4: finiteness | the lemma on parts, Theorem 2, and Evertse's theorem on S-unit equations |
| Theorem 5: exponents of the entries at most 170·log(6ρ) | the lemma on parts, Theorem 2 |

**External results.**

* P. Bajpai, M. A. Bennett, *Effective S-unit equations beyond 3 terms: Newman's conjecture*, [arXiv:2308.05162](https://arxiv.org/abs/2308.05162), Proposition 5.2: the complete list of the 62 primitive solutions of u₁+u₂+u₃+u₄ = 0 in numbers ±2^α·3^β without vanishing subsums. The authors collect it from theorems of Tijdeman and Wang, Skinner, Wang, and Brenner and Foster. These sources were not checked here.
* J.-H. Evertse, *On sums of S-units and linear recurrences*, Compositio Math. 53 (1984): for a fixed finite set of primes and fixed n, the equation u₁+…+u_n = 0 in S-units without vanishing subsums has finitely many solutions up to a common factor.

**Notation.** The entries are x_c = 2^{A_c}·3^{B_c}, and the greatest common divisor of all entries is 1, so min A = min B = 0. The equality of the products means that A and B have equal line sums, denoted a and b; thus P = 2^a·3^b. A *part* is a set of cells, neither empty nor the whole board, whose numbers have the same sum on all 14 lines. By the lemma on parts it has 13 to 23 cells. A *half* is a set of 18 distinct numbers 2^i·3^j placed with three in every row and every column of the board, all twelve line sums being equal.

## Theorem 1. A split is uniform

For Theorem 1 the primes 2 and 3 may be replaced by any two primes p, q; the proof is written for this case, with x_c = p^{A_c}·q^{B_c} and P = p^a·q^b. Two consecutive values θ < θ′ of A form a *large gap* if p^{θ′−θ} ≥ 6·q^b.

**Theorem 1.** Either p^a ≤ (6·q^b)^1020, or A has a large gap and each of the two sets {A ≤ θ} and {A ≥ θ′} has exactly three cells on each of the 14 lines.

*Proof.* **A large gap gives a part.** Let F = {A ≤ θ}. For two lines the difference D of the sums of F on them is minus the difference of the sums of the complement, so it is divisible by p^{θ′}. Every number of F is at most p^θ·q^b, and equality holds for at most one cell, so |D| < 6·p^θ·q^b ≤ p^{θ′}. Hence D = 0 and F is a part. There is at most one large gap, since two of them would give three disjoint parts with at least 39 cells.

**No large gap.** Then A has at most 36 values and at most 35 gaps, so p^{max A} ≤ (6q^b)^35. As a ≤ 6·max A, we get p^a ≤ (6q^b)^210.

**One large gap.** Let F and F′ be the two parts, with k + k′ = 36 cells. The gaps inside them are not large, so p^θ ≤ (6q^b)^{k−1} and p^{max A−θ′} ≤ (6q^b)^{k′−1}. Let n(L) be the number of cells of F′ on the line L. Both parts meet every line, so 1 ≤ n(L) ≤ 5.

Suppose n(L) > n(L′) for two lines. The sum of A on L is at least n(L)·θ′, on L′ at most n(L′)·max A + (6−n(L′))·θ. Both are equal to a, and n(L′) ≤ 4, so

    θ′ ≤ (n(L)−n(L′))·θ′ ≤ n(L′)·(max A−θ′) + (6−n(L′))·θ ≤ 4·(max A−θ′) + 5·θ.      (*)

Hence max A ≤ 5·(max A−θ′) + 5·θ, so p^{max A} ≤ (6q^b)^{5(k+k′−2)} = (6q^b)^170 and p^a ≤ (6q^b)^1020.

If n(L) = n is constant, then k′ = 6n lies between 13 and 23, so n = 3. ∎

## Theorem 2. There are no halves for 2 and 3

**The four-term equation.** Let c be a cell of a half, {c, x₁, x₂} its row and {c, y₁, y₂} its column. Then x₁+x₂ = y₁+y₂ with four distinct numbers, and no subsum of x₁+x₂−y₁−y₂ vanishes. By the cited proposition the equation is a multiple of one of 25 primitive ones, whose terms have exponents of 2 at most 9 and exponents of 3 at most 5. `fourterm.py` finds the same 25 equations by an independent enumeration up to 2⁴⁰ ([fourterm.log](fourterm.log)).

Call two cells of a half close if they occur together in such an equation. Two cells on one line are close, through the third cell of the line. A cell in the row of c and a cell in the column of c are close. The exponents of 2 in close cells differ by at most 9, those of 3 by at most 5. Put M = 2⁹·3⁵ = 124 416.

**Bound.** Divide the numbers of the half by their greatest common divisor. There are 297 200 placements of 18 cells with three in every row and column. `placements.py` shows that in 297 000 of them any two cells are joined by at most two steps between close cells. Then the exponents lie between 0 and 18 and between 0 and 10, and all numbers are at most M².

The other 200 placements consist of two 3×3 blocks. In a block any two cells are close. So the numbers of block i are gᵢ times numbers without a common divisor that are at most M, and the line sums of these numbers, σᵢ, are less than 3M. We have g₁σ₁ = g₂σ₂, and gcd(g₁,g₂) = 1. Therefore g₁ divides σ₂ and g₂ divides σ₁, and all numbers are less than 3M².

**Search.** The twelve lines of a half are twelve triples with the same sum, and each of the 18 numbers lies in two of them. `halves.py` takes all 426 numbers 2^i·3^j ≤ 3M² = 46 438 023 168 and their 12 794 200 triples, groups the triples by their sum, and repeatedly removes the numbers that lie in fewer than two triples of the group. At most 7 triples with 10 numbers remain for any sum ([halves.log](halves.log)). So there is no half. ∎

## Theorem 3. The two exponents of P bound each other

**2^a ≤ (6·3^b)^1020 and 3^b ≤ (6·2^a)^1020.**

*Proof.* Otherwise Theorem 1, for (p,q) = (2,3) or (3,2), gives a part with three cells in every row and column and equal sums, that is, a half. This contradicts Theorem 2. ∎

## Theorem 4. Finiteness

**There are finitely many solutions of enigma 6a with entries 2^i·3^j and greatest common divisor 1.**

*Proof.* For two lines L ≠ L′ the sum of x_c over L \ L′ minus the sum over L′ \ L is zero. Split the terms of each of these equations into *blocks*, that is, minimal nonempty subsets with vanishing sum. Join two cells by an edge if they lie in a common block of some equation, and consider the connected components of this graph on the 36 cells.

*Components are parts.* Every block lies in one component. So for a component K and any two lines the terms in K have the sum zero, and the sums of K on the two lines are equal. If K is not the whole board, it is a part and has at least 13 cells. Hence there are at most two components.

*Finitely many shapes.* By Evertse's theorem the blocks, up to a common factor, belong to a finite set that does not depend on the square. So the ratio of two joined entries takes finitely many values, and so does the ratio of any two entries of one component. If there is one component, the condition on the greatest common divisor leaves finitely many squares.

*Two components.* The numbers are g·f on K and g′·f′ on K′, where f and f′ belong to finite sets of arrays with greatest common divisor 1, and gcd(g,g′) = 1. So g and g′ are determined by u = g′/g. Let n(L) be the number of cells of K′ on L, and π(L) the product of the numbers f and f′ on L. The equality of the products on L and L′ gives u^{n(L)−n(L′)} = π(L′)/π(L). If n is not constant, u is determined by f and f′, and there are finitely many squares. If n is constant, then |K′| = 6n lies between 13 and 23, so n = 3 and K is a half, contradicting Theorem 2. ∎

Evertse's theorem gives no bound on the size of the solutions, so Theorem 4 does not lead to a finite search.

## Theorem 5. Entries of comparable size have small exponents

**Lemma.** Take the equation of two lines, that is, the cells of their symmetric difference with the signs ±1. Let θ < θ′ be consecutive values of A among these cells, Lo the set of those with A ≤ θ, Hi the set of those with A ≥ θ′, and σ the signed sum over Lo. If σ ≠ 0, then

    2^{θ′−θ} ≤ 6·max(Lo) / min(Lo),

where max and min refer to the numbers in the cells. The same holds for B and the prime 3.

*Proof.* Since σ is minus the signed sum over Hi, it is divisible by 2^{θ′}. Let β be the least value of B on Lo. Then σ is divisible by 3^β. A cell of Lo with B = β has the number 2^A·3^β with A ≤ θ, so 3^β ≥ min(Lo)/2^θ. On the other hand |σ| is at most the sum of the terms of one sign, that is, at most 6·max(Lo). Together 2^{θ′}·min(Lo)/2^θ ≤ |σ| ≤ 6·max(Lo). ∎

**Theorem 5.** Let ρ be the ratio of the largest to the smallest entry. Then

    max A ≤ 170·log₂(6ρ)   and   max B ≤ 170·log₃(6ρ).

*Proof.* Put g = log₂(6ρ), and let θ < θ′ be consecutive values of A on the board with θ′−θ > g. By the lemma, in the equation of any two lines the signed sum over the cells with A ≤ θ is zero; this is clear if there are no such cells or only such cells. So {A ≤ θ} is a part, and there is at most one gap greater than g. Without such a gap max A ≤ 35g. With one gap the parts have k and k′ cells, θ ≤ (k−1)g and max A−θ′ ≤ (k′−1)g. If the numbers of cells of the upper part on the lines are not all equal, inequality (*) gives max A ≤ 5(k+k′−2)g = 170g. If they are equal, the parts are halves, contradicting Theorem 2. The proof for B is the same with the prime 3. ∎

For example, if no entry is more than 1000 times another, then max A ≤ 2133 and max B ≤ 1346.

## What is not proved

* It is not proved that no such square exists. The search in [twoprime](../twoprime/README.md) shows P > 10¹⁸ and S > 50 000 for them.
* Theorems 2 to 5 are stated for the primes 2 and 3 only. For another pair one would need the complete solution of the four-term equation.

## Reproduction

    python3 fourterm.py      # one second or less
    python3 placements.py    # about half a minute
    python3 halves.py        # about a minute and a half, needs NumPy
