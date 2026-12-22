# 6×6 additive-multiplicative magic squares: partial results

Computations and proofs on enigma #6a of [multimagie.com](http://www.multimagie.com/English/SmallestAddMult.htm#AddMult6): find a 6×6 square of 36 distinct positive integers in which the six rows, the six columns and the two diagonals all have the same sum S and the same product P, or prove that none exists.

**No such square was found, and impossibility in general is not proved.** The repository contains necessary conditions that any solution must satisfy, with the programs, logs and certificates needed to check them.

## Results

Throughout, x denotes the largest entry of the square, ω(P) the number of distinct prime divisors of P, and Ω(P) the number of prime factors of P counted with multiplicity.

All results below that mention x ≥ 240 become unconditional when combined with the result of Lee Morgenstern (2023) published on multimagie.com: there is no solution with largest entry below 240. That result is taken from the site and was not recomputed here.

| Result | Where |
|---|---|
| **S ≥ 851.** Exhaustive search of every sum S ≤ 850 with x ≥ 240. | [search](search/README.md) |
| **P > 6·10⁹.** Exhaustive search by product for S ≥ 556, x ≥ 240; smaller sums are covered by the search by sum. | [product](product/README.md), [product2](product2/README.md), [product3](product3/README.md), [product4](product4/README.md), [product5](product5/README.md), [product6](product6/README.md) |
| **ω(P) ≥ 2, and if ω(P) = 2 then P > 10¹⁸ and S > 50 000.** No use of the bound on x. | [twoprime](twoprime/README.md) |
| **If ω(P) = 3 then S > 1200.** No use of the bound on x. | [threeprime](threeprime/README.md) |
| **Ω(P) ≥ 12 for every S.** | not in the repository yet, see below |

### How the results depend on each other

* The searches for S ≤ 572 use nothing but the definition of the problem and x ≥ 240.
* The product searches use the sum searches only to cover the sums below their starting sum (544, 547, 550 or 556).
* For 573 ≤ S ≤ 850 the search by sum discards a pair (S,P) in advance unless P > 6·10⁹, ω(P) ≥ 4 and Ω(P) ≥ 12. Hence the bound S ≥ 851 depends on the product searches, on the two- and three-prime results, and on the proof of Ω(P) ≥ 12.

### Status of Ω(P) ≥ 12

The proof that Ω(P) ≥ 12 is a long case analysis by the factorisation type of P with machine-checked certificates (about 1 GB of data). It is finished but is not part of this repository yet; it will be added in the folder `omega`. Until then the bound S ≥ 851 is supported by this repository only up to S = 572, and for 573–850 only under the assumption Ω(P) ≥ 12.

## Checking a square

    python3 verify.py square.txt

reads six lines of six integers and reports the 28 conditions. Exit code 0 means that all of them hold and that the 36 numbers are positive and distinct.

## Checking the results

Every folder has a README that states the result precisely, describes the method, lists the logs and gives the commands that reproduce the computation. In short:

* [search/RESULTS.tsv](search/RESULTS.tsv) lists, for every sum 446–850, the log that closes it and its counter line; every line ends with `leaves=0`, meaning that no complete grid was found. The solution outputs (`sol*`) are empty files.
* A run counts only if it exited normally and printed its final counter line. An empty solution file alone proves nothing.
* The programs use exact integer arithmetic. The asserts guard the sizes of the bit masks and the absence of overflow; they must stay enabled when rebuilding.

Requirements: Linux, GCC with C++20, Python 3; most solvers need a CPU with AVX-512 (F, VL, VPOPCNTDQ); some checks need GMP. The runs for S = 701–850 also used NVIDIA GPUs, but the same code runs on CPU only.

By the logs, the search by sum took about 20 CPU core hours for 481–572, about 180 for 573–700 and about 220 (plus GPU time) for 701–801. A single sum between 446 and 600 takes from one minute to about an hour on one core.

## Layout

    README.md, verify.py
    search/        search by sum, 255 ≤ S ≤ 850: solver versions and logs by range
    product/ … product6/   search by product, P ≤ 6·10⁹
    twoprime/      P with at most two distinct primes
    threeprime/    P with exactly three distinct primes, S ≤ 1200

## What is not here

The working archive behind these results also contains unfinished branches and experiments: searches over catalogues of near-solutions, algebraic constructions, real and rational families, and stronger bounds on Ω(P) for small ω(P). They are not included. Third-party data are not redistributed either; where a control uses a published square or a public catalogue, the source is cited in the README of the folder.
