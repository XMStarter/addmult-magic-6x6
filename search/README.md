# Exhaustive search by magic sum, 255 ≤ S ≤ 850

**Result.** No 6×6 additive-multiplicative magic square of 36 distinct positive integers exists with largest entry x ≥ 240 and magic sum S ≤ 850. The lower end 255 is not a restriction: x ≥ 240 forces S ≥ 240+1+2+3+4+5 = 255.

Together with the result of Lee Morgenstern published on [multimagie.com](http://www.multimagie.com/English/SmallestAddMult.htm#AddMult6), which excludes squares whose largest entry is below 240, this gives the necessary condition **S ≥ 851**. The part with largest entry below 240 was not recomputed here.

## What the result depends on

| Sums | Folder | Depends on |
|---|---|---|
| 255–400 | [s255-400](s255-400/README.md) | nothing else |
| 401–445 | [s401-445](s401-445/README.md) | nothing else |
| 446–572 | [s446-572](s446-572/README.md) | nothing else |
| 573–700 | [s573-700](s573-700/README.md) | the filter below |
| 701–801 | [s701-801](s701-801/README.md) | the filter below |
| 802–850 | [s802-850](s802-850/README.md) | the filter below |

From S = 573 on, the solver discards a pair (S,P) before the arrangement search when P violates one of three necessary conditions proved separately (function `allowed` in `sum.cpp`):

* P > 6·10⁹. Proved by the six product searches [product](../product/README.md) … [product6](../product6/README.md), which cover P ≤ 6·10⁹ for S ≥ 556 (the earlier ones for S ≥ 544, 547 or 550) and x ≥ 240; the smaller sums are covered by the search in this folder.
* P has at least four distinct prime divisors (used for S ≤ 1200). One prime is impossible, two primes require S > 50 000 ([twoprime](../twoprime/README.md)), and exactly three primes are excluded for S ≤ 1200 ([threeprime](../threeprime/README.md)).
* Ω(P) ≥ 12, where Ω counts prime factors with multiplicity. This is the second main result of the repository; see the top-level README for its status in this repository.

The lines `filter raw=… kept=…` in the logs give the number of pairs (S,P) before and after this filter.

## Method in brief

Let x be the largest entry. Its row and its column meet only in x, so after removing x they give two disjoint 5-sets with the same sum t = S−x and the same product P/x. Every prime p dividing P needs six distinct multiples in the square, hence 6p ≤ x ≤ S−15. Enumerating such pairs of 5-sets gives all admissible pairs (S,P). For every pair all 6-sets of distinct divisors with sum S and product P are generated; a square needs 14 of them (6 rows, 6 columns, 2 diagonals).

The arrangement search takes two 6-sets meeting only in x as the row and the column of the maximum, then adds the remaining rows and columns by backtracking, always branching on the line with the fewest candidates. Lines of the same direction must be disjoint, lines of different directions must meet in exactly one number. Two disjoint candidate diagonals, each meeting every chosen row and column exactly once, are required from the first step on. In a complete grid one diagonal is put on the main diagonal and the other must then be a fixed-point-free involution (three transpositions), which is exactly the condition for being the anti-diagonal after a simultaneous reordering of rows and columns. Later versions add the 2×2 block identities, complementary-rectangle tests and better orders of branching; they are described in the folders of the ranges.

All arithmetic is exact integer arithmetic. The asserts guard the sizes of the bit masks and must stay enabled.

## How a sum counts as closed

A sum S is closed only if the run exited with code 0, the log contains the complete summary line `S=… leaves=0`, and the solution output is empty. An empty solution file alone proves nothing. [RESULTS.tsv](RESULTS.tsv) lists, for every S from 446 to 850, the log that closes it and its summary line. For 255–445 the logs cover several sums each and are listed in the range folders.

The main counters of a summary line:

* `goals` — pairs (S,P) considered; `tuples` — 6-sets enumerated; `hit` — 6-sets whose product is one of the goals;
* `groups14` — pairs with at least 14 such 6-sets; `max` — largest group;
* `calls` — starting pairs (row and column through the maximum); `nodes`, `branch` — size of the search tree;
* `leaves` — complete grids found; it is 0 everywhere.

In logs that cover several sums the counters are cumulative within the run.

## Independent controls

* The generator of the candidate pairs (S,P) was rechecked by an independent recursive enumeration of all 5-sets without any pruning by primes: for all sums 446–585 in [s446-572/audit](s446-572/audit), and at the end points of the earlier runs.
* The combinatorial part is tested on 360 random arrangements with known lines in every solver version (`test.py`, `test.log`).
* A second control reconstructs a known near-miss with 27 of the 28 conditions: the square with S = 632, P = 158 505 984 000 found by K. Boonsiriseth, C.J. Quines and S. Raphael in 2023 and shown on multimagie.com, where one diagonal has the sum 488 (it is entry no. 15311 of the public catalogue of [JorisT78](https://jorist78.github.io/addmult-6x6-results/)). A test build corrects the block formula by the known defect of that diagonal and must find the square. The input file of that control is not part of this repository; the square is printed in the `test.log` files.
* For the GPU runs, the GPU program was compared with the CPU solver on reference pairs for S = 611, 696 and 800 before every run, and the hybrid run was compared with a CPU-only run on a sample of S = 700.

## Requirements

Linux, GCC with C++20, Python 3. From S = 406 on the solver needs AVX-512 (F, VL, VPOPCNTDQ). The runs for 701–850 additionally used NVIDIA GPUs (CUDA); the same sources also run on CPU only.
