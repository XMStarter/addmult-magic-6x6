# Binary check of 7 402 schemes with 11 distinct primes

The special case Ω(P)=ω(P)=11 is considered in which there are one cell equal to 1, one cell for each of the 11 primes, 17 products of two primes and 7 products of three primes. The catalogue takes all 14 lines into account. The binary check is done once per scheme, for all orders of the primes and all S at the same time.

**4274 of the 7 402 schemes are excluded.** For the other 3128 this check proves neither the existence nor the impossibility of a square. The independent ternary check had earlier left 5 209 schemes of this profile. Of these the binary method excludes a further 2715. After both checks 2494 schemes remain. The numbers of the schemes excluded by the binary method itself are listed in `excluded.ids`. The remaining schemes are excluded in [sevenfinal](../sevenfinal/README.md).

6756204 nodes were processed, 36010 of them extended. CPU time 186.5 seconds.

## Reproduction

Run `bash run.sh` in this folder. g++ with C++17 and the standard library of Python 3.10 or later are sufficient. The control run used GCC 14.2.0 on one thread. The script compiles `deep.cpp` and writes a fresh log to `rerun.log`. The equivalent commands are

    g++ -std=c++17 -O3 -march=native -Wall deep.cpp -o deep
    ./deep 7402 1300 12 <input >rerun.log
    python3 -B check.py rerun.log

To check the input data and to compare with the catalogue of 61 931 schemes, pass the path to the table `square11/grids` or `sf11/catalog` as the second argument of `check.py`. An optional third argument names a file for the schemes that remain after the binary check.

    python3 -B check.py results.log ../catalog open.rows

To compare with the earlier independent ternary filter of `square11` one can run

    python3 -B join.py results.log ../../square11/grids ../../square11/left3

The resulting `joint.ids` and `joint.rows` describe what is excluded by neither of the two methods. In `catalog.ids` line i gives the global position of scheme i in the table of 61 931. All numbers start from 1. The ternary result itself is not needed for the separate binary check. The computation of the union assumes that the ternary filter is correct.

## How to read the log

`results.log` contains one line for each scheme of `input`. The fields are, in order, the number of the scheme, the code, the number of unresolved initial masks met, the total number of initial masks, the accumulated number of nodes, the accumulated number of extended nodes and the CPU time. At the first unresolved mask the program goes on to the next scheme.

**Only code −1 means a rigorous exclusion.** Code 0 means that no contradiction was found at a trial point, which may even have fractional coordinates. Code 1 means that the node or depth limit was exceeded. Codes 2…5 and 7 mean that a guard on the size of the cone or on the arithmetic was triggered; codes 6 and 8 mean unsupported properties of the row or an input error. Skipped rows are never counted as excluded. The limits are 1 300 nodes and 12 extended nodes for each mask of the first minimum. With a different implementation of the sorting of equal keys the branches may be visited in a different order and a limit may be triggered elsewhere. For this reason the numbers of the applied exclusions themselves should be compared, not only their count.

[The main proof](THEORY.md) includes the choice of masks, linear combinations of the equations, parity modulo 2 and 4, the pruning of cones and the check of the sign classes. [The additional lifting](DEEP.md) reduces arbitrarily high 2-adic valuations near an exact sign root to finitely many congruences modulo 32.
