# A square with the number 1 and one doubled prime

Let Ω(P)=11, ω(P)=10. The [catalogue](../ten/README.md) contains 434 793 schemes that take both diagonals into account. Cells of degree five and higher, the cases without the number 1 and the cases with three or fewer cells of degree above two are already excluded. The remaining schemes are grouped by the degrees of the cells of degree above two, in decreasing order. To obtain the tables g… from the catalogue again, run in this folder

    python3 -B select.py

The [statistics](profile) give the sizes of all six groups. For the first group run the command below; for the second replace 4433 by 4333. The long intermediate files are omitted from the archive.

    bash run.sh 4433

The [comparison of pairs of lines](../ten2/README.md) gives o… with the admissible orders of the labels in decreasing order of the prime. Then the [filter](../compare10/README.md) creates the integer certificates p… and the remainder l… for a separate check. All these certificates are checked by the program checkfilter.py without floating-point arithmetic and without calls to a solver. Its report is stored in check… . The orders of the remainder are checked separately.

| Degrees | Schemes | Orders | Without splittings | With splittings | Check of the remainder |
|---|---:|---:|---:|---:|---:|
| 4433 | 2 504 | 51 581 | 49 136 | 1 918 | [527 of 527](../final4433/README.md) |
| 4333 | 27 351 | 682 155 | 648 758 | 28 307 | [5 090 of 5 090](../final4333/README.md) |
| 3333 | 49 457 | 1 324 016 | 1 258 158 | 53 431 | [12 427 of 12 427](../final3333/README.md) |
| 43333 | 46 689 | 2 741 904 | 2 653 711 | 69 538 | [18 655 of 18 655](../final43333/README.md) |
| 33333 | 155 047 | 9 185 678 | 8 892 970 | 225 678 | [67 030 of 67 030](../final33333/README.md) |
| 333333 | 139 125 | 16 090 566 | 15 793 448 | 209 807 | [87 311 of 87 311](../final333333/README.md) |

Complete exclusion is claimed for all six profiles of the table. The sum, the product and the primes themselves are not bounded from above in any way.

Instead of run.sh one can run [fast.sh](fast.sh) with the same argument. In it only the check of p… is replaced by an [independent implementation in C++](fastcert/README.md). On 4433, 4333 and 3333 the results of the two checks coincided. If GMP is available, a repeated check in arbitrary precision is possible.

For ω(P)=10 we have h=2+f−6≤6, where f is the number of cells that are primes and h is the sum of the excesses of the degrees above two. Hence four cells of higher degree with three or four cells of degree four are impossible. The three profiles considered exhaust the other possibilities with four cells. It follows that at least five such cells and nine primes among the 36 cells are necessary.

## Compression of the tables

The [packed variant](vector.cpp) produces the same list o… . It is run by `bash packed.sh 333333`. For two subsets s⊆t, 3¹⁰ addresses suffice instead of a square table 1024×1024. If the code of a subset is the sum of 3ⁱ over its members, the sum of the codes of s and t determines both subsets uniquely. The digit 2 means membership in s, the digit 1 means membership in t only. Hence addresses from 0 to 59048 suffice. For a fixed t the subsets s are traversed in increasing order, and the sum over s is obtained by adding one row to the already known sum without its lowest bit. The comparison of four lines with all 14 is done by one AVX-512 mask. The identity of the 51 581 lines for 4433 and of the 110 197 lines for the first 5000 schemes of 4333 was checked byte by byte. The times in the control runs were 5.27 against 1.95 and 13.94 against 4.03 CPU seconds.

After 33333 is excluded, only 333333 remains. Here h=6, so f=h+4=10. The other 36−1−6−10=19 cells contain two prime factors each, counted with multiplicity. For six schemes of the profile 33333 there is also an [alternative proof by powers of two](../two_adic/README.md).

After the [last check of 333333](../final333333/README.md) this case is excluded too. The primary rejection is reproduced by `bash packed.sh 333333`, and the final number of remaining orders is compared with [check333333](check333333). Then `python3 -B check.py` is run from the folder final333333, and all 87 311 certificates are checked.

**Thus for Ω(P)=11 one doubled prime is impossible for any positive integers and with no upper bound on the sum.**
