# Product filter for 6×6

Let a square contain 36 distinct positive integers, let every row sum equal S and every row product equal P ≤ B. The conditions on the columns and diagonals are not required yet. The algorithm outputs a superset of the pairs (P,S) for further checking.

## Estimate by 30 divisors

Remove the largest number from every row and denote the remaining 30 numbers, in increasing order, by y_i, i from 1 to 30. All of them are divisors of P. Let d_i be the first 30 positive divisors of P, and

    a_i = min(d_i, floor(S/6) − 30 + i),
    t_j = a_{5j+1} + … + a_{5j+5}   for j = 0,…,5.

Then

    P⁶ ≥ F(P,S) = (∏ a_i) · ∏ (S − t_j).

Indeed, y_i ≥ d_i ≥ a_i. Decrease every y_i to a_i, adding the difference to the maximum of its row. The row product does not increase, since (x+h)(y−h) ≤ xy for x ≥ y and h ≥ 0. After the transfer every maximum equals S minus the sum of the corresponding 5-set. To minimise their product, sort the sums of the 5-sets in decreasing order. If an earlier 5-set contains a value smaller than some value of a later one, swap these two values. The sum of the earlier 5-set increases and the sum of the later one decreases by the same amount. The product of the corresponding maxima strictly decreases, and both stay positive because a_i ≤ S/6. A minimising partition has no such inversions, so the 5-sets consist of consecutive a_i. This gives F.

Any non-decreasing lower bounds for d_i may be used. For fixed S the right-hand side is monotone in each a_i within [1,S/6]. When a_i grows from x to x+h, the product of the affected factors changes by h·(S−t_j−x−h) ≥ 0, since S−t_j ≥ S/6 and x+h ≤ S/6. When S grows, first the factors S−t_j increase, and then a_i can be increased. In particular F is monotone in S, which justifies the binary search.

For S ≥ 540 the d_i can be replaced by the numbers i. Then P⁶ ≥ 30!·(S−140)⁶, and 253000⁶ ≤ 30! gives the upper bound S ≤ U = floor(B/253000)+140. For every prime p dividing P, the six rows need six distinct multiples of p. The largest of them is at least 6p and at most S−15, so 6p+15 ≤ S.

## Enumeration of P

For P = p₁^e₁…pₖ^eₖ the primes are strictly increasing. The positive exponents are written in the original order, without sorting. Any decrease of the primes that keeps their order and distinctness does not increase any of the ordered divisors. This follows from a componentwise comparison of the divisors with the same exponent vectors.

The function exponents in candidates.cpp enumerates the exponent vectors on the first k primes with product ≤ B. By what was shown above, every possible P has such a vector. Numbers with fewer than 36 divisors cannot occur in the answer. Then rec chooses the next prime at each step. Until the suffix is chosen, it is filled with the smallest admissible subsequent primes. Denote the trial product by C and its last prime divisor by p. If C > B or F(C,max(S₀,6p+15)) > B⁶, all such continuations are excluded, including those with a larger value of the current prime. At the last step C⁶ is additionally checked instead of B⁶. If this last check fails, the loop continues. Success gives P = C, the lower bound Smin = max(S₀,6p+15) and the upper bound Smax from the same estimate F with right-hand side P⁶.

Divs stores the first 30 divisors, or all of them if there are fewer. To add a prime p with exponent e, the list is built by e merges. At step r the original list is merged with the list of the previous step multiplied by p. If a value is dropped by the truncation, 30 smaller values already preceded it in one of the lists. If p is larger than the 30th divisor, the new prime does not affect the result.

## Arithmetic bounds

The program is designed for 540 ≤ S₀ ≤ U and B ≤ 4·10⁹. Then U ≤ 15950, p ≤ 2656, a_i ≤ 2658. An intermediate product of five a_i is at most 2658⁵ < 2⁶⁴. Immediately after each multiplication of the 256-bit product it is compared with a threshold ≤ B⁶, so before the next multiplication the value does not exceed the threshold. The largest intermediate result is (4·10⁹)⁶·2658⁵ < 2²⁵⁶. In Big the carry is computed in an unsigned 128-bit type, and the final carry is checked by an assert. All divisor values are at most B, and trial products before the comparison with B are at most B·2656. The factorisation depth is below 32 because 2³² > 4·10⁹. The sieve is built up to floor((U−15)/6); for U ≥ 540 it contains more than enough primes, since the product of the first 10 primes already exceeds the upper bound B.

## Reproduction

    g++ -std=c++17 -O3 candidates.cpp -o candidates
    ./candidates 1000000000 544 > e544
    awk '{s+=$2-($NF*6+15>544?$NF*6+15:544)+1;if($2>u)u=$2}END{print NR,s,u}' e544

Each line has the form P Smax p₁ … pₖ. With these parameters there are 88 374 products, 28 029 441 pairs (P,S) and Smax ≤ 3205. The file e544 stores possible products, not squares that were found.

For a complete control check in Python, without fixed word sizes:

    python3 audit.py 1000000000 544 e544 > audit.log
    cat audit.log

The output is verified 88374 28029441 3205. The program enumerates the admissible products again, generating and sorting the divisors explicitly instead of using the merges of the C++ code. For every reported upper bound Smax it checks F(P,Smax) ≤ P⁶ < F(P,Smax+1) and that the list of primes matches. Omissions, duplicates and extra lines are checked. Both computations rely on the same mathematical justification of the cuts.
