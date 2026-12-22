# Three triples and one doubled prime

In the [catalogue](../ten/README.md) for Ω(P)=11, ω(P)=10 the 6693 schemes with exactly three cells of degree 3 and the others of degree ≤2 are selected. In the file h3 the excess over degree two equals three. The [pairs of degrees 3 and 4](../ten2/README.md) are not considered in this part.

    awk '{n=0;for(i=2;i<=NF;i++)if(length($i)==3)n++;if(n==3)print $0}' ../ten/h3 >again
    cmp again input
    g++ -std=c++20 -O3 -march=native -fno-strict-aliasing ../ten2/order.cpp -o order
    ./order <input >orders2
    cmp orders orders2

After the comparisons 102 232 orders remain. The method of positive variables from the description of the catalogue is applied to them. In [fast.cpp](fast.cpp) the 12 linear combinations of the sums are supplemented by nine weak inequalities from the lower bounds on the primes and by at most three comparisons of triples. A matrix A is considered. Its rows contain the coefficients at the 55 quadratic monomials and at the three unknown higher terms. For every additional inequality one more column of the matrix contains 1 in the row of this inequality and zeros in the other rows. Hence a weight vector v satisfying vA≥0 gives nonnegative weights of the inequalities. If there is strict positivity in at least one of the first 58 columns, a contradiction is obtained.

To propose v, the first phase of the simplex method tries to solve A t=−A u with t≥0, where u contains 58 ones and the other coordinates are zero. On failure a possible v is extracted from the dual variables. In this method the search is not a proof. Only integer v that have passed the exact check are used. The other cases are passed on to a more general solver with linear weights.

    g++ -std=c++20 -O3 -march=native fast.cpp -o fast
    ./fast <orders >fastproof
    OPENBLAS_NUM_THREADS=1 OMP_NUM_THREADS=1 python3 -B finish.py >progress.log
    bash finalize.sh

The first phase gave 90 922 of the 102 232 certificates in 1.66 seconds of CPU time. Additional certificates are added to extra by line number, counted from one. When finish.py is called to continue, it reads extra. proof contains 90 930 certificates with constant weights, 11 278 with linear ones and 24 null lines. Every null line requires a separate certificate.

## The remaining 24 orders

In the check, the files with special certificates have priority over proof, and when an index coincides a later file has priority over an earlier one. [checkextra.py](checkextra.py) uses the following methods.

* quart gives two certificates with quadratic multipliers dᵢdⱼ.
* split gives three splittings by the sign of dᵢ−dⱼ. In every branch one variable is replaced by the sum of the other and a nonnegative remainder. A strictly positive coefficient at a monomial without the remainder is checked.
* more gives one certificate with linear multipliers and expansion of the higher monomials, following the [scheme of the other catalogue](../sf11/proofs/verify.py). For compatibility with the format of 11 primes one arbitrary larger prime without occurrences in the cells is added. Its variable does not affect the equality of the sums.
* full gives 17 certificates with direct expansion of the sums in the gaps in increasing order. The constant and linear terms are the same on all lines. All the linear combinations checked have zero sum of weights separately at every multiplier.
* offset gives the last case 96 764. The smallest prime is labelled 9 and enters the product twice. On one of the lines it divides exactly one cell, and on another two. If its value were 2, the parities of the sums would differ. Hence all ten primes are odd. If p₀<⋯<p₉ and p₋₁=1, then dᵢ=pᵢ−pᵢ₋₁−1 are strictly positive. Direct substitution of pᵢ=i+2+Σⱼ≤ᵢdⱼ and multiplication by monomials of degree 0,1,2 give a nonzero polynomial with nonnegative coefficients that must vanish if all sums are equal. The checking code expands every factor of each of the 36 cells.

For the final check of the stored certificates standard Python is sufficient, with asserts not disabled.

    python3 -B checkextra.py --all

All operations of the check are in integers. Without --all only the 24 separate certificates are checked. The search for the coefficients, when repeated, also uses NumPy, SciPy and the programs of the [catalogue without repetitions](../sf11/proofs/search). Logs of the form open or miss belong to intermediate methods. The final result of the check of all orders is written to [checked](checked).
