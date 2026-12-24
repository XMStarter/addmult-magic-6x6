# Three barriers for proofs of impossibility

This folder does not restrict the solutions of enigma 6a. It shows what certain kinds of argument **cannot** prove, because they would also exclude objects that exist.

## 1. The real barrier

**Theorem.** There is a 6×6 matrix R of real numbers satisfying all 28 equations exactly, with all entries greater than 8.2, all pairwise differences greater than 1, and S < 337.12.

*Proof.* The file [point.txt](point.txt) contains an approximate solution with about 40 digits. Twelve entries are fixed at these decimals. The other 24 are the unknowns of 24 equations: 12 differences of line sums and 12 differences of line products. The last column is omitted, since its sum and product follow from the other columns and the rows. `real.py` applies Krawczyk's test in exact rational arithmetic to the box of radius 10⁻³⁰ around the point. It succeeds, so the box contains an exact solution, and the stated inequalities hold in the whole box. ∎

Rounded to three decimals:

|  |  |  |  |  |  |
|---:|---:|---:|---:|---:|---:|
| 76.361 | 40.407 | 57.184 | 12.152 | 19.774 | 131.238 |
| 24.302 | 136.089 | 75.177 | 60.068 | 13.152 | 28.328 |
| 18.774 | 9.336 | 61.069 | 58.184 | 86.652 | 103.101 |
| 119.135 | 65.772 | 22.970 | 15.300 | 91.970 | 21.970 |
| 16.300 | 29.328 | 112.516 | 120.135 | 27.327 | 31.509 |
| 82.244 | 56.184 | 8.200 | 71.277 | 98.240 | 20.970 |

For t ≥ 1 the matrix tR has the same properties and the sum t·S(R). **Consequence:** an argument that uses the 28 equations, inequalities between real numbers, and from integrality only that the entries are at least 1 and differ by at least 1, can neither exclude a solution, nor give an upper bound for S, nor a lower bound above 337.12. The point was found by local optimisation; 337.12 is not claimed to be the minimum.

## 2. The local barrier for numbers 2^i·3^j

Call an arrangement of 36 distinct numbers 2^{A_c}·3^{B_c} without a common divisor a *pseudo-square* if the exponent matrices A and B each have 14 equal line sums. Then the 14 products are exactly equal, and only the sums may differ.

**Proposition B.** For every positive integer N there is a pseudo-square whose 14 line sums are congruent modulo N.

*Proof.* Consider the matrices

    L = 0 1 2 3 4 5     U = 0 1 1 3 5 5     V = 2 0 3 2 4 2
        1 2 0 5 3 4         5 5 0 1 2 2         0 4 4 1 3 1
        4 3 5 0 2 1         2 3 3 0 4 3         2 3 2 5 1 0
        3 0 1 4 5 2         5 0 4 2 2 2         3 1 0 4 2 3
        5 4 3 2 1 0         2 3 5 3 2 0         4 1 1 1 0 6
        2 5 4 1 0 3         1 3 2 6 0 3         2 4 3 0 3 1

L is a Latin square whose two diagonals also contain every symbol. All line sums of U are 15, those of V are 13. U is zero exactly where L = 0, V is zero exactly where L = 1, and the 36 triples (L,U,V) are distinct. Put λ = 6φ(N), A = L + λU and B = λV.

A and B have equal line sums and minimum 0. Since λ ≥ 6, the pair (A,B) determines (L,U,V), so the 36 numbers are distinct. Let 2^k, 3^l and q^e be the exact powers of 2, 3 and of a prime q > 3 dividing N. The number λ is divisible by φ of each of them, and λ ≥ k, λ ≥ l.

* Modulo 2^k an entry vanishes unless L = 0. If L = 0, it is 3^{λV} ≡ 1. Every line contains one such cell, so its sum is ≡ 1.
* Modulo 3^l an entry vanishes unless L = 1. If L = 1, it is 2·2^{λU} ≡ 2, and the line sum is ≡ 2.
* Modulo q^e an entry is ≡ 2^L, and the line sum is ≡ 1+2+4+8+16+32 = 63.

By the Chinese remainder theorem the line sums are congruent modulo N. ∎

`local.py` checks the properties of L, U, V and verifies the congruences directly for several N.

## 3. The approximation barrier for numbers 2^i·3^j

**Proposition C.** For every ε > 0 there is a pseudo-square in which the largest line sum is less than 1+ε times the smallest.

*Proof.* Take the exact real solution R of section 1. The matrix log R has equal line sums. By [relations](../relations/README.md) there are 24 cells whose entries determine a magic matrix, the other entries being fixed integer combinations of them. Since log 2 / log 3 is irrational, the numbers α·log 2 + β·log 3 with integers α, β are dense in ℝ. Approximate the logarithms in the 24 cells within δ by such numbers, and extend α and β to integer magic matrices. The entries of 2^α·3^β then differ from those of R by factors between e^{−Cδ} and e^{Cδ} with a constant C independent of δ. Subtract from each matrix its minimum. This divides all entries by a common number, makes the exponents nonnegative and leaves no common divisor. For small δ the 36 numbers remain distinct, and the line sums agree up to the factor 1+ε. ∎

`approx.py` carries this out with exact integers. With exponents up to 2.7 million the line sums differ by a relative amount of 1.5·10⁻⁶.

## Meaning

For squares of numbers 2^i·3^j, congruences modulo a fixed N together with the exact product conditions do not give a contradiction, and neither do inequalities of finite precision. A proof has to combine divisibility with size. The elementary link is that a nonzero integer D satisfies |D| ≥ 2^{v₂(D)}·3^{v₃(D)}; it is used in [pair23](../pair23/README.md).

## Reproduction

    python3 real.py
    python3 local.py
    python3 approx.py

The programs need only the standard library. The first two take less than a second, the third about 15 seconds.
