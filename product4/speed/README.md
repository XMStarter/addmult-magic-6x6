# Fast enumeration of anchor pairs

The variant fast.hpp is used instead of solve.hpp for the product3 algorithm. The list v must be passed to solve in non-decreasing order of the sixth, maximal element of a line. For this it suffices to insert, in the constructor of Groups in glue.hpp, immediately before targets.push_back(move(t)),

    sort(t.xs.rbegin(),t.xs.rend());

The lists for each S are built by insertion at the head of a linked list, so the order of the maxima is reversed. Removing lines during the compression in check preserves the order. The program checks this requirement with an assert. On other ranges the array sizes, the parameter bounds and the packing of values in the calling code have to be checked separately.

## Necessary conditions

Let x be the largest number of the square, and let A and B be the row and the column containing x, in either orientation. Both lines lie in the same group with maximum x. The groups are scanned in increasing order of the maximum. The masks prior and earlier store, respectively, the values and the lines met strictly before the group of x. The masks two and three mark the values of multiplicity at least two and at least three among all lines up to and including the group of x.

1. Every cell occurs in two different lines, its row and its column. Each of the five numbers y of A other than x must occur in a line L crossing A whose maximum is strictly smaller than x. Indeed, L is parallel to B and disjoint from it. Therefore all five y must belong to prior. The same argument applies to B.
2. Both diagonals cross every row and every column in two different cells, because the order 6 is even. In particular, at least two elements of each of A and B must belong to three.
3. For every y in A other than x, the set of possible L to try equals q = earlier & cross[A] & inc[y]. It must be non-empty. If it contains one or two lines and a single 512-bit vector suffices for the representation, the set of possible B can be intersected with the union of sep[L] over these lines. This removes only those B for which not even one admissible crossing line through y exists. With wider masks this optimisation is skipped.
4. The pair B,A is taken once, with the smaller index of B in the current group. The mask viable contains the lines that have already passed their own necessary conditions. Intersecting viable with cross[A] leaves exactly the pairs whose only common cell equals x. If no previous pair was found for B while it was processed, this does not prevent adding B to viable.

The rest of the time saving comes from the order in which the conditions are checked. In start, the existence of two diagonals is checked after the check that supporting lines exist. Once a domain with a single candidate has been found, further counting of the number of options for choosing the minimum is redundant; it suffices to check that all domains are non-empty. In dfs the non-emptiness check is done before choosing the smallest domain, at all depths. The encoding of a set of cells is taken from ready-made single-bit masks. The array id is cleared only at the values that were used.

## Comparison

    bash compare.sh
    python3 synthetic.py

g++ and the AVX-512 hardware instructions are used, as in product3. The original version of the search program is in base.hpp. The benchmark compiles only the mask widths actually used, 512 and 1536 bits. For small samples the generator genbench.cpp builds the lines by enumerating the divisors of P and then checks the compatibility conditions of the anchor lines on the five additional numbers. The timings include reading the prepared binary stream, check and solve. Building the whole catalogue of products is not part of the measurements.

The file cases contains a sample of one out of every 500 candidates P in (3·10⁹,4·10⁹] in the order of candidates.cpp for S ≥ 547, after which tighten2.cpp was applied. To reproduce the sample independently with the programs of the bound directory:

    ./candidates 4000000000 547 | awk '$1>3000000000 && (k++%500==0)' | ./tighten2 547 > cases

443 possible products were checked. 63 996 pairs (S,P) reached the input of check, and 33 294 pairs with 3 060 221 lines reached the input of solve. For a denser sample, the first 12 problems with 1220 or more lines before check were taken from the first four products of hard.cases with 547 ≤ S ≤ 750. In both variants the results are compared in the same order of the input records, and the original and the modified programs are each run twice.

In the separate test synthetic.py, 24 random permutations of the cell labels with 14 lines known to be compatible are given. The value P=0 switches off the numerical checks in blocks.hpp. This test checks only the combinatorial search; its inputs are not solutions of the Multimagie problem.

## Timing results

The log cmp.log contains two repetitions for each version. On the main sample the original version took 0.767 and 0.779 CPU s, the new version 0.638 and 0.586 CPU s. The gain in mean time is about 21%. The number of calls of start dropped from 5 252 257 to 1 886 244. The number of dfs runs from an initial pair is 1 365 710 for both versions, and the number of nodes is 2 268 102. The counter ac is measured at different places because the order of the checks changed, so it cannot be compared.

On the dense sample the original version took 0.333 and 0.301 CPU s, the new version 0.332 and 0.341 CPU s. No speed-up is established in this part. The number of calls of start decreased from 108 965 to 107 232; both versions have 103 248 root calls of dfs and 1 652 017 nodes. Therefore the gain over the whole region cannot be estimated from the first sample alone. The log synthetic.log confirms that the 48 synthetic tests passed.
