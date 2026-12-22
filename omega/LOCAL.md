# How many prime factors remain outside a cell

Here Ω counts prime factors with multiplicity. For any cell x put q=P/x. There are r=2 lines through the cell, and r=3 on the diagonals. After x is removed, their remainders consist of r disjoint 5-sets with product q. Among the 5r numbers there are at most one number 1 and at most ω(q) primes. The others have degree at least two. Therefore

    r Ω(q) ≥ 2(5r−1) − ω(q) ≥ 10r−2−Ω(q).

For r=2 we get Ω(q)≥6 and for r=3 we get Ω(q)≥7. Neither condition depends on bounds on S or P.

If Ω(q)=6, the cell is off the diagonals and all six primes in q are distinct. The ten numbers are the number 1, six primes and three products of two primes. The 5-set with the number 1 contains two primes and two pairwise products; the other contains four primes and one pairwise product. Every prime must occur in each 5-set, and exactly once as a separate cell. Denoting the primes by the letters a,b,c,d,e,f we get, up to permutations,

    1, ab, cd, e, f
    a, b, c, d, ef.

Hence (a−1)(b−1)+(c−1)(d−1)=(e−1)(f−1). In particular, for Ω(P)=11 no cell can have degree greater than five, and on the diagonals the degree is at most four.

For Ω(q)=7 and r=3 the fifteen numbers must again consist of one number 1, seven distinct primes and seven pairwise products. The 5-set with the number 1 contains one prime and three pairwise products, and each of the others contains three primes and two pairwise products. On any diagonal with such a cell the number 1 must belong to at least one of the three lines through the cell.
