// For every square w with equal line products and every diagonal Latin square L of order 6 (first row 0..5),
// consider the family of squares w(c)*a[L(c)] with six free parameters a. Every line contains each symbol of L once,
// so all 14 products stay equal for every a, and the equality of the 14 sums is a homogeneous linear system in a.
// The program computes the rank of that system modulo the prime 2^61-1. Rank 6 modulo a prime implies rank 6 over
// the rationals, and then a = 0 is the only solution.
// Usage: latin starts.txt     (summary on standard error, any system of rank at most 5 on standard output)
#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long u64;
typedef long long ll;
int L[36];
vector<array<int, 36>> lats;
bool okc(int i, int j, int s) {
    for (int k = 0; k < j; k++)
        if (L[i * 6 + k] == s) return false;
    for (int k = 0; k < i; k++)
        if (L[k * 6 + j] == s) return false;
    if (i == j)
        for (int k = 0; k < i; k++)
            if (L[k * 6 + k] == s) return false;
    if (i + j == 5)
        for (int k = 0; k < i; k++)
            if (L[k * 6 + 5 - k] == s) return false;
    return true;
}
void rec(int c) {
    if (c == 36) {
        array<int, 36> a;
        memcpy(a.data(), L, sizeof L);
        lats.push_back(a);
        return;
    }
    int i = c / 6, j = c % 6;
    for (int s = 0; s < 6; s++)
        if (okc(i, j, s)) {
            L[c] = s;
            rec(c + 1);
        }
}
const ll MOD = 2305843009213693951LL;  // 2^61-1
ll mulm(ll a, ll b) { return (__int128)a * b % MOD; }
ll powm(ll a, ll e) {
    ll r = 1;
    a %= MOD;
    while (e) {
        if (e & 1) r = mulm(r, a);
        a = mulm(a, a);
        e >>= 1;
    }
    return r;
}
int rankmod(vector<vector<ll>> m) {
    int R = m.size(), C = m[0].size(), r = 0;
    for (int c = 0; c < C && r < R; c++) {
        int p = -1;
        for (int i = r; i < R; i++)
            if (m[i][c]) {
                p = i;
                break;
            }
        if (p < 0) continue;
        swap(m[p], m[r]);
        ll inv = powm(m[r][c], MOD - 2);
        for (int i = 0; i < R; i++)
            if (i != r && m[i][c]) {
                ll f = mulm(m[i][c], inv);
                for (int k = c; k < C; k++) m[i][k] = ((m[i][k] - mulm(f, m[r][k])) % MOD + MOD) % MOD;
            }
        r++;
    }
    return r;
}
int main(int argc, char** argv) {
    for (int j = 0; j < 6; j++) L[j] = j;
    rec(6);
    fprintf(stderr, "diagonal latin squares with first row fixed: %zu\n", lats.size());
    // lines
    vector<vector<int>> lines;
    for (int i = 0; i < 6; i++) {
        vector<int> r, c;
        for (int j = 0; j < 6; j++) {
            r.push_back(i * 6 + j);
            c.push_back(j * 6 + i);
        }
        lines.push_back(r);
        lines.push_back(c);
    }
    {
        vector<int> d1, d2;
        for (int i = 0; i < 6; i++) {
            d1.push_back(i * 6 + i);
            d2.push_back(i * 6 + 5 - i);
        }
        lines.push_back(d1);
        lines.push_back(d2);
    }
    ifstream f(argv[1]);
    string line;
    long nw = 0, def = 0;
    int hist[7] = {0};
    while (getline(f, line)) {
        istringstream ss(line);
        ll w[36];
        for (int i = 0; i < 36; i++) ss >> w[i];
        nw++;
        for (auto& a : lats) {
            vector<vector<ll>> M;
            vector<ll> base(6, 0);
            for (int c : lines[0]) base[a[c]] = w[c];
            for (size_t l = 1; l < lines.size(); l++) {
                vector<ll> row(6, 0);
                for (int c : lines[l]) row[a[c]] += w[c];
                for (int k = 0; k < 6; k++) row[k] = ((row[k] - base[k]) % MOD + MOD) % MOD;
                M.push_back(row);
            }
            int r = rankmod(M);
            hist[r]++;
            if (r <= 5) {
                def++;
                printf("DEFICIENT w#%ld rank %d L:", nw, r);
                for (int c = 0; c < 36; c++) printf("%d", a[c]);
                printf("\n");
            }
        }
    }
    fprintf(stderr, "squares=%ld pairs=%ld deficient=%ld rank hist:", nw, nw * (long)lats.size(), def);
    for (int r = 0; r <= 6; r++) fprintf(stderr, " %d:%d", r, hist[r]);
    fprintf(stderr, "\n");
}
