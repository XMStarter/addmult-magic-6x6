# Lower bounds on the primes for the three remaining orders

Here k=11 and all primes are distinct. The table gives the line numbers of the files p11 and g11, counted from one.

|Order|Scheme|Degree of the certificate|Positive coefficients|
|---:|---:|---:|---:|
|83949|90|2|67|
|104999|105|3|301|
|112749|112|3|307|

Denote the primes in decreasing order by q₀,…,q₁₀. Put Xᵢ=qᵢ−1 and dᵢ=Xᵢ−Xᵢ₊₁, where X₁₁=0. All d are strictly positive. Since there are eleven distinct primes, Xᵢ ≥ bᵢ holds for every i, where

    b = (30, 28, 22, 18, 16, 12, 10, 6, 4, 2, 1).

These are the first eleven primes in reverse order with one subtracted. For each of the two triples of indices i<j<k denote the product XᵢXⱼXₖ by T. We introduce the three weak inequalities

    T − bₖ Xᵢ Xⱼ ≥ 0,
    T − bᵢ Xⱼ Xₖ ≥ 0,
    T − bⱼ Xᵢ Xₖ ≥ 0.

Every JSON record holds one row of coefficients or eleven rows. The first 14 numbers of a row give a combination of the 14 sums with zero sum of coefficients. After the brackets in the cells are expanded, the constant and linear terms vanish, since every letter occurs once on every line. The pairwise products of the X and the corresponding T remain. The last six numbers of a row serve as nonnegative weights with which the left-hand sides of the inequalities are subtracted from the combination. The triple met first in row-by-row order comes first, then the second one. Within a triple the order is that of the formulas above.

If there are eleven rows, each expression is multiplied by the corresponding d, from d₀ to d₁₀, and the results are added. If there is one row, the multiplier is one. If all 14 sums are equal, the result must be nonpositive.

The checking program substitutes Xᵢ=dᵢ+⋯+d₁₀, keeping the two T as separate positive variables of nominal degree two. All coefficients of the resulting polynomial are nonnegative and at least one is positive. Hence the value is strictly positive even when one or several X attain their lower bounds. This contradiction excludes the order in question.

For the check in integers run, from the folder heavy2,

    python3 primebounds/verify.py

Python with the standard library and with asserts enabled is required. From the folder heavy2 the files model.py, g11 and p11 are used. The file verify.log contains the result of a run.

To search for the certificates again through solve.py, NumPy and SciPy run

    OPENBLAS_NUM_THREADS=1 python3 primebounds/find.py

The program writes the files .generated, checking the certificates before writing. Different exact certificates may result because of the numerical search method.
