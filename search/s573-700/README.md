# Sums 573 ≤ S ≤ 700 with maximal entry ≥ 240

All 128 sums are closed: every run exited with code 0, printed its complete line `S=… leaves=0`, and its solution output is empty. The summary lines are in [../RESULTS.tsv](../RESULTS.tsv).

## Solver

[solver](solver) is the `adapt` solver of [s446-572](../s446-572/adapt/README.md) with two changes.

* **Filter on P.** Before the 6-sets are enumerated, a pair (S,P) is dropped unless P > 6·10⁹, Ω(P) ≥ 12 and P has at least four distinct prime divisors (function `allowed` in `sum.cpp`). These are necessary conditions proved elsewhere in this repository, see [../README.md](../README.md). The line `filter raw=… kept=…` of a log gives the number of pairs before and after the filter; `goals` in the summary line is the number before it.
* **Build.** `build.sh` uses profile-guided optimisation trained on a 1/128 sample of the groups of S = 573. The solver code is unchanged by this; the control line of the training run must be the same before and after profiling (`train`, `after`).

Build and run one sum:

    COMPACT_HEADERS=1 bash build.sh
    ./wide 600 600 240 0 >sol600 2>log600

The control line of the training run was the same on every machine that took part:

    TRAINING=573 goals=12513 tuples=304892901 hit=1236772 groups14=10942 max=2402 calls=1978958 nodes=42209331 pairs=1964828 branch=1395348 leaves=0

## Files

* `logs/logN`, `logs/solN` — log and (empty) solution output of sum N, for the 118 sums that were run as a whole.
* `parts/N/` — the ten sums 682, 689 and 693–700, which were closed in 16 parts each. `partKK.log` is the log of part KK, `summary` is the sum of the parts, `done` is the verdict line.

## Sums closed in parts

[parts-solver/sum_part.cpp](parts-solver/sum_part.cpp) is `sum.cpp` plus the selection of a part by the environment variable `PART=k/K`. After the filter, part k keeps only the products P with mix(P) mod K = k, so the whole group of one P lies in one part. Without `PART` the code works as `./wide`.

A sum is closed by parts when all K parts are closed. [parts-solver/agg.awk](parts-solver/agg.awk) adds up the logs and checks them: `goals` and `raw` are the same in all parts, the `kept` values of the parts add up to `kept_all`, all solution outputs are empty; `hit`, `groups14`, `calls`, `nodes`, `pairs`, `branch`, `leaves` and the line `windows` are summed, `tuples` and `max` are maxima.

The procedure was checked on the already closed sum 610: 16 parts on 4 cores gave, after summation, the same `filter`, `windows` and `S=` lines as the whole run in all counters (goals=2281186, kept=1678784, groups14=1527694, nodes=8202030031, …), and all solution outputs were empty. On the training sample of 573 the sum of 4 parts also coincided with the whole run.

## How the runs were organised

The sums were computed on 21–22 December 2026 on a laptop (573–576) and on about twenty 4-core cloud machines with AVX-512, one process per sum. A sum was given to exactly one worker by a single dispatcher; a sum counts as closed only by a verdict line `N OK …` written after the checks above (exit code 0, complete `S=` line, empty solution output; for S ≤ 585 also equality of `goals` with the independent audit in [../s446-572/audit](../s446-572/audit)). Runs killed for lack of memory were discarded and repeated; they are not part of these files.
