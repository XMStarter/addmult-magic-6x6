# Coverage check and priority of rare numbers

First every number is given an internal index in increasing order of its frequency among the possible 6-sets. With equal frequencies the larger numbers are checked first. The starting pairs through the maximal entry are still enumerated in the order of the numerical maxima. At every step two possible disjoint diagonals are required. If h rows and v columns have been chosen, every number of the chosen rows outside the chosen columns must occur in at least one of the remaining column options, and symmetrically for the chosen columns.

In depth, from h+v = 5 on, after the next line is chosen we first check that all such sets are non-empty. For the nodes that pass this test the sizes of the sets are then counted separately in search of the smallest one. If a set of size 1 is found, nothing better is possible. The set of checks is the same. The order among ties can affect the number of branches. In the [control log](test.log), 360 random arrangements and 922 sets in two orders with the 27/28 control example passed.

## Timings

Three paired runs on data from one sample, time in processor seconds. The sample does not contain all products. Only the combinatorial stage after the generation is measured.

| S | Initial code | Separate non-emptiness check | Also rare numbers first |
|---:|---:|---:|---:|
| 478 | 2.134 | 2.016 | 1.853 |
| 534 | 4.118 | 3.841 | 3.758 |

A variant with an additional check of the presence of all diagonal numbers at the early steps reduced the number of nodes in the sample of S = 534 from 13 096 079 to 9 490 462. The time in a single measurement grew to 5.17 s, so this variant was not included in the working program.

## How to repeat

Build with the command given in the [folder README](../README.md), or with profile-guided optimisation by `bash build.sh` from this directory. Only the explicit argument --training in place of the first number starts the partial mode, which is marked by a separate TRAINING label in the log. The environment variable SAMPLE_FOR_TIMING_ONLY has no effect on the working build. All assert checks must stay enabled.
