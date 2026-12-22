# Three cells of length 3

The profile 333 occurs 831 times in `../catalog`. The filter `../../square11/chart.cpp` leaves 718 schemes. Among them `../proofs/order.cpp` leaves 734 710 orders of the primes. Both algorithms are applied exactly as in the check of the profile 443, see `../proofs/README.md`. In all schemes the 14 lines, including both diagonals, are considered.

To reproduce, run `bash run.sh`. The first part `all.gz` contains one line per order. In 715 041 cases a combination with constant multipliers is given. A line `null` in the other 19 669 cases sends the corresponding order to the file `left.orders` for the second part of the check. The search does not have to be reproduced separately.

## Check of the constant multipliers

The file `intcheck.cpp` checks the certificate type 0 with one row. The order of the numbers in every row is as follows.

1. Fourteen integer multipliers of the sums of the lines, whose sum must be zero. The first six refer to the rows, the next six to the columns, the last two to the diagonals.
2. Nine nonnegative multipliers of the subtracted inequalities R_A−(bₖ−1)Xᵢ Xⱼ≥0, where i,j,k are the three ranks of A and bₖ is the (11−k)-th prime. Here R_A=Xᵢ Xⱼ Xₖ. The three high cells are sorted by their original symbols, and then inside every cell the pairs i<j are enumerated in the lexicographic order of the ranks.
3. One nonnegative multiplier for every subtracted inequality R_A−R_B≥0, when the ranks in A are componentwise not larger than the ranks in B. The ordered pairs of different high cells are enumerated in the same order.

All operations are exact. The absolute value of the input coefficients is bounded by 10¹⁰. Every line has at most 18 pairs, counting the pairs inside the cells with three symbols. The two successive partial summations only collect subsets of the original coefficients, and the check of the symmetric positions adds at most two such numbers. Even the crude bound 2·(14·18+9·30)·10¹⁰ is less than 2⁶³. The remainders R_A have still smaller coefficients. No step uses overflowing arithmetic.

A nonzero certificate must give only nonnegative coefficients of the monomials dᵢdⱼ and of the remainders R_A, including at least one positive coefficient. All dᵢ and R_A are positive. This contradicts the equality of the sums, under which the result after the subtraction of nonnegative expressions is nonpositive.

## Search

The program `search/fast.cpp` uses the simplex method to find the multipliers. The program `search/liftfast.cpp` tries linear multipliers of the differences of the sums. They use rounding and therefore do not take part in the check. The original classification and the checks do not depend on the reproducibility of floating-point computations.

## The other 19 669 orders

For them `left.gz` contains certificates that are checked by `validate.py`. The ordinary certificates 0 and `mixed` have the meaning given in `../proofs/README.md`. For 29 more orders a shift of the gaps between the primes is used. This computation does not require division by variables.

Let p₀>...>p₁₀ be the primes in the given order. Introduce numbers bᵢ and an integer L such that

    pᵢ = bᵢ + Σ_{i≤j<L} uⱼ,    uⱼ ≥ 0.

The single choice b=(21,19,17,15,13,11,9,7,5,3,2) and L=11 is possible for any 11 different primes. Indeed, u₁₀=p₁₀−2, u₉=p₉−p₁₀−1, and for i≤8 we have uᵢ=pᵢ−pᵢ₊₁−2, since both primes are odd. This choice was enough for 27 orders; the kind of the certificates is `shifted`.

For the two remaining ones, numbers 14 697 and 16 066 counted from one inside `left.orders`, a certificate `min` covers all three possibilities.

| Smallest prime | b | L |
| --- | --- | ---: |
| 2 | 21,19,17,15,13,11,9,7,5,3,2 | 10 |
| 3 | 23,21,19,17,15,13,11,9,7,5,3 | 10 |
| ≥5 | 25,23,21,19,17,15,13,11,9,7,5 | 11 |

For L=11 in the last row u₁₀=p₁₀−5. The other gaps are nonnegative for the same reasons. For L=10 the last prime is fixed, and one may take u₁₀=0.

One block of a certificate contains 12 rows of 14 integers with zero sum of every row. They combine the original full sums of the 14 lines linearly. The result of the first row is taken without a multiplier, and the other eleven are multiplied by u₀,...,u₁₀ respectively. If all sums are equal, the result is zero. The check computes every cell anew as a product of linear forms in u. For the total polynomial all coefficients are nonnegative and the constant term is strictly positive. This excludes equality to zero even on the boundary with some uⱼ=0.

To repeat the numerical search after the check is reproduced, one can run `bash search/attempt.sh`. NumPy and SciPy are needed as well. Alternative results are checked by the same two programs. With different rounding in the simplex method a repeated search may fail to find some of the certificates, so the attached data are checked separately.

## Result

The second part of the check confirmed 18 863 certificates with multipliers linear in d, 777 with an expansion of the higher monomials, 27 with the general shift and two with three shifts each. This excludes the profile 333.

Together with the exclusions of the smaller profiles and of the profiles 43 and 5 this gives h≥4 for Ω(P)=ω(P)=11, where h=Σₓ max(Ω(x)−2,0) over all cells. If e equals one when there is a cell with the value 1 and zero otherwise, the number of primes among the cells equals 6+h−2e. It is at least ten without the number 1 and at least eight when it is present.
