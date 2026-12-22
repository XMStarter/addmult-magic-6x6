# Sums 701 ≤ S ≤ 801 with maximal entry ≥ 240

All 101 sums are closed with the verdict `OK` (exit code 0, complete line `S=… leaves=0`, empty solution output). [results.txt](results.txt) contains one `RESULT` line per run: the verdict, wall time, peak host memory, the `filter` counters, the counters of the hybrid run and the complete `S=` line. Some sums were computed twice, when a machine was restarted; all repetitions are `OK` as well and are kept in the file.

The runs were made on 22 December 2026 on rented machines with NVIDIA RTX 4090 and 5090 cards and AVX-512 processors.

## Solver

[solver-v10](solver-v10) was used on the machines with one card and [solver-v11](solver-v11) on the machines with several cards. Both are the solver of [s573-700](../s573-700/README.md), including the same filter on P, with the following changes. None of them uses arithmetic of the entries; they are cuts of the combinatorial search and changes of its order.

1. **Compressed sets (`local.hpp`).** For groups of more than 1536 6-sets, after row 0 and column 0 are chosen the candidates for rows (A), columns (C) and diagonals (D) are renumbered into dense sets, in the same order as the global indices, and the search works on these. Without the new cut below this path visits the same nodes in the same order as the old one.

2. **Cut by a pair of diagonals.** In a 6×6 square both diagonals cross every row and every column in exactly one cell. Therefore, in a node of the search:
   * a diagonal u is kept only if every open cell (a number of a chosen row that has no column yet, or vice versa) has a candidate line crossing u;
   * a pair of disjoint kept diagonals (u,w) is kept only if every open cell has a candidate crossing both u and w, and every one of the 12 numbers of u and w lies in a row and in a column — already chosen, or candidates crossing u and w exactly once each;
   * rows and columns that do not cross both diagonals of any kept pair are discarded; if no pair is left, the node is empty.

   Correctness: for any solution passing through the node, its pair of diagonals lies in the current D (D is narrowed only by the condition "crosses a chosen line exactly once", which a solution satisfies), and its rows and columns lie in A and C and cross both diagonals. Each diagonal cell of the solution lies in its row and its column, which are lines of the solution. Hence this pair passes all the checks, and its rows and columns are not discarded.

3. **Starting labels from all numbers.** The starting label (pivot) may be any number of the group, not only one ≥ 240. Every solution is searched from the first pivot it contains; the condition "the solution contains a number ≥ 240" is still checked in the leaf and in the stopping rule of the pivot enumeration. The solutions are the same; only the start from which each is searched changes.

4. **Hybrid of CPU and GPU.** The preparation of the goals, the filter on P and the enumeration of 6-sets run in `NTHR` threads; the group lines are merged in the previous order. `NPROC` worker processes solve the groups. With `GPU=./g10` a feeder process passes the groups of more than `GSPLIT` (1536) 6-sets to the card, the largest first, while the workers take the small groups and then the large ones from the other end. The GPU program [gsum.cu](solver-v10/gsum.cu) is a port of the same search. The feeder checks that the card returned a result line for every group it was given, that the final line `PAIRS done` is present and that there are no warnings or errors; otherwise the exit code is 4 and the sum does not count. The counters of all processes and of the card are added up into the usual line `S=`. v11 runs one feeder per card (`GPUN`).

## Checks before and during the runs

On every machine, before the first sum (`run_range.sh`):

* the GPU program is compared with reference counters obtained on CPU for 20 pairs of S = 611 and one pair each of S = 696 and S = 800 (`t*.txt`, `tests_new/e*.txt`): the number of lines, `calls`, `nodes` and `leaves` of every pair must coincide;
* a 1/128 sample of S = 700 is run on CPU only and in hybrid mode; the control lines must coincide.

Further checks made when the versions were prepared:

* the complete sum 577 with a CPU stand-in for the card gave the same goals, tuples, hit, groups14 and max as the log of [s573-700](../s573-700/README.md), leaves=0 and an empty solution output;
* the complete sum 800 in hybrid mode and on CPU only gave the same line `S=` up to and including nodes:
  `S=800 goals=9905661 tuples=1912990884 hit=916969605 groups14=7678993 max=6535 calls=1153821653 nodes=19261396709 leaves=0`.

## Reproduction

On a machine with an NVIDIA card (CUDA 12.8 or later for RTX 5090) and AVX-512, copy the contents of `solver-v11` to `/w` and run

    bash /w/run_range.sh 701 702 703

The script builds both programs, runs the checks above and then the listed sums, printing one `RESULT` line per sum. Without a card, `cpu/build.sh` and `NTHR=n NPROC=n ./wide S S 240 0` run the same search on CPU only.
