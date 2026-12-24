// count k-subsets of divisors of P with sum S and product P; also per-value usage
#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long u64;
typedef __int128 u128;
int k;
u64 S, P;
vector<u64> D;
long long L = 0;
vector<long long> use;
vector<int> cur;
unordered_map<u64, int> idx;
void rec(int start, int depth, u64 remS, u64 remP) {
    int left = k - depth;
    if (left == 2) {
        // a<b, a+b=remS, a*b=remP, a>D[start-1]
        // disc
        if (remS < 2) return;
        u128 disc = (u128)remS * remS - (u128)4 * remP;
        if ((long long)(disc >> 64) < 0) return;
        if ((u128)remS * remS < (u128)4 * remP) return;
        u64 d = (u64)sqrtl((long double)(u64)disc);
        while ((u128)d * d > disc) d--;
        while ((u128)(d + 1) * (d + 1) <= disc) d++;
        if ((u128)d * d != disc) return;
        if (d == 0) return;
        if ((remS - d) & 1) return;
        u64 a = (remS - d) / 2, b = (remS + d) / 2;
        if (a == 0) return;
        u64 prev = start > 0 ? D[start - 1] : 0;
        if (a <= prev) return;
        if (!idx.count(a) || !idx.count(b)) return;
        L++;
        for (int c : cur) use[c]++;
        use[idx[a]]++;
        use[idx[b]]++;
        return;
    }
    for (int i = start; i < (int)D.size(); i++) {
        u64 d = D[i];
        if ((u128)d * left + (u128)left * (left - 1) / 2 > remS) break;  // minimal sum of 'left' increasing values
        if (remP % d) continue;
        // d^left <= remP needed (since rest are larger)
        long double lp = logl((long double)remP), ld = logl((long double)d);
        if (ld * left > lp + 1e-9) break;
        cur.push_back(i);
        rec(i + 1, depth + 1, remS - d, remP / d);
        cur.pop_back();
    }
}
int main(int argc, char** argv) {
    k = atoi(argv[1]);
    S = strtoull(argv[2], 0, 10);
    P = strtoull(argv[3], 0, 10);
    for (u64 d = 1; d <= S; d++)
        if (P % d == 0) D.push_back(d);
    for (int i = 0; i < (int)D.size(); i++) idx[D[i]] = i;
    use.assign(D.size(), 0);
    rec(0, 0, S, P);
    int V = 0, V2 = 0;
    for (auto u : use) {
        if (u > 0) V++;
        if (u > 1) V2++;
    }
    printf("k=%d S=%llu P=%llu divisors<=S:%zu lines L=%lld values used V=%d (in>=2 lines: %d)\n", k, S, P, D.size(), L, V, V2);
    if (argc > 4) {
        for (int i = 0; i < (int)D.size(); i++) printf("%llu:%lld ", D[i], use[i]);
        printf("\n");
    }
}
