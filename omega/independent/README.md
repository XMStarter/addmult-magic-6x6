# Arrangements for the product a²b²c²p₁p₂p₃p₄p₅

The program `join.cpp` builds all arrangements of the cell sets of `../boards2` up to the admissible symmetries. The products in all rows, in all columns and on both diagonals are taken into account from the start. The file `solutions` lists the schemes that still need a check of the equality of the sums. The number of a cell set in this file starts from 1; the next 36 numbers are the numbers of its cells, counted from 0, in row order. Duplicates under symmetries are allowed. For all the schemes printed, `parity.cpp` checks independently that every cell is present exactly once and checks all 14 vectors of multiplicities.

## 1. Two kinds of masks

Each of the five single prime factors pᵢ occupies exactly one cell in every row, column and diagonal. Among the 6! permutations there are only 96 such masks.

The positions of one of a,b,c are given by a matrix of 0,1,2 with sum 2 on every line. For the rows and columns this is a bipartite multigraph of degree 2. It splits into even cycles, where two parallel edges are possible. Alternating the colours gives a sum of two permutation matrices. Hence it suffices to enumerate the pairs of permutations that together have exactly two hits on each diagonal. Duplicates are removed by the union and the intersection of the masks. 14 763 different matrices are obtained.

## 2. Removal of symmetries

The permutations σ of the rows with σ(i)+σ(5−i)=5, numbering from zero, are allowed. To the columns one applies σ, or σ composed with the reversal of the order. Transposition is also possible. All 192 transformations preserve the pair of diagonals. The group is transitive on the 96 masks of a single factor; for every mask the program checks that there are two transformations taking it to mask number zero.

Within one of the input cell sets two single labels cannot have the same mask. Such labels would need six different cells containing their product. Apart from the pair itself this means at least five cells of degree at least three, although the total excess of the degrees over two for such cells does not exceed four. The latter bound follows from the sum of degrees 66 over the whole board, from the presence of at most one number 1 and of at most eight single primes.

Therefore we choose an unordered 5-set of different masks containing mask zero. We compare it with its images under all transformations that take one of the five masks to zero. If there is a lexicographically smaller sorted 5-set, the variant is skipped. Of the 3 183 545 5-sets, 319 581 remain. The renamings of the single labels are fully taken into account at the next step.

## 3. Matching with the cell sets without repeating work

Consider in every cell only the subset of its single labels. This is a five-bit number j. The shape of an arrangement is given by the 32 numbers of cells with the different j. The program groups the input cell sets by these shapes up to all permutations of the five labels. Every shape has a representative. For every labelling of a shape one permutation into the representative is stored, and for the representative itself all automorphisms are kept. Hence, to compare with a 5-set of masks, it suffices to transfer both labellings to the representative and, in addition, to permute the labels of the input labelling by all automorphisms. All admissible correspondences are enumerated in this way.

The 32 779 cell sets have 118 shapes in total. 37 512 of the remaining 5-sets fit them. With the renamings there are 44 613 989 combinations of a cell set and a 5-set, but the work with every doubled factor is done once per 5-set.

## 4. Joining with the doubled factors

For the matrix of one doubled factor, the number of positive exponents and the number of twos are counted inside every nonempty class j ≠ 0. The total number of twos on the board is known in addition. This is enough to recover the distribution in the class j=0, since the sum of the exponents over the board is 12. Even without the recovery these are necessary conditions. For every class of size h each counter is given as many bits as h takes in binary notation, and three bits suffice for the total number of twos. The packing is checked not to exceed 64 bits.

By these data the 14 763 matrices are distributed into lists. For every triple of required lists we start with the two shortest and check, for every pair of doubled factors, the four cardinalities of the intersections of the sets where their exponents are at least 1 or 2 respectively. The individual counters do not exceed 12, and four bits are reserved for each.

109 979 triples of matrices survive up to the final comparison with their cell set. In a cell the code 27j+α+3β+9γ is computed, where α,β,γ are the exponents of a,b,c. We require that all 36 codes coincide, without repetitions. This gives 11 131 arrangements from 5 634 input cell sets, still without a check of the sums. The time on the control machine is about 15 seconds of CPU.

## 5. The first binary digit in the condition on the sums

For a letter u put Xᵤ=u−1 and λᵤ=v₂(Xᵤ). The prime 2 cannot occur with multiplicity two in any cell. Indeed, one of a,b,c would then equal 2, and a line through this cell contains exactly one even number. By the parity of the sums the same must hold in all rows. In all six even cells the prime two then has multiplicity two. Only one of them can equal 4, so at least five cells of degree at least three are required. This contradicts the bound of section 2.

We expand every monomial as a product of the 1+Xᵤ with multiplicities. In the line sums the constant and linear terms are the same. Consider all pairs of letters that occur together in some cell, including pairs of equal letters. The number m = min(λᵤ+λᵥ) over these pairs is positive. The contribution of every term of degree three or higher is even after division by 2ᵐ, since at least one factor with positive binary valuation can be split off, leaving at least two other factors. For the sums to be equal it is necessary that the number of pairs with valuation exactly m has the same parity on every line. Pairs inside one monomial are counted with multiplicities. If a pair occurs twice in a cell, its contribution modulo 2 is zero, but it is taken into account when the minimum is determined.

As in the proof for the [product with exponents 3 and 2](../e32/README.md), to build all sets of minimal pairs one takes the polytope 0 ≤ yᵤ ≤ 1 with yᵤ+yᵥ ≥ 1 on all pairs. The choice yᵤ=min(1,(λᵤ+1)/(m+2)) leaves equality exactly on the minimal pairs. At the vertices the coordinates take only the values 0, 1/2, 1. Indeed, in the graph of the active equalities every component with a boundary coordinate contains only zeros and ones, and in a component with an odd cycle all values are 1/2. A bipartite component without boundary coordinates can be shifted with opposite signs in its two parts, which is impossible at a vertex. The set of pairs with equality at an arbitrary point is the intersection of such sets at the vertices of its convex representation.

`parity.cpp` checks the 3⁸ assignments and closes the family of the equality sets under intersection. After the parity check 5 183 arrangements remain. Each needs an additional check.

## Reproduction

Run in the folder `independent`, with the list `boards2` one level above. The assert checks must remain enabled.

    g++ -std=c++20 -O3 -march=native join.cpp -o join
    ./join < ../boards2 >solutions 2>join.log
    g++ -std=c++20 -O3 -march=native parity.cpp -o parity
    ./parity < solutions >left 2>parity.log
