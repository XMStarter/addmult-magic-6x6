# Local search around the known near-solutions

**Result.** No solution of enigma 6a and no new square with 13 correct lines was found. This is an experiment, not a proof: it says nothing about squares away from the starting points. It shows that the known near-solutions are isolated under the moves described here.

## Setting

The search runs through 6×6 squares of distinct positive integers in which **all 14 products are equal**. This condition is kept exactly, and only the sums vary.

* **Moves.** The cells of a mask m are multiplied by r^m, where r = a/b. Either m is an integer matrix whose 14 line sums are zero, and P does not change, or m is a transversal with one cell in every row, column and diagonal, and P is multiplied by r. Used are all masks with entries −1, 0, 1 and at most eight nonzero cells and all differences of two transversals, together 8281 up to sign, and the 96 transversals.
* **Bounds.** Entries at most 5000. In the complete scan a, b ≤ 64 without prime factors above 31 and 1/3 ≤ a/b ≤ 3, which gives 1058 ratios.
* **Starting squares.** The public catalogue of [JorisT78](https://jorist78.github.io/addmult-6x6-results/) contains squares in which the rows, the columns and one diagonal are correct. A simultaneous permutation of rows and columns allows 15 choices of the other diagonal. In the version of 24 December 2026 (27 732 squares) exactly 89 arrangements have the correct product on it as well. They satisfy 27 of the 28 conditions; only the sum of the second diagonal is wrong.

## Complete neighbourhoods

`scan.cpp` examines every admissible move from every one of the 89 starting squares, and every pair of consecutive moves.

| Moves | Squares examined | Largest number of equal sums | Squares with 13 or 14 equal sums |
|---:|---:|---:|---|
| 1 | 193 243 | 11 | none |
| 2 | 556 373 254 | 11 | only returns to the starting numbers (193 243, one for each first move) |

Squares reached by several pairs of moves are counted several times. The logs [one_move.log](logs/one_move.log) and [two_moves.log](logs/two_moves.log) give for every starting square the distribution of the largest number of equal sums.

## Annealing

`anneal.cpp` minimises the deviations of the 14 sums from their median by the same kind of moves. The four stored runs tested 3.5 million admissible moves and accepted about 13 thousand. Squares with 13 equal sums were met nine times (counted once per run), always with the numbers of a starting square. No other accepted square had more than 10 equal sums.

A move changes at least four cells and shifts the sums of the lines concerned, so a new solution needs many coincidences at the same time. There is no sequence of gradually improving squares that annealing could follow.

## Families with linear sums

If w is a square with equal products and L a diagonal Latin square of order 6, then all squares w(c)·a[L(c)] have equal products for every choice of the six numbers a, and equality of the sums is a linear system for a. `latin.cpp` tries the 89 starting squares with all 128 diagonal Latin squares whose first row is fixed; other orders of the symbols only rename the parameters. The system always has rank 6, so its only solution is a = 0.

## Reproduction

The catalogue is not part of this repository. The number of starting squares depends on its version. The results above belong to the file `near_misses.csv` with the SHA-256 sum `912c777497cdebd9db42055a4b876031592061e475231a492020cbb61ed97157`.

    curl -sLO https://raw.githubusercontent.com/jorist78/addmult-6x6-results/main/near_misses.csv
    python3 starts.py near_misses.csv > starts.txt
    g++ -std=c++20 -O3 -march=native scan.cpp -o scan
    ./scan starts.txt 64 3 5000 1
    ./scan starts.txt 64 3 5000 2          # about 9 minutes on one core; "2 I K" at the end runs part I of K
    g++ -std=c++20 -O3 -march=native latin.cpp -o latin && ./latin starts.txt
    g++ -std=c++20 -O2 -march=native anneal.cpp -o anneal
    RMAX=64 ALPHA=0.005 ./anneal starts.txt 11 2000000 4 5000 out 0.03 0.03 0.0005     # seeds 11, 12, 13, 14
    python3 check.py starts.txt out.near
