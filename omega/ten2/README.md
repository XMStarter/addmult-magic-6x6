# Two cells with one doubled prime

For Ω(P)=11, ω(P)=10 all 273 schemes with two cells of degrees 3 and 4 and all 23 schemes with two cells of degree four are selected from the [full catalogue](../ten/README.md). All other cells have degree at most two. Schemes that repeat under the symmetries of the board are allowed here. There are no bounds on the sizes of the primes. The rows, the columns and both diagonals take part from the very beginning of the construction of the catalogue.

After the [comparison of the sums on ordered primes](order.cpp) 882 cases remain. The method is explained in the description of the [catalogue](../ten/README.md) and in the [description of the pairwise comparisons](../e22/README.md). On every scheme all 10! orders are considered. The arrays of the exponents of the cells are sorted, so domination of the rows of numbers implies domination of any corresponding products. The vector of the 55 pairwise coefficients and the two indicators of the high cells takes less than 64 bytes.

[The integer check](verified) passed for all 882 cases, 789 of them with constant weights and 93 with linear ones. To repeat it, run in this folder

    python3 select.py <../ten/grids >again
    cmp again input
    g++ -std=c++20 -O3 -march=native -fno-strict-aliasing order.cpp -o order
    ./order <input >orders2
    cmp orders orders2
    python3 verify.py

Every record in proof corresponds to one line of orders and is checked without external packages. The search used find.py and then repair.py with NumPy and SciPy. The latter restores an exact solution on the boundaries of the region of admissible weights. The additional ternary filter chart.cpp is not needed for this result.
