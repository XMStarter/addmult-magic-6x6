// Annealing over 6x6 squares of distinct positive integers whose 14 line products are equal at all times.
// A move multiplies the cells of a mask m by r^m, where all 14 line sums of the integer matrix m are zero, or
// multiplies one cell of every line (a diagonal transversal) by r. The objective is the sum of the deviations of the
// 14 line sums from their median, divided by the median, plus ALPHA times the number of lines outside the largest
// group of equal sums.
// Usage: [RMAX=..] [ALPHA=..] anneal starts.txt SEED STEPS RUNS VMAX PREFIX [transversal share] [T0] [T1]
// Squares with at least 13 equal sums are written to PREFIX.near, complete solutions to PREFIX.sol.
#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long u64;
typedef __int128 i128;
static u64 rs;
static inline u64 rnd() {
    rs ^= rs << 13;
    rs ^= rs >> 7;
    rs ^= rs << 17;
    return rs;
}
static inline double urand() { return (rnd() >> 11) * (1.0 / 9007199254740992.0); }
struct Mask {
    vector<pair<int, int>> c;
};
vector<Mask> masks;
vector<vector<int>> trans;
int lineOf[36][4], nl[36];
void initLines() {
    for (int i = 0; i < 6; i++)
        for (int j = 0; j < 6; j++) {
            int c = i * 6 + j, k = 0;
            lineOf[c][k++] = i;
            lineOf[c][k++] = 6 + j;
            if (i == j) lineOf[c][k++] = 12;
            if (i + j == 5) lineOf[c][k++] = 13;
            nl[c] = k;
        }
}
// enumerate {-1,0,1} masks, support <= SUP, all 14 line sums zero
vector<array<int, 6>> rowpats;
int cur[36];
int SUP = 8;
void dfs(int r, int sup, int* cs) {
    if (r == 6) {
        for (int j = 0; j < 6; j++)
            if (cs[j]) return;
        int d1 = 0, d2 = 0;
        for (int i = 0; i < 6; i++) {
            d1 += cur[i * 6 + i];
            d2 += cur[i * 6 + 5 - i];
        }
        if (d1 || d2 || sup == 0) return;
        Mask m;
        for (int c = 0; c < 36; c++)
            if (cur[c]) m.c.push_back({c, cur[c]});
        masks.push_back(m);
        return;
    }
    int left = 6 - r;  // rows left, including this one
    for (auto& p : rowpats) {
        int s = 0;
        for (int j = 0; j < 6; j++) s += p[j] != 0;
        if (sup + s > SUP) continue;
        int ncs[6];
        int need = 0;
        for (int j = 0; j < 6; j++) {
            ncs[j] = cs[j] + p[j];
            need += abs(ncs[j]);
        }
        if (need > (left - 1) * 3) continue;
        if (sup + s + need > SUP) continue;
        for (int j = 0; j < 6; j++) cur[r * 6 + j] = p[j];
        dfs(r + 1, sup + s, ncs);
    }
    for (int j = 0; j < 6; j++) cur[r * 6 + j] = 0;
}
double ALPHA = 0;
int main(int argc, char** argv) {
    ALPHA = getenv("ALPHA") ? atof(getenv("ALPHA")) : 0;
    if (argc < 7) {
        fprintf(stderr, "usage\n");
        return 1;
    }
    initLines();
    for (int x = 0; x < 729; x++) {
        array<int, 6> p;
        int y = x, s = 0;
        for (int j = 0; j < 6; j++) {
            p[j] = y % 3 - 1;
            y /= 3;
            s += p[j];
        }
        if (s == 0) rowpats.push_back(p);
    }
    int cs[6] = {0};
    memset(cur, 0, sizeof cur);
    dfs(0, 0, cs);
    // transversals: permutations with exactly one cell on each diagonal
    int perm[6] = {0, 1, 2, 3, 4, 5};
    do {
        int a = 0, b = 0;
        for (int i = 0; i < 6; i++) {
            a += perm[i] == i;
            b += perm[i] == 5 - i;
        }
        if (a == 1 && b == 1) {
            vector<int> t;
            for (int i = 0; i < 6; i++) t.push_back(i * 6 + perm[i]);
            trans.push_back(t);
        }
    } while (next_permutation(perm, perm + 6));
    size_t nsmall = masks.size();
    // masks T1 - T2
    for (size_t x = 0; x < trans.size(); x++)
        for (size_t y = 0; y < trans.size(); y++)
            if (x != y) {
                int v[36] = {0};
                for (int c : trans[x]) v[c]++;
                for (int c : trans[y]) v[c]--;
                Mask m;
                for (int c = 0; c < 36; c++)
                    if (v[c]) m.c.push_back({c, v[c]});
                if (m.c.size() >= 4) masks.push_back(m);
            }
    fprintf(stderr, "masks small=%zu total=%zu transversals=%zu\n", nsmall, masks.size(), trans.size());
    // ratios a/b
    vector<pair<u64, u64>> rat;
    int pr[] = {2, 3, 5, 7, 11, 13, 17, 19, 23};
    int RMAX = getenv("RMAX") ? atoi(getenv("RMAX")) : 26;
    for (u64 a = 1; a <= (u64)RMAX; a++)
        for (u64 b = 1; b <= (u64)RMAX; b++)
            if (a != b && std::gcd(a, b) == 1) {
                auto smooth = [&](u64 x) {
                    for (int p : pr)
                        while (x % p == 0) x /= p;
                    return x == 1;
                };
                if (smooth(a) && smooth(b) && max(a, b) * 2 <= 3 * min(a, b) + 1) rat.push_back({a, b});
            }
    fprintf(stderr, "ratios=%zu\n", rat.size());
    vector<array<u64, 36>> starts;
    {
        ifstream f(argv[1]);
        string line;
        while (getline(f, line)) {
            istringstream ss(line);
            array<u64, 36> a;
            for (int i = 0; i < 36; i++) ss >> a[i];
            starts.push_back(a);
        }
    }
    rs = strtoull(argv[2], 0, 10) * 0x9E3779B97F4A7C15ULL + 1;
    for (int i = 0; i < 10; i++) rnd();
    long steps = atol(argv[3]);
    int runs = atoi(argv[4]);
    u64 vmax = strtoull(argv[5], 0, 10);
    string pre = argv[6];
    double pmove = argc > 7 ? atof(argv[7]) : 0.03;
    double T0 = argc > 8 ? atof(argv[8]) : 0.02, T1 = argc > 9 ? atof(argv[9]) : 0.0003;
    FILE* f13 = fopen((pre + ".near").c_str(), "w");
    FILE* fsol = fopen((pre + ".sol").c_str(), "w");
    unordered_map<u64, int> seen13;
    unordered_set<u64> seenk[15];
    long hist[15] = {0};
    long tot13 = 0;
    double bestrel = 1e9;
    long bestabs = 1L << 60, bestabsS = 0;
    array<u64, 36> bestv{};
    int bestcnt = 0;
    long nsteps = 0, acc = 0;
    for (int run = 0; run < runs; run++) {
        array<u64, 36> v = starts[rnd() % starts.size()];
        long s[14] = {0};
        for (int c = 0; c < 36; c++)
            for (int k = 0; k < nl[c]; k++) s[lineOf[c][k]] += v[c];
        auto costf = [&](long* ss, int& eq, long& med) {
            long t[14];
            memcpy(t, ss, sizeof t);
            nth_element(t, t + 7, t + 14);
            med = t[7];
            double c = 0;
            eq = 0;
            for (int l = 0; l < 14; l++) {
                c += labs(ss[l] - med);
                eq += ss[l] == med;
            }
            // size of the largest group of equal sums
            long u[14];
            memcpy(u, ss, sizeof u);
            sort(u, u + 14);
            int best = 1, r = 1;
            for (int l = 1; l < 14; l++) {
                r = (u[l] == u[l - 1]) ? r + 1 : 1;
                best = max(best, r);
            }
            eq = best;
            return c / med + ALPHA * (14 - best);
        };
        int eq;
        long med;
        double cost = costf(s, eq, med);
        int runbest = 0;
        for (long it = 0; it < steps; it++) {
            double T = T0 * pow(T1 / T0, (double)it / steps);
            u64 nv[36];
            int cc[36];
            int nc = 0;
            bool ok = true;
            // pick move support, then a ratio compatible with divisibility
            static vector<pair<int, int>> sup;
            sup.clear();
            if (urand() < pmove) {
                auto& t = trans[rnd() % trans.size()];
                for (int c : t) sup.push_back({c, 1});
            } else {
                auto& m = masks[rnd() % masks.size()];
                sup = m.c;
            }
            if (rnd() & 1)
                for (auto& p : sup) p.second = -p.second;
            static int vr[8192];
            int nvr = 0;
            for (int r = 0; r < (int)rat.size(); r++) {
                u64 a = rat[r].first, b = rat[r].second;
                bool g = true;
                for (auto [c, e] : sup) {
                    u64 dv = e > 0 ? b : a;
                    if (abs(e) == 2) dv *= dv;
                    if (v[c] % dv) {
                        g = false;
                        break;
                    }
                    if (e > 0 && v[c] / dv * (abs(e) == 2 ? a * a : a) > vmax) {
                        g = false;
                        break;
                    }
                }
                if (g) vr[nvr++] = r;
            }
            if (!nvr) continue;
            {
                auto [a, b] = rat[vr[rnd() % nvr]];
                for (auto [c, e] : sup) {
                    u64 x = v[c];
                    int ee = abs(e);
                    u64 mul = e > 0 ? a : b, dv = e > 0 ? b : a;
                    for (int q = 0; q < ee; q++) x = x / dv * mul;
                    cc[nc] = c;
                    nv[nc++] = x;
                }
            }
            if (!ok) continue;
            // bounds and distinctness
            for (int k = 0; k < nc && ok; k++) {
                if (nv[k] == 0 || nv[k] > vmax) {
                    ok = false;
                    break;
                }
            }
            if (!ok) continue;
            {
                bool ch[36] = {0};
                for (int k = 0; k < nc; k++) ch[cc[k]] = 1;
                for (int k = 0; k < nc && ok; k++) {
                    for (int c = 0; c < 36; c++)
                        if (!ch[c] && v[c] == nv[k]) {
                            ok = false;
                            break;
                        }
                    for (int q = k + 1; q < nc; q++)
                        if (nv[q] == nv[k]) {
                            ok = false;
                            break;
                        }
                }
            }
            if (!ok) continue;
            nsteps++;
            long s2[14];
            memcpy(s2, s, sizeof s2);
            for (int k = 0; k < nc; k++) {
                int c = cc[k];
                long d = (long)nv[k] - (long)v[c];
                for (int q = 0; q < nl[c]; q++) s2[lineOf[c][q]] += d;
            }
            int eq2;
            long med2;
            double c2 = costf(s2, eq2, med2);
            if (c2 <= cost || urand() < exp((cost - c2) / T)) {
                acc++;
                for (int k = 0; k < nc; k++) v[cc[k]] = nv[k];
                memcpy(s, s2, sizeof s);
                cost = c2;
                eq = eq2;
                med = med2;
                hist[eq]++;
                if (eq > runbest) runbest = eq;
                if (eq >= 8) {
                    array<u64, 36> w = v;
                    sort(w.begin(), w.end());
                    u64 g = 0;
                    for (auto x : w) g = std::gcd(g, x);
                    u64 h = 1469598103934665603ULL;
                    for (auto x : w) {
                        h ^= x / g;
                        h *= 1099511628211ULL;
                    }
                    seenk[eq].insert(h);
                }
                if (eq >= 13) {
                    // key: sorted values divided by their common divisor
                    array<u64, 36> w = v;
                    sort(w.begin(), w.end());
                    u64 g = 0;
                    for (auto x : w) g = std::gcd(g, x);
                    u64 h = 1469598103934665603ULL;
                    for (auto x : w) {
                        h ^= x / g;
                        h *= 1099511628211ULL;
                    }
                    tot13++;
                    if (!seen13.count(h)) {
                        seen13[h] = 1;
                        long dev = 0;
                        for (int l = 0; l < 14; l++)
                            if (s[l] != med) dev = s[l] - med;
                        fprintf(f13, "%ld %ld", med, dev);
                        for (int c = 0; c < 36; c++) fprintf(f13, " %llu", v[c]);
                        fprintf(f13, "\n");
                        fflush(f13);
                        if (eq == 14) {
                            fprintf(fsol, "SOL");
                            for (int c = 0; c < 36; c++) fprintf(fsol, " %llu", v[c]);
                            fprintf(fsol, "\n");
                            fflush(fsol);
                        }
                    }
                }
                {
                    long ab = 0;
                    for (int l = 0; l < 14; l++) ab += labs(s[l] - med);
                    if (eq < 13 && ab < bestabs) {
                        bestabs = ab;
                        bestabsS = med;
                        bestv = v;
                    }
                }
                if (cost < bestrel) {
                    bestrel = cost;
                }
            }
        }
        bestcnt = max(bestcnt, runbest);
    }
    fprintf(stdout, "steps_valid=%ld accepted=%ld tot13=%ld distinct13=%zu best_eq=%d\nhist(eq of accepted):", nsteps, acc, tot13,
            seen13.size(), bestcnt);
    for (int i = 1; i <= 14; i++) printf(" %d:%ld", i, hist[i]);
    printf("\nbest L1 (states with eq<13) = %ld at S=%ld :", bestabs, bestabsS);
    for (int c = 0; c < 36; c++) printf(" %llu", bestv[c]);
    printf("\ndistinct states by eq:");
    for (int i = 8; i <= 14; i++) printf(" %d:%zu", i, seenk[i].size());
    printf("\n");
}
