# A bound on the largest cell for two prime divisors

Let all the numbers be distinct positive integers, and let every row have sum S and product P = pᵃqᵇ ≤ 10¹⁸, where p < q are primes. Denote the largest cell by m. Neither the columns nor the diagonals are used here.

When a cell x is decreased by Δ ≥ 0 and a cell y ≥ x of the same row is increased by Δ, the product does not increase, since (x−Δ)(y+Δ) = xy−Δ(y−x+Δ). A set of cells can be decreased simultaneously in order of magnitude. Indeed, the k-th smallest cell is at least the k-th smallest number pⁱqʲ with non-negative exponents, which in turn is at least the k-th smallest number 2ⁱ3ʲ.

Keep the maximum of every row and decrease the other 30 cells, in order, to the first 30 numbers 2ⁱ3ʲ, adding the differences in every row to its maximum. Now the five cells other than the increased maximum add up to at most 1327 = 216+243+256+288+324. The product of these 30 cells exceeds 76010743⁶. If S > 1327, then P⁶ ≥ (S−1327)⁶·76010743⁶. For any S we get m < S ≤ 1327+⌊P/76010743⌋.

Repeat the argument from the start. Denote by d₁,d₂,… the numbers pⁱqʲ in increasing order, F = d₁⋯d₂₄ and T = d₂₁+d₂₂+d₂₃+d₂₄. In every original row keep the two largest cells M > Y and decrease the remaining 24 cells to d₁,…,d₂₄, transferring the differences of every row to its Y. The resulting Y′ satisfies
- 5Y′ ≥ S−M, since Y′ is at least as large as the four decreased cells of its row,
- Y′ ≥ S−M−T, by the bound on the sum of these four cells.

Taking S ≥ m+15 into account, assign to every M from the list dᵢ with (m+15)/6 < M ≤ m the price
`M·max(⌈(m+15−M)/5⌉, m+15−M−T)`.
All six row maxima are distinct and belong to this list. Hence it contains at least six numbers, and F multiplied by the product of the six smallest prices does not exceed P⁶.

The script `second.py` enumerates m within the first estimate and applies the second one. For all 13 prime pairs with d₁⋯d₃₆ ≤ 10¹⁰⁸ we get m ≤ 19 131 876. The parameters i = 0,…,59 and j = 0,…,37 cover all numbers pⁱqʲ ≤ 10¹⁸. If this list contains fewer than 36 numbers, there is no candidate m.
