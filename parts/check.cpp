// Exhaustive check of the lemma on parts, using rows and columns only.
// For every set F of k cells of the 6x6 board, 1 <= k <= K, three necessary conditions are tested:
//   (0) every row and every column contains a cell of F;
//   (1) all rows and columns with exactly one cell of F share that cell,
//       and both lines through it contain no other cell of F;
//   (2) no cell of F lies in a row with exactly two cells of F and in a column with exactly two cells of F.
// The program prints the number of sets examined, which must be binomial(36,k), and the number of sets that pass.
// Usage: check [K], default K = 12.
#undef NDEBUG
#include <bit>
#include <cassert>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
using u64 = std::uint64_t;

static u64 line[12]; // six rows, then six columns; cell (i,j) is bit 6i+j

static bool passes(u64 F) {
    int n[12];
    for (int l = 0; l < 12; l++)
        if (!(n[l] = std::popcount(F & line[l]))) return false;
    u64 single = 0;
    for (int l = 0; l < 12; l++)
        if (n[l] == 1) single |= F & line[l];
    if (std::popcount(single) > 1) return false;
    if (single)
        for (int l = 0; l < 12; l++)
            if ((line[l] & single) && n[l] != 1) return false;
    u64 rows = 0, cols = 0;
    for (int l = 0; l < 6; l++) {
        if (n[l] == 2) rows |= line[l];
        if (n[l + 6] == 2) cols |= line[l + 6];
    }
    return !(F & rows & cols);
}

int main(int argc, char** argv) {
    const int K = argc > 1 ? std::atoi(argv[1]) : 12;
    assert(K >= 1 && K <= 35);
    for (int i = 0; i < 6; i++)
        for (int j = 0; j < 6; j++) {
            line[i] |= u64(1) << (6 * i + j);
            line[6 + j] |= u64(1) << (6 * i + j);
        }
    u64 binomial = 1;
    for (int k = 1; k <= K; k++) {
        binomial = binomial * u64(37 - k) / u64(k);
        u64 examined = 0, passed = 0;
        for (u64 F = (u64(1) << k) - 1; F < (u64(1) << 36);) {
            examined++;
            passed += passes(F);
            const u64 low = F & -F, up = F + low; // next set with the same number of cells
            F = (((up ^ F) >> 2) / low) | up;
        }
        assert(examined == binomial);
        std::printf("cells=%d examined=%llu passed=%llu\n", k, (unsigned long long)examined, (unsigned long long)passed);
        std::fflush(stdout);
    }
}
