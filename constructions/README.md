# Known constructions of larger orders do not carry over to order 6

Additive-multiplicative magic squares are known for order 7 and for many orders from 8 on. This folder asks whether the way they were built can give a 6×6 square. **For every construction found in the known squares of orders 7 to 32 that were examined, the answer is no.** The obstructions below are proved. They exclude these constructions, not the existence of a 6×6 square.

Throughout, a square is *semi-magic* if all rows and columns have the same sum and the same product; the entries are distinct positive numbers.

## What was examined

* The 7×7 magic square of Sébastien Miquel (2016) with S = 465, P = 2¹⁰·3⁷·5³·7²·11.
* All 42 squares of orders 8 to 32 in the file [AddMult8_32.xls](http://www.multimagie.com/AddMult8_32.xls) of multimagie.com, by C. Boyer, T. Shirakawa, Su Maoting, and Yu Fuxi, Sun Rongguo and Zhang Guiming. In all of them the entries are distinct and all rows and columns are correct; 33 are magic and 9 semi-magic. The list with the structure of every square is in [sheets.txt](sheets.txt).

| Structure | Sheets | Number | Why it fails for order 6 |
|---|---|---:|---|
| Table A×B; every a and every b once in every row and column | 8sm, 8p, 9sp, 9m, 12, 15, 15., 16, 20sp, 20m, 21, 21., 24, 25s, 25p, 25m, 27sp, 27sm, 28sp, 28m, 30, 32 | 22 | 1 |
| Table A×B, "double mirror" | 10, 10TS, 14, 14TS, 14., 14.TS, 22smTS, 22pTS, 26TS | 9 | 2 |
| Four 9×9 magic squares as quarters | 18sm, 18p | 2 | 3 |
| No structure found | 11TS, 12TS, 13pmTS, 13spTS, 14TS+, 15TS, 17TS, 19TS, 21TS | 9 | nothing to transfer |

Miquel's 7×7 square belongs to the last group. According to the site it was found by a computer search with chosen smooth products. The way Shirakawa's nine squares were found is not published. They use 85–92 % of all divisors of P up to the largest entry and show no table, symmetry, block or cyclic structure, which suggests a search as well; this is an inference, not a fact stated by the author.

## 1. Latin tables

The entries are the n² distinct products a·b with a ∈ A, b ∈ B, |A| = |B| = n, and every row and column contains every a once and every b once. Then the indices of a and the indices of b form two Latin squares, and since every pair (a,b) occurs exactly once, they are orthogonal. By Tarry's theorem (1900) there is no pair of orthogonal Latin squares of order 6. The diagonals are not used.

The general method of Liang, Sun, Ku and Zhu (1992) for orders mn needs m, n ∉ {1, 2, 3, 6}, so it does not reach 6 either.

## 2. The double mirror

Let n = 2p, A = H ∪ (c−H) with |H| = p, and similarly for B with a constant d. In a row the elements of one half of A, either H or c−H, occur twice each, and the two entries with the same a contain b and d−b; in the columns the roles of A and B are exchanged. A row therefore has the sum d·ΣH or d·Σ(c−H), and both kinds of rows occur, since every a is used. Hence all row sums are equal only if ΣH = pc/2. The product of a row is (∏H)²·∏B or (∏(c−H))²·∏B, so ∏H = ∏(c−H).

For p = 3 write the elements of H as c/2+u₁, c/2+u₂, c/2+u₃. The first condition gives u₁+u₂+u₃ = 0. Then

    ∏(c/2+uᵢ) − ∏(c/2−uᵢ) = 2·((c/2)²·(u₁+u₂+u₃) + u₁u₂u₃) = 2u₁u₂u₃.

So some uᵢ = 0, that is, c/2 lies both in H and in c−H, and entries are repeated. For the nine squares of this kind the two conditions on the halves were verified for both A and B.

## 3. Composition of smaller squares

The 18×18 squares consist of four disjoint 9×9 magic squares with common S and P. For order 6 the blocks would be 3×3, 2×2 or 2×3.

**Lemma.** There is no 3×3 array of distinct nonzero numbers whose rows and columns all have the same sum s and the same product q.

*Proof.* The numbers of row i are the roots of t³ − s·t² + αᵢ·t − q, those of column j are the roots of t³ − s·t² + βⱼ·t − q. The entry x in row i and column j is a root of both, so (αᵢ − βⱼ)·x = 0 and αᵢ = βⱼ. Hence all rows are roots of one cubic polynomial, and the array has at most three different numbers. ∎

For 2×2 blocks, a row and a column with equal sums and a common entry have the same second entry. In a 2×3 or 3×2 block the lines of length two would be pairs with equal sums and equal products, and such pairs coincide. A division of the square into two 6×3 halves is not excluded by this argument.

## 4. Subsquares

**Lemma.** In a semi-magic square of order n, no two rows have equal sums and equal products on the same n−1 or n−2 columns.

*Proof.* Otherwise the remaining one or two entries of the two rows also have equal sums and equal products, so they coincide. ∎

Consequently a square of order n contains no semi-magic subsquare of order n−1 or n−2, on any choice of rows and columns. A 6×6 square cannot be obtained by adding a row and a column, or a border, to a smaller one, nor cut out of a square of order 7 or 8. For the 42 squares of the file all sets of six columns were tried. The largest number of rows with equal sums and equal products on them is 3 (sheets 12 and 30), while a 6×6 subsquare needs six.

## 5. Cyclic tables of prime order

This lemma does not concern order 6. It explains why the simplest version of construction 1 is absent for the orders 5, 7 and 11.

**Lemma.** Let p be prime, let a and b be sequences of positive rational numbers indexed by the residues modulo p, and let s₁ ≢ s₂ (mod p). If the p rows of the table with the entries a(r+s₁c)·b(r+s₂c) have equal sums, then a or b is constant, so entries are repeated.

*Proof.* If s₁ ≡ 0, the sum of row r is a(r)·Σb, so a is constant; the case s₂ ≡ 0 is similar. Otherwise put λ = s₂/s₁ ≢ 0, 1. With i = r+s₁c the sum of row r equals Σᵢ a(i)·b(λi+μ), where μ = (1−λ)r runs through all residues. So the correlation Σₖ a(k/λ)·b(k+μ) does not depend on μ. Therefore for a primitive p-th root of unity ζ the product of Σₖ a(k/λ)ζ⁻ᵏ and Σₖ b(k)ζᵏ is zero, and one of the factors is zero. The only linear relation with rational coefficients between the powers 1, ζ, …, ζᵖ⁻¹ is that with equal coefficients. Hence a or b is constant. ∎

## What is not covered

* Tables A×B of order 6 with an arrangement that is neither Latin nor a double mirror are not excluded here.
* The 18×18 square of Zhu, Sun and Cheng (1996) and two other files of the site, Moosavi16_25.xls and am1024.zip, were not examined.
* The structure of the 42 squares was determined by one program. Eleven of them, those that are not n×n tables, were also checked by a second one, `structure.py`.

## Files

* `order7.py`, [order7.log](order7.log) — verification of Miquel's square and the exponents of the primes in its entries. The square has no cyclic structure: no broken diagonal other than the two main ones has the sum S or the product P.
* `sheets.js` — reads the file of the site in the memory of a browser tab and determines the structure; [sheets.txt](sheets.txt) — its summary for the 42 sheets.
* `structure.py`, [structure.log](structure.log) — detailed check of the eleven squares that are not n×n tables. The input squares are not part of this repository, since they belong to their authors. They can be read from the file of the site with `sheets.js`.

      python3 order7.py
      python3 structure.py squares.txt
