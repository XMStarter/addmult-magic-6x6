# Parts with equal line sums

**Lemma.** Let the 36 cells of a 6×6 square contain distinct positive real numbers, and let all rows and all columns have the same sum σ. Let F be a set of cells, neither empty nor the whole board, such that the numbers in the cells of F have the same sum σ′ on every row and on every column. Then **13 ≤ |F| ≤ 23**.

Neither the products nor the diagonals are used, so the lemma applies to every solution of enigma 6a and, more generally, to every semi-magic square of order 6 with distinct positive entries. It restricts how a square can split into two parts with constant line sums. It does not exclude any pair (S,P) by itself. It is used in [pair23](../pair23/README.md); the bounds for S, P and Ω(P) do not depend on it.

## Proof

Since F is not empty and the numbers are positive, σ′ > 0. Hence every row and every column contains a cell of F. Denote by rᵢ and sⱼ the numbers of cells of F in row i and in column j; all of them are at least 1. A line below means a row or a column.

1. If a line contains exactly one cell of F, the number in this cell is σ′. The numbers are distinct, so there is at most one such cell c on the whole board. The other lines through c contain no further cells of F either, because their sum over F would exceed σ′.
2. A cell of F cannot lie both in a row with rᵢ = 2 and in a column with sⱼ = 2. If its number is x, the second cell of F in the row and the second cell of F in the column would both contain σ′ − x, although they are different cells.

Suppose that |F| ≤ 12.

*There is no cell c as in 1.* Then all rᵢ ≥ 2 and all sⱼ ≥ 2. Their sums are at most 12, so all of them equal 2, and any cell of F contradicts 2.

*There is a cell c as in 1.* Its row and its column contain no other cell of F. Each of the other five rows and five columns contains at least two cells of F, and these cells number at most 11 in total. Hence at least four of the five rows have rᵢ = 2, and at most one of the five columns has sⱼ ≥ 3. The four rows contain eight cells of F. By 2 each of these cells lies in a column with sⱼ ≥ 3, that is, in one and the same column. But a column has only one cell in each of the four rows, a contradiction.

Therefore |F| ≥ 13. The complement of F is not empty, and its sum on every row and every column is σ − σ′. So the same bound applies to the complement, which gives |F| ≤ 23. ∎

## Check by enumeration

The program `check.cpp` examines all sets of at most 12 cells and tests the conditions used in the proof: every row and column is met, and statements 1 and 2 hold. No set passes. The number of sets examined is compared with the binomial coefficient.

    g++ -std=c++20 -O3 -march=native check.cpp -o check
    ./check 13

This took 45 seconds on one core; `./check` without an argument stops at 12 cells. The output is stored in [check.log](check.log). With 13 cells 3600 sets pass, so statements 1 and 2 alone cannot improve the bound. Whether a part of 13 cells really occurs in a square with distinct positive numbers is not decided here.
