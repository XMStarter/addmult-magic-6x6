# Three high cells, one or more of degree four

Here P=p₀⋯p₈p₉² and the ten primes are distinct. A cell with at least three prime factors, counted with repetitions, is called high. The profile 443 means, for example, two cells with four prime factors, one with three and the others of degree at most two.

## Selection of the schemes and orders

In the [full catalogue](../ten/README.md) the 14 equalities of the products already hold for every scheme and all 36 monomials are distinct. The program select.py chooses the schemes with three high cells of maximal degree four. They are written to input in the order of the profiles 444, 443, 433, keeping the original order within every profile.

[order.cpp](../ten/order.cpp) considers all 10! orders of the primes per scheme. The same comparison of lines and of pairs of lines is applied as for maximal degree five in the description of the catalogue. The vectors contain the 55 quadratic coefficients and three coordinates of the high cells. The sizes of the primes are not needed at this stage. The remaining orders are written to orders. The first column is the number of the scheme in input, counted from one, followed by the number 10 and the indices of the primes in decreasing order.

## Inequalities by ranks

Let q₀>⋯>q₉ be the primes in decreasing order, Xᵢ=qᵢ−1 and dᵢ=Xᵢ−Xᵢ₊₁, where X₁₀=0. All d are strictly positive. For b=(29,23,19,17,13,11,7,5,3,2) we have qᵢ≥bᵢ.

When every cell is expanded as a product of brackets 1+Xᵢ, the constant and linear terms give the same sums on all lines. The rest consists of the sum of the pairwise products of the X and of an additional quantity T for every high cell. T contains all products over three or more positions of the given cell. A cell of degree three has one such term, a cell of degree four has five. When a letter is repeated, the two corresponding positions still count as different.

Choosing two positions with ranks i,j in a high cell, we keep only the terms of T that contain these positions. This gives

    T ≥ XᵢXⱼ (∏ bₖ − 1),

where the product involves all other positions of the cell.

Suppose two high cells have lists of ranks u and v sorted in increasing order. If |u|≥|v| and uᵣ≤vᵣ for all r<|v|, then

    T(u) ≥ T(v) ∏ b_{uᵣ}    over |v| ≤ r < |u|.

For equal lengths this is a termwise comparison with the empty product equal to 1. For lengths 4 and 3 the two terms of T(u) that contain the first three positions suffice. Their sum equals X_{u₀}X_{u₁}X_{u₂}q_{u₃}, which proves the required strengthening.

## Integer certificates

A line of proof corresponds to the line of orders with the same number. An ordinary certificate contains one or ten vectors. The first 14 integers of every vector give a combination of the 14 sums with zero sum of coefficients. The other numbers are nonnegative and give the weights with which the differences of the left-hand and right-hand sides of the inequalities are subtracted from the combination. First come the bounds by two positions, then the comparisons of two high cells. The order is set in prepare of the program check.py.

If there is one vector, the resulting expression is used. If there are ten, each expression is multiplied by the corresponding d, from d₀ to d₉, and the results are added. If all 14 sums are equal, the result must be nonpositive.

When Xᵢ=dᵢ+⋯+d₉ is substituted, the quantities T are kept as three separate positive variables of nominal degree two. In check.py the pairwise coefficients are written as a matrix Q, where the entry in position (i,j) is the coefficient of XᵢXⱼ. Summation over the prefixes in both coordinates gives the coefficients for d, after which all coinciding monomials are taken into account, including those arising from a permutation of the indices. Nonnegativity of all coefficients and strict positivity of at least one are incompatible with a nonpositive value.

A certificate of the form [i,j,A,B] gives a splitting into two cases. For dᵢ≥dⱼ put dᵢ=eᵢ+dⱼ and apply A. For dⱼ≥dᵢ replace dⱼ symmetrically and apply B. Both branches are checked. At the level of the matrix Q the substitution is carried out by adding row i to row j and then column i to column j in the first case, and the other way round in the second. Here eᵢ or eⱼ may be zero, so it is checked that there is a strictly positive coefficient at a monomial without this variable. The equality of neighbouring differences is thus covered too.

## Repeated check

Run from this folder under Linux with g++, x86 with AVX2 and AVX-512BW, Python 3 and cmp:

    sh run.sh

Enabled assert checks are needed. The script rebuilds the selection and the order of the lines from ../ten/grids and then checks the certificates in Python integer arithmetic. The command python3 check.py checks the certificates only. For the first two profiles python3 check.py 4270 is sufficient.

In the search, fast.cpp with constant weights by the method of [three triples](../ten3/README.md) was applied first, then split.cpp for the splittings, and finish.py, find.py, repair.py with NumPy and SciPy for the remaining cases. The search relies on numerical methods, but the final proof uses only the separate integer check. If the search has to be repeated, run in a copy of the folder

    g++ -std=c++20 -O3 -march=native fast.cpp -o fast
    ./fast <orders >fastproof
    g++ -std=c++20 -O3 -march=native split.cpp -o split
    ./split 8000 <orders >sproof
    OPENBLAS_NUM_THREADS=1 OMP_NUM_THREADS=1 python3 -B finish.py
    python3 check.py

The first profiles were solved without splittings. Starting from line 8000 of orders the generator split.cpp additionally considers up to 45 splittings if the first algorithm left a line without a certificate. In finish.py a local cache extra may be used for orders processed earlier. A repeated search may give other certificates.

## Result

|Profile|Schemes|Orders after comparisons|Degree 2|Degree 3|Splitting|
|---|---:|---:|---:|---:|---:|
|444|14|102|83|19|0|
|443|459|4 168|3 752|416|0|
|433|4 188|44 922|40 945|1 076|2 901|
|Total|4 661|49 192|44 780|1 511|2 901|

Integer certificates are obtained and independently checked for all the remaining orders. The result of the check is in the file verified. Thus for Ω(P)=11, ω(P)=10 all three profiles are excluded, with no restriction on S.
