# Heuristic estimate of the number of squares

**This folder contains estimates, not proofs.** No other result of the repository depends on it. The question is whether the existence of a 7×7 square makes a 6×6 square likely at accessible sums. According to the model below it does not: the same formula that makes Miquel's 7×7 square unsurprising gives a very small expected number of 6×6 squares for sums of one or two thousand.

## The model

Fix the order n and a pair (S,P). A *line* is a set of n distinct positive integers with sum S and product P; let L be their number. Let π be the probability distribution of maximal entropy on the numbers that occur in lines, subject to the mean value S/n and the mean exponents e_p/n of every prime p, where e_p is the exponent of p in P. Let H be its entropy. All arrays with correct lines have the same weight under π, hence exactly

    number of arrays = exp(n²H) · Pr[all lines are correct],      Pr[one given line is correct] = n!·L·exp(−nH),

where the entries are independent with the distribution π. The heuristic step is to replace the joint probability by the product over the independent lines, with a correction for the common cells: a Gaussian one for the sum and for primes with large exponents, and an exact one, computed row by row, for primes with e_p ≤ EMAX. A factor for distinct entries and the division by the symmetries follow. There are no fitted parameters. The program is `model.cpp`.

## Comparison with exhaustive counts for order 6

For 802 pairs (S,P) with S between 700 and 2000 the number of squares with 13 correct lines is known from an exhaustive search of these pairs, which is not part of this repository. The pairs and counts are in `data/pairs13.txt` (S, P, squares, L, number of values; the model first drops lines with a number that occurs in no other line, so its L can be slightly smaller), the model values in `data/pairs13_model.txt`.

* The model predicts 223 squares, and 28 exist. It is too large by a factor of 8, roughly the same for the sums 1000, 1300, 1600 and 2000 (observed divided by predicted: 0.09, 0.16, 0.09, 0.12). See [compare.log](compare.log) and [groups.log](groups.log).
* Among pairs already selected as rich the model hardly predicts which ones have a square: the slope of a Poisson regression is 0.39 ± 0.22 instead of 1. It is usable for totals only.

The probability of the 14th line was measured on the catalogue of [JorisT78](https://jorist78.github.io/addmult-6x6-results/) in the version of 24 December 2026, 27 732 squares with 13 correct lines. For every square all 719 transversals (one cell in every row and column) other than the correct diagonal were tested, 19 939 308 in total.

| Property of the transversal | Number |
|---|---:|
| sum correct | 16 199 |
| product correct | 4 081 |
| both correct | 7 |
| both, expected if independent | 3.3 |

None of the seven can serve as a second diagonal: together with the first diagonal such a transversal must form one of 15 perfect matchings. The ratio 7 / 3.3 = 2.1 has a 95 % interval from 0.8 to 4.3, so it is compatible with independence. The measured frequency 3.5·10⁻⁷ is about a quarter of the model value 1.5·10⁻⁶ (from a tenth to a half with the same uncertainty). See [transversals.log](transversals.log) and [by_overlap.log](by_overlap.log).

Both corrections together multiply the estimate for complete 6×6 squares by about 0.03.

## Orders 7 and 6

| | Pairs examined | Expected squares, model | With the correction |
|---|---:|---:|---:|
| 7×7, S = 465, all P with primes up to 17, 10⁹ ≤ P ≤ 5.7·10¹² and at least 100 divisors up to 444 | 66 345 | about 850 | 6 to 100 |
| 7×7, Miquel's pair (465, 150 885 504 000) | 1 | 8.7 | 0.06 to 1 |
| 6×6, S = 1000, the 4000 most promising P | 4 000 | 2.2·10⁻³ | 7·10⁻⁵ |
| 6×6, S = 2000, the 4000 most promising P | 4 000 | 3.1·10⁻³ | 1·10⁻⁴ |

* The correction was measured for order 6 only. For order 7 it is carried over: the upper value uses 1/8, the lower one applies the corrections for both diagonals.
* The value 850 comes from a run with EMAX = 2 (1012), scaled by the ratio 0.84 between EMAX = 3 and EMAX = 2 on the 400 best pairs.
* The 4000 pairs for order 6 were selected by the score 13·ln L − 42·ln V, where V is the number of values, from lists of 92 469 and 317 731 pairs. The omitted pairs add an estimated 15 %.

The difference of several orders of magnitude agrees with the count of free parameters: n² entries and 4n independent conditions leave 21 parameters for n = 7 and 12 for n = 6. The model does not suggest that 6×6 squares do not exist. Summed over all S from 851 to 2000 it gives an expected number of the order of 0.1.

## Files and reproduction

    g++ -std=c++20 -O2 model.cpp -o model
    echo "465 150885504000" | EMAX=3 ./model pairs 7 core
    awk '{print $1,$2}' data/pairs13.txt | EMAX=5 ./model pairs 6 core      # data/pairs13_model.txt
    g++ -std=c++20 -O2 gen.cpp -o gen
    ./gen 1000000000 5700000000000 444 100 17 | awk '{print 465,$1}' | EMAX=2 ./model pairs 7 core    # data/order7_s465.txt.gz
    python3 compare.py; python3 groups.py                                   # need NumPy
    python3 transversals.py near_misses.csv; python3 by_overlap.py near_misses.csv

The model prints S, P, L, the number of values, exp(H) and the natural logarithms of the expected numbers of semi-magic squares, of squares with one correct diagonal and of magic squares. A value of −10⁹ means that the pair has too few lines or values. The files `data/order7_s465_top400.txt`, `data/order6_s1000.txt` and `data/order6_s2000.txt` were computed with EMAX = 3. The third run takes about an hour on four cores. `lines.cpp` counts lines independently: `lines 6 696 108972864000` gives 4847, as the solver of this repository does. The catalogue is not included; its version is identified in [localsearch](../localsearch/README.md).
