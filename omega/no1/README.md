# With one doubled and nine single primes the number 1 is obligatory

Let Ω(P)=11, ω(P)=10 and suppose the square does not contain the number 1. Then the number f of separate primes is at most 10. According to the [previous results](../README.md), the number of cells with three or four factors is at least four, and the total excess over degree two equals f−6. Hence f=10, four cells have exactly three prime factors each, and there are no cells with four factors.

In the [catalogue](../ten/README.md) there are exactly 1870 schemes under these conditions, with the diagonals taken into account. The canonical table orders is obtained by the [method of comparing pairs of lines](../ten2/README.md). No checks by moduli are used in this part. To build both tables again and to check all integer coefficients of proof and more, run the following commands with asserts enabled.

    awk '($0!~/_/) {s="";for(i=2;i<=NF;i++)if(length($i)>2)s=s length($i); if(s=="3333")print}' ../ten/grids >again
    cmp again input
    g++ -std=c++20 -O3 -march=native -fno-strict-aliasing ../ten2/order.cpp -o order
    ./order <input >orders2
    cmp orders orders2
    python3 -B check.py

The certificates have the same format as for [433, 443, 444](../o10high/README.md), with four higher cells. A nested splitting by two gaps admits further splittings in one of the resulting branches. In every leaf of the tree a positive coefficient without variables that could vanish is required.

For the 72 orders with a null record the certificate is stored in more under the line number of orders, counted from one. Here shifts are used, following the [method of the profile 433](../sf11/433/README.md). If the primes are arranged in decreasing order, then qᵢ=1+bᵢ+Σⱼ≥ᵢuⱼ with b=(18,16,14,12,10,8,6,4,2,1) and uⱼ≥0. This follows from the fact that different odd primes differ by at least 2 and the last two primes by at least 1. In a min record the conditions are split by the smallest prime. If the minimum is 2 or 3, the last gap is fixed and the first nine are free. For the minimum 2 the same b is taken, and for 3 one takes (20,18,…,2). If the minimum is at least 5, one takes (22,20,…,4) and all ten gaps are nonnegative. For every shift the checking program expands the original line sums as polynomials again. The coefficients of the combination are nonnegative and the constant term is positive.

[The summary of the exact check](verified) covers 184 174 orders. In 171 668 cases constant weights were sufficient, 9450 cases required a splitting by gaps, linear weights were used in 2984, a shift in 71, and a shift with a splitting by the minimal prime in one. There are no restrictions on the sizes of the primes or on the sum.

The search for the weights can be repeated with NumPy and SciPy in a separate copy. In the faster method last2.py the numbers are recovered through integer reduction to echelon form. Initial coefficients were also proposed by last.py. These numerical programs are not needed to check the stored certificates.

    bash stage.sh
    bash next.sh
    export OPENBLAS_NUM_THREADS=1 OMP_NUM_THREADS=1
    python3 -B finish.py >progress.log
    python3 -B last2.py >last3.log
    python3 -B check.py
