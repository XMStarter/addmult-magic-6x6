// gen.cpp: list smooth P (primes <= pmax) with lo <= P <= hi and at least minDiv divisors <= dmax
#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long u64;
typedef unsigned __int128 u128;
vector<u64> pr = {2, 3, 5, 7, 11, 13, 17, 19, 23};
u64 lo, hi, dmax;
int minDiv;
vector<int> ex;
int np;
int cntdiv(int i, u64 d) {
    if (i == np) return 1;
    int c = 0;
    u64 q = d;
    for (int k = 0; k <= ex[i]; k++) {
        if (q > dmax) break;
        c += cntdiv(i + 1, q);
        if ((u128)q * pr[i] > dmax) break;
        q *= pr[i];
    }
    return c;
}
void rec(int i, u64 P) {
    if (i == np) {
        if (P >= lo && cntdiv(0, 1) >= minDiv) printf("%llu\n", P);
        return;
    }
    u64 q = P;
    for (int k = 0;; k++) {
        ex[i] = k;
        rec(i + 1, q);
        if ((u128)q * pr[i] > hi) break;
        q *= pr[i];
    }
    ex[i] = 0;
}
int main(int argc, char** argv) {
    lo = strtoull(argv[1], 0, 10);
    hi = strtoull(argv[2], 0, 10);
    dmax = strtoull(argv[3], 0, 10);
    minDiv = atoi(argv[4]);
    int pmax = atoi(argv[5]);
    while (pr.back() > (u64)pmax) pr.pop_back();
    np = pr.size();
    ex.assign(np, 0);
    rec(0, 1);
}
