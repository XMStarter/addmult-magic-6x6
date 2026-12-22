# Additional filter of the intervals for S

The input consists of the lines P Smax p₁ … pₖ produced by candidates.cpp. Now the column conditions are required as well. The file tighten2.cpp implements the following necessary conditions.

## Admissible cell values

For any cell x the product of the other five numbers of its row equals q = P/x. Their sum is at least 5·q^(1/5). For q > 1 consider its largest prime divisor p. This row and this column each contain a multiple of p outside the cell x. These two numbers are distinct, so one of them, z, is at least 2p. In the corresponding line, again by the inequality between the arithmetic and the geometric mean,

    S ≥ x + z + 4·(q/z)^(1/4).

For z ≥ q^(1/5) the right-hand side is non-decreasing in z. Hence if 2p ≥ q^(1/5) we also use the lower bound at z = 2p. The roots are rounded up by an integer binary search. For q ≤ 4·10⁹ the upper ends 512 and 1024 suffice, since 512⁵ ≥ 5⁵·q and 1024⁴ ≥ 4⁴·q/(2p).

This gives thresholds on S for every divisor 1 ≤ x ≤ Smax−15. Between neighbouring thresholds the set D of available values does not change. On every such integer interval [L,H] we check that D contains at least 36 numbers and at least six multiples of each p dividing P.

## Rank estimates

Consider the values of the square in increasing order x₁ < … < x₃₆. The lower bounds a_i are obtained from the first 36 elements of D with an additional restriction on the last six. The maximum of every row is at least (S+15)/6, because the other five numbers are at least 1,2,3,4,5 smaller than the maximum. Therefore for x₃₁,…,x₃₆ we take six consecutive elements of D starting not earlier than the 31st and not below ceil((L+15)/6).

For the r-th largest number y of a row

    r·y + c_r ≤ S,    c_r = r(r−1)/2 + (6−r)(7−r)/2.

Consequently x_{42−6r} does not exceed (H−c_r)/r. This applies to r from 1 to 6, since at most r−1 numbers of each row can exceed the corresponding threshold. The upper bounds b_i are taken from D successively from the highest ranks to the lowest, each time choosing the largest admissible value that is smaller than the previous one and satisfies the current threshold.

## Estimate of the sum from the product

Let f(t) = 2²⁰·log₂(t). For any j with a_j < b_j put

    v_i = a_i   for i ≤ j,    v_i = b_i   for i > j,
    μ = (f(b_j)−f(a_j))/(b_j−a_j).

Then f(x_i)−f(v_i) ≥ μ·(x_i−v_i) for all i. Indeed, the slope of a secant of the logarithm decreases when either endpoint increases. Hence for i ≤ j the secant from a_i to x_i has slope at least μ, and for i > j the secant from x_i to b_i has slope at most μ. Equal endpoints give a zero difference. Summing, we get

    6S ≤ ∑ v_i + (6f(P)−∑ f(v_i))/μ.

In the code Lg(t) = lg(t) is such that Lg(t) ≤ f(t) < Lg(t)+2. Therefore 6f(P) is bounded above by the sum of 6·e·(Lg(p)+2) over the prime powers in P. In the budget, ∑ Lg(v_i) is subtracted from this estimate. We start with v = a. If the budget is negative, the given P is impossible on the interval by monotonicity of the logarithm. Then, from the end, a_i is replaced by b_i while the budget stays non-negative. At the first inadmissible replacement we choose j equal to the current i and apply the formula, substituting the previous non-negative budget for the numerator and (Lg(b_j)−Lg(a_j)−2)/(b_j−a_j) for μ. This rounding is on the safe side. If all 36 values have been replaced, 6S ≤ ∑ b_i suffices.

The function lg starts from the exact normalisation n = 2^j·v/2³⁰ with 2³⁰ ≤ v < 2³¹. At each of 20 steps the normalised number is squared, the exponent j is doubled, and if necessary the result is divided by 2 with j increased by 1. The new v is rounded down to an integer. At each such step the loss in the base-2 logarithm is less than log₂(1+2⁻³⁰) < 2⁻²⁹. All previous losses are doubled. Over 20 steps the total loss is less than (2²⁰−1)·2⁻²⁹ < 1. At the end less than one more unit, from the remaining mantissa on the logarithmic scale, is discarded. Hence the estimate Lg(t) ≤ f(t) < Lg(t)+2 holds. The squares of v are strictly below 2⁶² and are computed with unsigned 64-bit operations. For input from candidates.cpp all t ≤ 15950, so f(t) < 14·2²⁰ and f(t+1)−f(t) > 90. The product of (b_j−a_j) and the budget is computed in a signed 64-bit type. The budget is ≤ 6·(32·2²⁰+64), and the other sums fit into a signed 32-bit type.

## Reproduction

    g++ -std=c++17 -O3 tighten2.cpp -o tighten2
    ./tighten2 544 < e544 > ranges544

The output format is P L₁ H₁ … Lₘ Hₘ. Each pair L,H gives a closed interval. The input has 88 374 products and 28 029 441 pairs. The output has 44 154 products, 157 920 intervals with 10 438 120 pairs, and S ≤ 2955.
