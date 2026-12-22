# Audit of the ternary filter

The sources chart.cpp and tight.cpp and the justification in [../three](../three/README.md) were studied. No false exclusions were found under the checked input conditions. A repeated run of the full ternary filter was not part of this review.

## Input and linear algebra

* In `invariants.cpp` a whole byte is allotted to every exponent. In all 301225 schemes the 36 cells are pairwise distinct as exponent vectors. On each of the 14 lines the multiplicities are 2,2,1,1,1,1,1,1,1. The number 1 is present in 300480 schemes. The maximal length of a word is five.
* In `basis.cpp` addition and negation are checked on each of the 32 coordinates of the packing. In 5120 systems ordinary Gaussian elimination over the field of three elements gave the same solvability and the same dimension of the projection of the kernel as Basis. The returned solutions and dependency vectors satisfy the reduced equations. Every new dependency vector includes the mark of the variable added last, which is absent from the previous vectors.

The commands, run in the folder of the audit with the paths to the reference program and to the original file of schemes:

```sh
grids=../grids
odd9=../three
g++ -std=c++20 -O3 invariants.cpp -o invariants
./invariants < "$grids"
g++ -std=c++20 -O2 -Wno-return-type -I"$odd9" basis.cpp -o basis
./basis
```

The second test includes chart.cpp with the original main renamed. The renamed function is not called.

## Special cases

1. For m=0, in unit at most one letter is zero mod 3, and then it is the prime 3 itself. After the remainder is divided by 3, such cells contribute only the signs of the products with exactly one occurrence of this letter. With two occurrences the contribution is a multiple of 3. In the subsequent steps of Chart and exact3 the letter remains fixed. For m>0 the case of the prime 3 is not missed. For it X=2 has valuation zero and falls into the admissible lower levels. The fact that its subsequent digits are not fixed only enlarges the enumeration.
2. If all leading sums vanish in the earlier cells, all cells with at least one leading edge are removed. The others have a strictly larger minimum. The requirement of belonging to the span of the removed columns is correct by the exact integer equality and the coincidence of the ranks, and not only by the vanishing of the previous digit. If the rank is in doubt, the branch is kept.
3. The old levels below half of the minimum remain initial levels when it grows. The former attained middle becomes the next level as a whole. The known signs can be kept after the common normalisation, since at the first step both orientations of the cubic contribution are taken into account in lift.
4. At the next digit the valuation patterns (0,1,1) or (1,1,1) are possible for a triple. In the first case both unit valuations belong precisely to attained neighbours of the lower letter, since there is an edge to it. Undetermined letters of M are not needed for this triple. The mutations of the coefficients in the enumeration of M concern only the letters without a fixed sign. The corrections to the nonzero and zero leading coefficients are accounted for in jac.
5. For tight.cpp, with full rank in the eight variables the lifting is unique for a fixed 3. The recovery of fractions serves only as a hint; after it, exact coincidence of all sums is required. A failure of the recovery does not discard the branch. In familyQ the elimination at each pivot column scales all the represented classes uniformly. The marking of coinciding monomials is admissible by the bound on the minors, which is preserved after the difference of exponent vectors is added.
