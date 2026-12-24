// Complete neighbourhood (one move, or one and two moves) of given 6x6 squares whose 14 line products are equal.
//
// A move multiplies the cells of a mask m by r^m, where r = a/b is a fraction in lowest terms and
//   * either m has entries -1, 0, 1 and all its 14 line sums are zero, so that every line product is preserved
//     (all such m with at most 8 nonzero cells, and all differences of two diagonal transversals),
//   * or m is the indicator of a diagonal transversal (one cell in every row, column and diagonal),
//     so that all 14 products are multiplied by r and stay equal.
// The pairs (m,r) and (-m,1/r) are the same move; only one of the two is generated.
// A neighbour must consist of 36 distinct positive integers not exceeding VMAX.
//
// Usage: scan FILE RMAX RATIO VMAX DEPTH [SHARD SHARDS]
//   FILE: one square per line, 36 integers row by row;  a, b <= RMAX, 1/RATIO <= a/b <= RATIO;  DEPTH = 1 or 2.
// Output, one line per square: the sum of most lines, the number of neighbours, and the distribution of the
// largest number of equal line sums. Every neighbour with at least 13 equal sums is printed, except the
// second moves that lead back to the numbers of the starting square, which are only counted.
#undef NDEBUG
#include <algorithm>
#include <array>
#include <cassert>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <map>
#include <numeric>
#include <set>
#include <sstream>
#include <string>
#include <vector>
using Mask = std::array<signed char, 36>;
using Square = std::array<int, 36>;

struct Move {
    std::vector<int> plus, minus;
    std::vector<std::pair<int, int>> effect; // (line, cell) pairs
};
static std::vector<std::vector<int>> lines_of(36);
static std::vector<Move> moves;
static std::vector<std::pair<int, int>> ratios;
static std::vector<std::vector<std::pair<int, int>>> by_divisor; // by_divisor[g]: ratios a/b with b | g
static int VMAX;

static void small_masks(std::set<Mask>& out) {
    std::vector<std::array<int, 6>> rows;
    for (int x = 0; x < 729; x++) {
        std::array<int, 6> p;
        int y = x, s = 0;
        for (int j = 0; j < 6; j++) p[j] = y % 3 - 1, y /= 3, s += p[j];
        if (!s) rows.push_back(p);
    }
    Mask m{};
    auto rec = [&](auto&& self, int r, int support, std::array<int, 6> col) -> void {
        if (r == 6) {
            int d = 0, e = 0;
            for (int i = 0; i < 6; i++) d += m[7 * i], e += m[5 * i + 5];
            if (support && !d && !e && std::all_of(col.begin(), col.end(), [](int c) { return !c; })) out.insert(m);
            return;
        }
        for (const auto& p : rows) {
            int s = support, open = 0;
            auto c = col;
            for (int j = 0; j < 6; j++) s += p[j] != 0, c[j] += p[j], open += std::abs(c[j]), m[6 * r + j] = p[j];
            if (s + open <= 8) self(self, r + 1, s, c);
        }
        for (int j = 0; j < 6; j++) m[6 * r + j] = 0;
    };
    rec(rec, 0, 0, {});
}

struct State {
    Square v;
    std::array<int, 14> sum{};
    std::vector<char> used;
    explicit State(const Square& s) : v(s), used(VMAX + 1, 0) {
        for (int c = 0; c < 36; c++) {
            assert(v[c] >= 1 && v[c] <= VMAX && !used[v[c]]);
            used[v[c]] = 1;
            for (int l : lines_of[c]) sum[l] += v[c];
        }
    }
};

static int most_equal(std::array<int, 14> s, int* value = nullptr) {
    std::sort(s.begin(), s.end());
    int best = 1, run = 1, at = s[0];
    for (int i = 1; i < 14; i++) {
        run = s[i] == s[i - 1] ? run + 1 : 1;
        if (run > best) best = run, at = s[i];
    }
    if (value) *value = at;
    return best;
}

// Calls f(cells, new values, new sums) for every neighbour of the state.
template <class F> static void neighbours(State& st, F&& f) {
    int cell[16], value[16];
    for (const Move& m : moves) {
        int gp = 0, gm = 0, top = 0, topm = 0;
        for (int c : m.plus) gp = std::gcd(gp, st.v[c]), top = std::max(top, st.v[c]);
        for (int c : m.minus) gm = std::gcd(gm, st.v[c]), topm = std::max(topm, st.v[c]);
        for (auto [a, b] : by_divisor[gp]) {
            if (gm % a || top / b * a > VMAX || topm / a * b > VMAX) continue;
            int n = 0;
            for (int c : m.plus) cell[n] = c, value[n++] = st.v[c] / b * a;
            for (int c : m.minus) cell[n] = c, value[n++] = st.v[c] / a * b;
            for (int k = 0; k < n; k++) st.used[st.v[cell[k]]] = 0;
            int k = 0;
            while (k < n && !st.used[value[k]]) st.used[value[k++]] = 1;
            const bool distinct = k == n;
            while (k--) st.used[value[k]] = 0;
            for (int q = 0; q < n; q++) st.used[st.v[cell[q]]] = 1;
            if (!distinct) continue;
            auto s = st.sum;
            for (int q = 0; q < n; q++)
                for (int l : lines_of[cell[q]]) s[l] += value[q] - st.v[cell[q]];
            f(n, cell, value, s);
        }
    }
}

static Square numbers(Square v) { // the set of numbers divided by the common divisor
    int g = 0;
    for (int x : v) g = std::gcd(g, x);
    for (int& x : v) x /= g;
    std::sort(v.begin(), v.end());
    return v;
}

int main(int argc, char** argv) {
    assert(argc == 6 || argc == 8);
    const int rmax = std::atoi(argv[2]);
    const double ratio = std::atof(argv[3]);
    VMAX = std::atoi(argv[4]);
    const int depth = std::atoi(argv[5]), shard = argc == 8 ? std::atoi(argv[6]) : 0, shards = argc == 8 ? std::atoi(argv[7]) : 1;
    assert(VMAX < (1 << 24) && rmax <= 64 && (depth == 1 || depth == 2));
    for (int i = 0; i < 6; i++)
        for (int j = 0; j < 6; j++) {
            auto& l = lines_of[6 * i + j];
            l = {i, 6 + j};
            if (i == j) l.push_back(12);
            if (i + j == 5) l.push_back(13);
        }
    std::set<Mask> masks;
    small_masks(masks);
    std::vector<Mask> transversals;
    std::array<int, 6> perm{0, 1, 2, 3, 4, 5};
    do {
        int d = 0, e = 0;
        Mask m{};
        for (int i = 0; i < 6; i++) d += perm[i] == i, e += perm[i] == 5 - i, m[6 * i + perm[i]] = 1;
        if (d == 1 && e == 1) transversals.push_back(m);
    } while (std::next_permutation(perm.begin(), perm.end()));
    const std::size_t small = masks.size();
    for (const auto& s : transversals)
        for (const auto& t : transversals)
            if (s != t) {
                Mask m;
                for (int c = 0; c < 36; c++) m[c] = s[c] - t[c];
                masks.insert(m);
            }
    std::vector<Mask> list;
    for (const auto& m : masks) { // one of m and -m
        Mask n;
        for (int c = 0; c < 36; c++) n[c] = -m[c];
        assert(masks.count(n));
        if (m > n) list.push_back(m);
    }
    const std::size_t preserving = list.size();
    list.insert(list.end(), transversals.begin(), transversals.end());
    for (const auto& m : list) {
        Move q;
        for (int c = 0; c < 36; c++)
            if (m[c]) (m[c] > 0 ? q.plus : q.minus).push_back(c);
        assert(q.plus.size() + q.minus.size() <= 16);
        moves.push_back(q);
    }
    auto smooth = [](int x) {
        for (int p : {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31})
            while (x % p == 0) x /= p;
        return x == 1;
    };
    for (int a = 1; a <= rmax; a++)
        for (int b = 1; b <= rmax; b++)
            if (a != b && std::gcd(a, b) == 1 && smooth(a) && smooth(b) && a <= ratio * b && b <= ratio * a) ratios.push_back({a, b});
    by_divisor.resize(VMAX + 1);
    for (int g = 1; g <= VMAX; g++)
        for (auto q : ratios)
            if (g % q.second == 0) by_divisor[g].push_back(q);
    if (!shard)
        std::fprintf(stderr, "small masks up to sign %zu, all masks up to sign %zu, transversals %zu, ratios %zu\n", small / 2, preserving,
                     transversals.size(), ratios.size());

    std::ifstream in(argv[1]);
    std::string text;
    for (int id = 0; std::getline(in, text); id++) {
        if (id % shards != shard) continue;
        std::istringstream words(text);
        Square v;
        for (int& x : v) assert(words >> x);
        State start(v);
        int S;
        const int equal = most_equal(start.sum, &S);
        const Square home = numbers(v);
        long long count[3] = {}, back = 0;
        std::map<int, long long> hist[3];
        std::string found;
        auto show = [&](int d, int e, const Square& w) {
            found += "FOUND moves=" + std::to_string(d) + " equal=" + std::to_string(e);
            for (int x : w) found += ' ' + std::to_string(x);
            found += '\n';
        };
        neighbours(start, [&](int n, const int* cell, const int* value, const std::array<int, 14>& s) {
            const int e = most_equal(s);
            count[1]++, hist[1][e]++;
            if (e < 13 && depth == 1) return;
            Square w = v;
            for (int k = 0; k < n; k++) w[cell[k]] = value[k];
            if (e >= 13) show(1, e, w);
            if (depth == 1) return;
            State next(w);
            neighbours(next, [&](int n2, const int* cell2, const int* value2, const std::array<int, 14>& s2) {
                const int e2 = most_equal(s2);
                count[2]++, hist[2][e2]++;
                if (e2 < 13) return;
                Square z = w;
                for (int k = 0; k < n2; k++) z[cell2[k]] = value2[k];
                if (numbers(z) == home) back++;
                else show(2, e2, z);
            });
        });
        std::printf("start=%d S=%d equal=%d", id, S, equal);
        for (int d = 1; d <= depth; d++) {
            std::printf(" | moves=%d squares=%lld", d, count[d]);
            for (auto [e, c] : hist[d]) std::printf(" %d:%lld", e, c);
        }
        if (depth == 2) std::printf(" | back=%lld", back);
        std::printf("\n%s", found.c_str());
        std::fflush(stdout);
    }
}
