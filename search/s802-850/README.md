# Sums 802 ≤ S ≤ 850 with maximal entry ≥ 240

All 49 sums are closed. [results.txt](results.txt) has one line per sum: the verdict `OK`, the machine, the number of parts K, the wall time and the merged counter line. Every sum was run as a whole (K=1); there were no repetitions for lack of memory. The runs were made on 22 December 2026 on five rented machines with RTX 4090 cards.

## Solver

[solver-v12](solver-v12) is the hybrid solver of [s701-801](../s701-801/README.md) (v11) plus the possibility of splitting one sum into parts by P, for sums that do not fit into the memory of a machine. The search itself is unchanged.

* `PART="k1,k2,.../K"` keeps only the goals P with splitmix64(P) mod K in the list. The whole group of one P lies in one part. Every part does the complete preparation and the complete enumeration of 6-sets; the enumeration bound is the largest allowed P of the whole sum, so `tuples` is the same in all parts and equal to that of a whole run, while goals, kept, hit, groups14, calls, nodes, pairs, branch and leaves add up.
* `PARTSEQ=1` runs the listed parts one after another in one process.
* After every pass the program prints a line `PART S= K= parts= goals_all= gh_all= goals= gh= kept= kh= tuples= hit= groups14= g14h= max= calls= nodes= pairs= branch= leaves= wall=`. Here gh, kh and g14h are the sums, modulo 2⁶⁴, of a hash of P over the goals, over the selected allowed products and over the groups of at least 14 lines. Without `PART` the same line is printed with K=1.

## Closing a sum: merge.py

`merge.py S K files...` accepts a sum only if all parts have the same K, goals_all, gh_all and tuples; the parts cover 0..K−1 exactly once (a part computed twice is taken once and must coincide); the goals add up to goals_all and the hashes gh to gh_all, that is, every goal of the sum lies in exactly one part; and leaves = 0. A sum counts as closed only with the verdict `RESULT OK` of the run (exit code 0, empty solution output) and with PART lines accepted by merge.py. The `MERGED` part of a line in results.txt is the output of merge.py.

## Checks

* On every machine before the first sum: the GPU program against the CPU reference counters for S = 611, 696 and 800, and a 1/128 sample of S = 700 run as a whole and in two parts, which must agree.
* A 1/128 sample of S = 700: four parts in one process with a CPU stand-in for the card, and parts 0/3 and 1,2/3 in different processes, gave after merge.py the same result as the whole run in all counters and hashes.
* The complete sum 577 in two parts one after another: goals, kept, tuples, hit, groups14, max, calls, nodes, pairs and branch coincide with the log of [s573-700](../s573-700/README.md).
* The complete sum 800 on a machine with a card, as a whole and in four parts: merge.py found the parts equal to the whole run in all counters and hashes, and the counters equal to the line `S=800` of the v10 solver.

## Reproduction

Build as in [s701-801](../s701-801/README.md) (`cpu/build.sh`, and `nvcc -O3 -std=c++17 -arch=native -o g10 gsum.cu` for the card), then for one sum

    NTHR=32 NPROC=31 GPU=./g10 GPUN=1 GPULOG=g802.err ./wide 802 802 240 0 >sol802 2>log802
    grep '^PART ' log802 >part802 && python3 merge.py 802 1 part802

Without a card, omit the three `GPU…` variables and set NPROC equal to NTHR.
