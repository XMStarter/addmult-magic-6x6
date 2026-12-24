# 6×6 additive-multiplicative magic squares: partial results

Computations and proofs on enigma #6a of [multimagie.com](http://www.multimagie.com/English/SmallestAddMult.htm#AddMult6): find a 6×6 square of 36 distinct positive integers in which the six rows, the six columns and the two diagonals all have the same sum S and the same product P, or prove that none exists.

**No such square was found, and impossibility in general is not proved.** The repository contains necessary conditions that any solution must satisfy, with the programs, logs and certificates needed to check them.

The proofs and computations have not yet been reviewed independently. Reports of errors are welcome in the issue tracker of the repository.

## Results

Throughout, x denotes the largest entry of the square, ω(P) the number of distinct prime divisors of P, and Ω(P) the number of prime factors of P counted with multiplicity.

All results below that mention x ≥ 240 become unconditional when combined with the result of Lee Morgenstern (2023) published on multimagie.com: there is no solution with largest entry below 240. That result is taken from the site and was not recomputed here.

| Result | Where |
|---|---|
| **S ≥ 851.** Exhaustive search of every sum S ≤ 850 with x ≥ 240. | [search](search/README.md) |
| **P > 6·10⁹.** Exhaustive search by product for S ≥ 556, x ≥ 240; smaller sums are covered by the search by sum. | [product](product/README.md), [product2](product2/README.md), [product3](product3/README.md), [product4](product4/README.md), [product5](product5/README.md), [product6](product6/README.md) |
| **ω(P) ≥ 2, and if ω(P) = 2 then P > 10¹⁸ and S > 50 000.** No use of the bound on x. | [twoprime](twoprime/README.md) |
| **If ω(P) = 3 then S > 1200.** No use of the bound on x. | [threeprime](threeprime/README.md) |
| **Ω(P) ≥ 12 for every S.** No use of the bound on x. | [omega](omega/README.md), with [howell](howell/README.md), [heavier](heavier/README.md), [heavy2](heavy2/README.md) |
| **Parts.** If a proper nonempty set of cells has equal sums on all rows and columns, it has 13 to 23 cells. Proved by hand; no use of the products or of the bound on x. | [parts](parts/README.md) |
| **Order of the entries.** Take the cells that lie on exactly one of two given lines and arrange them by size: the line changes at least three times. A similar statement holds for every relation between the lines. No use of the bound on x. | [relations](relations/README.md) |
| **Primes 2 and 3 only.** Up to a common factor there are finitely many solutions with all entries of the form 2^i·3^j, and the exponents in P = 2^a·3^b satisfy 2^a ≤ (6·3^b)^1020 and 3^b ≤ (6·2^a)^1020. The finiteness proof gives no bound on the solutions. The proofs rely on published theorems on S-unit equations, which were not reproved here. | [pair23](pair23/README.md) |

### Constructions, experiments and estimates

These parts give no further necessary conditions on S and P. They record which ways to a solution or to a proof of impossibility were tried and why they fail.

| Finding | Status | Where |
|---|---|---|
| There is an exact real solution of all 28 equations with entries above 8.2, differences above 1 and S < 337.12. So inequalities alone cannot bound S from above or exclude a solution. For numbers 2^i·3^j congruences modulo a fixed number cannot give a contradiction either. | proved, with an exact certificate | [barriers](barriers/README.md) |
| The constructions behind the known squares of orders 8 to 32 (Latin tables, the double mirror, composition of smaller squares) cannot give a 6×6 square, and a 6×6 square cannot be cut out of a 7×7 or 8×8 one. | proved; the structure of the known squares was determined by computer | [constructions](constructions/README.md) |
| Around all 89 arrangements of the known near-solutions with 27 of the 28 conditions, one or two moves that keep the products equal (556 million pairs of moves) lead to no solution and to no new square with 13 correct lines. Annealing found none either. | complete within the stated moves and bounds | [localsearch](localsearch/README.md) |
| The existence of a 7×7 square does not make a 6×6 square likely at small sums: the expected number for a single sum S = 1000 or 2000 is of the order of 10⁻⁴. | heuristic estimate, not a proof | [estimates](estimates/README.md) |

### How the results depend on each other

* The searches for S ≤ 572 use nothing but the definition of the problem and x ≥ 240.
* The product searches use the sum searches only to cover the sums below their starting sum (544, 547, 550 or 556).
* For 573 ≤ S ≤ 850 the search by sum discards a pair (S,P) in advance unless P > 6·10⁹, ω(P) ≥ 4 and Ω(P) ≥ 12. Hence the bound S ≥ 851 depends on the product searches, on the two- and three-prime results, and on the proof of Ω(P) ≥ 12.
* The lemma on parts, the order of the entries and the results for the primes 2 and 3 are not used in these bounds. The results for the primes 2 and 3 use the lemma on parts.

### The proof of Ω(P) ≥ 12

The proof that Ω(P) ≥ 12 is a case analysis with machine-checked certificates (about 800 MB of data). Ω(P) ≤ 10 is excluded by a counting argument and a [theorem on pairwise products](howell/README.md). Ω(P) = 11 is excluded by cases, according to the number of distinct primes of P (from seven to eleven) and to the numbers of prime factors of the cells. In every case the possible arrangements of the prime factors are enumerated completely, and each arrangement is excluded either by divisibility conditions modulo powers of 2 and 3 or, for every order of the primes by size, by an integer certificate showing that the 14 sums cannot be equal. The chain of cases is described in [omega/README.md](omega/README.md).

## Checking a square

    python3 verify.py square.txt

reads six lines of six integers and reports the 28 conditions. Exit code 0 means that all of them hold and that the 36 numbers are positive and distinct.

## Checking the results

Every folder has a README that states the result precisely, describes the method, lists the logs and gives the commands that reproduce the computation. In short:

* [search/RESULTS.tsv](search/RESULTS.tsv) lists, for every sum 446–850, the log that closes it and its counter line; every line ends with `leaves=0`, meaning that no complete grid was found. The solution outputs (`sol*`) are empty files.
* A run counts only if it exited normally and printed its final counter line. An empty solution file alone proves nothing.
* The proof of Ω(P) ≥ 12 has its own runner: `bash verify_all.sh . WORK_DIR 4` copies the four folders of the proof to WORK_DIR and re-runs 39 checks there, four at a time. The checks rebuild the catalogues and the lists of orders, compare them with the stored files and verify every certificate; the searches that found the certificates are not repeated. On a machine with four AVX-512 cores all 39 checks passed in about 45 minutes (about 105 minutes of single-core time). The same runner can be started on GitHub from the Actions tab (workflow "Verify the proof of Omega(P) >= 12", started by hand).
* The programs use exact integer arithmetic. The asserts guard the sizes of the bit masks and the absence of overflow; they must stay enabled when rebuilding.

Requirements: Linux, GCC with C++20, Python 3; most solvers need a CPU with AVX-512 (F, VL, VPOPCNTDQ); some checks need GMP. The runs for S = 701–850 also used NVIDIA GPUs, but the same code runs on CPU only.

By the logs, the search by sum took about 20 CPU core hours for 481–572, about 180 for 573–700 and about 220 (plus GPU time) for 701–801. A single sum between 446 and 600 takes from one minute to about an hour on one core.

## Layout

    README.md, verify.py
    search/        search by sum, 255 ≤ S ≤ 850: solver versions and logs by range
    product/ … product6/   search by product, P ≤ 6·10⁹
    twoprime/      P with at most two distinct primes
    threeprime/    P with exactly three distinct primes, S ≤ 1200
    omega/         proof of Ω(P) ≥ 12; omega/sf11 is the case of eleven distinct primes
    howell/        theorem on pairwise products, used for Ω(P) = 10
    heavier/       Ω(P) ≥ 11 and the exclusion of a single cell with three or more prime factors
    heavy2/        exclusion of exactly two cells with three prime factors
    parts/         lemma on sets of cells with equal line sums
    relations/     facts about the relations between the 14 lines
    pair23/        solutions with the primes 2 and 3 only: finiteness and bounds on exponents
    barriers/      what inequalities and congruences cannot prove
    constructions/ known squares of orders 7 to 32 and why their constructions fail for order 6
    localsearch/   neighbourhoods of the known near-solutions and annealing
    estimates/     heuristic expected number of squares (no proof)
    verify_all.sh  runner for the checks of the proof of Ω(P) ≥ 12
    LICENSE, LICENSE-CC-BY-4.0   licences for the programs and for the texts and data

## Licence

Copyright (c) 2026 XMStarter.

* The programs and scripts (the C++, CUDA, Python and shell sources and the workflow file) are released under the MIT License, see [LICENSE](LICENSE).
* The descriptions, logs, catalogues, certificates and all other data files are released under the Creative Commons Attribution 4.0 International licence (CC BY 4.0), see [LICENSE-CC-BY-4.0](LICENSE-CC-BY-4.0).

The published results and squares of other authors that are cited in the descriptions remain the work of their authors.

## What is not here

The working archive behind these results also contains unfinished branches and experiments: further algebraic constructions, real and rational families, an unfinished search over binary digits, estimates of the cost of further searches, and stronger bounds on Ω(P) for small ω(P). They are not included. Third-party data are not redistributed either; where a control uses a published square or a public catalogue, the source is cited in the README of the folder.
