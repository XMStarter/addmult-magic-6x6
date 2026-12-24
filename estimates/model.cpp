// Parameter-free heuristic estimate of the number of add-mult squares of order n for a pair (S,P).
//   N(arrays) = exp(n^2 H) * Pr_pi[all lines valid],  exact for the max-entropy distribution pi on the value set
//   Pr[all valid] ~ p_line^m * det(R)^(-(1+omega)/2),  p_line = n! L exp(-nH) exact, the determinant is the Gaussian
//   correction for the correlation of line statistics (m independent lines, R = Gram/n, omega = number of primes of P).
// Usage: [EMAX=k] ./ent pairs n [core] < "S P" lines ;  ./ent scan n Smin Smax Lmin [core] < "P" lines
// Output: S P L V Veff lnE_semi lnE_onediag lnE_magic   (essentially different squares)
#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long u64;
typedef unsigned __int128 u128;
typedef long double ld;
int n;
bool CORE = false;
struct Shape {
    int m;
    ld lndetR;
    int nlines;
    ld lnsym;
};
Shape mkshape(int kind) {
    vector<vector<int>> ev;
    for (int r = 0; r < n; r++) {
        vector<int> v;
        for (int c = 0; c < n; c++) v.push_back(r * n + c);
        ev.push_back(v);
    }
    for (int c = 0; c < n - 1; c++) {
        vector<int> v;
        for (int r = 0; r < n; r++) v.push_back(r * n + c);
        ev.push_back(v);
    }
    if (kind >= 1) {
        vector<int> v;
        for (int i = 0; i < n; i++) v.push_back(i * n + i);
        ev.push_back(v);
    }
    if (kind >= 2) {
        vector<int> v;
        for (int i = 0; i < n; i++) v.push_back(i * n + (n - 1 - i));
        ev.push_back(v);
    }
    int m = ev.size();
    vector<vector<ld>> R(m, vector<ld>(m, 0));
    for (int i = 0; i < m; i++)
        for (int j = 0; j < m; j++) {
            int c = 0;
            for (int a : ev[i])
                for (int b : ev[j])
                    if (a == b) c++;
            R[i][j] = (ld)c / n;
        }
    ld lndet = 0;
    for (int i = 0; i < m; i++) {
        int p = i;
        for (int j = i; j < m; j++)
            if (fabsl(R[j][i]) > fabsl(R[p][i])) p = j;
        swap(R[i], R[p]);
        lndet += logl(fabsl(R[i][i]));
        for (int j = i + 1; j < m; j++) {
            ld f = R[j][i] / R[i][i];
            for (int k = i; k < m; k++) R[j][k] -= f * R[i][k];
        }
    }
    Shape s;
    s.m = m;
    s.lndetR = lndet;
    s.nlines = m + 1;
    ld lnf = 0;
    for (int i = 2; i <= n; i++) lnf += logl(i);
    int h = n / 2;
    ld lng = logl(4.0L);
    for (int i = 1; i <= h; i++) lng += logl(2.0L * i);
    if (kind == 0)
        s.lnsym = logl(2.0L) + 2 * lnf;
    else if (kind == 1)
        s.lnsym = logl(2.0L) + lnf;
    else
        s.lnsym = lng;
    return s;
}
Shape SH[3];
ld lnfact_n;
int EMAX = 3;
// exact correlation factor for one prime: cells iid rho on {0..e}, all event lines of the shape sum to e.
// returns ln( Pr[all m events] / Pr[one line]^m )
ld lnFexact(int kind, const vector<ld>& rho, int e, int m) {
    int b = e + 1;
    vector<int> pw(n + 3, 1);
    for (int i = 1; i < n + 3; i++) pw[i] = pw[i - 1] * b;
    int NS = pw[n + 2];
    vector<ld> cur(NS, 0), nxt(NS, 0);
    cur[0] = 1;
    // compositions of e into n parts
    vector<vector<int>> comps;
    vector<int> x(n, 0);
    function<void(int, int)> gen = [&](int i, int rem) {
        if (i == n - 1) {
            x[i] = rem;
            comps.push_back(x);
            return;
        }
        for (int k = 0; k <= rem; k++) {
            x[i] = k;
            gen(i + 1, rem - k);
        }
    };
    gen(0, e);
    vector<ld> cw(comps.size());
    vector<int> cadd(comps.size());
    for (size_t c = 0; c < comps.size(); c++) {
        ld w = 1;
        int a = 0;
        for (int j = 0; j < n; j++) {
            w *= rho[comps[c][j]];
            a += comps[c][j] * pw[j];
        }
        cw[c] = w;
        cadd[c] = a;
    }
    vector<int> dig(n + 2);
    for (int r = 0; r < n; r++) {
        fill(nxt.begin(), nxt.end(), 0);
        for (int s = 0; s < NS; s++) {
            ld v = cur[s];
            if (v == 0) continue;
            int t = s;
            for (int j = 0; j < n + 2; j++) {
                dig[j] = t % b;
                t /= b;
            }
            for (size_t c = 0; c < comps.size(); c++) {
                if (cw[c] == 0) continue;
                const vector<int>& y = comps[c];
                bool ok = true;
                for (int j = 0; j < n; j++)
                    if (dig[j] + y[j] > e) {
                        ok = false;
                        break;
                    }
                if (!ok) continue;
                int ns = s + cadd[c];
                if (kind >= 1) {
                    if (dig[n] + y[r] > e) continue;
                    ns += y[r] * pw[n];
                }
                if (kind >= 2) {
                    if (dig[n + 1] + y[n - 1 - r] > e) continue;
                    ns += y[n - 1 - r] * pw[n + 1];
                }
                nxt[ns] += v * cw[c];
            }
        }
        cur.swap(nxt);
    }
    int fin = 0;
    for (int j = 0; j < n; j++) fin += e * pw[j];
    if (kind >= 1) fin += e * pw[n];
    if (kind >= 2) fin += e * pw[n + 1];
    ld J = cur[fin];
    // q = Pr[line sums to e]
    vector<ld> conv(e + 1, 0);
    conv[0] = 1;
    for (int i = 0; i < n; i++) {
        vector<ld> c2(e + 1, 0);
        for (int a = 0; a <= e; a++)
            if (conv[a] != 0)
                for (int k = 0; a + k <= e; k++) c2[a + k] += conv[a] * rho[k];
        conv = c2;
    }
    ld q = conv[e];
    if (J <= 0 || q <= 0) return -1e9L;
    return logl(J) - m * logl(q);
}

// elementary symmetric e_k(pi), log
ld lnelem(const vector<ld>& pi, int k) {
    vector<ld> e(k + 1, 0);
    e[0] = 1;
    for (ld p : pi)
        for (int j = k; j >= 1; j--) e[j] += e[j - 1] * p;
    return e[k] > 0 ? logl(e[k]) : -1e9L;
}
struct Res {
    long long L;
    int V;
    ld Veff;
    ld lnE[3];
    bool ok;
};
Res evaluate(u64 S, u64 P, const vector<u64>& vals, const vector<long long>& deg, long long L) {
    Res r;
    r.L = L;
    r.ok = false;
    r.V = 0;
    r.Veff = 0;
    for (int k = 0; k < 3; k++) r.lnE[k] = -1e9;
    vector<u64> pr;
    {
        u64 q = P;
        for (u64 p = 2; p * p <= q; p++)
            if (q % p == 0) {
                pr.push_back(p);
                while (q % p == 0) q /= p;
            }
        if (q > 1) pr.push_back(q);
    }
    int w = pr.size();
    vector<ld> tgt(w + 1);
    tgt[0] = (ld)1.0 / n;  // x scaled by S: mean x/S = 1/n
    for (int j = 0; j < w; j++) {
        int e = 0;
        u64 q = P;
        while (q % pr[j] == 0) {
            q /= pr[j];
            e++;
        }
        tgt[j + 1] = (ld)e / n;
    }
    vector<vector<ld>> X;
    for (size_t i = 0; i < vals.size(); i++)
        if (deg[i] > 0) {
            vector<ld> x(w + 1);
            x[0] = (ld)vals[i] / S;
            for (int j = 0; j < w; j++) {
                int e = 0;
                u64 q = vals[i];
                while (q % pr[j] == 0) {
                    q /= pr[j];
                    e++;
                }
                x[j + 1] = e;
            }
            X.push_back(x);
        }
    int V = X.size();
    r.V = V;
    if (V < n * n || L <= 0) return r;
    int d = w + 1;
    vector<ld> th(d, 0), pi(V);
    ld lnZ = 0;
    auto dual = [&](const vector<ld>& t, vector<ld>& pp, ld& lz) {
        vector<ld> a(V);
        ld mx = -1e300;
        for (int i = 0; i < V; i++) {
            ld s = 0;
            for (int j = 0; j < d; j++) s += t[j] * X[i][j];
            a[i] = s;
            mx = max(mx, s);
        }
        ld z = 0;
        for (int i = 0; i < V; i++) {
            pp[i] = expl(a[i] - mx);
            z += pp[i];
        }
        for (int i = 0; i < V; i++) pp[i] /= z;
        lz = mx + logl(z);
        ld f = lz;
        for (int j = 0; j < d; j++) f -= t[j] * tgt[j];
        return f;
    };
    ld f = dual(th, pi, lnZ);
    bool conv = false;
    for (int it = 0; it < 200; it++) {
        vector<ld> g(d, 0);
        vector<vector<ld>> Hs(d, vector<ld>(d, 0));
        vector<ld> mu(d, 0);
        for (int i = 0; i < V; i++)
            for (int j = 0; j < d; j++) mu[j] += pi[i] * X[i][j];
        for (int i = 0; i < V; i++)
            for (int j = 0; j < d; j++)
                for (int k = 0; k < d; k++) Hs[j][k] += pi[i] * (X[i][j] - mu[j]) * (X[i][k] - mu[k]);
        ld gn = 0;
        for (int j = 0; j < d; j++) {
            g[j] = mu[j] - tgt[j];
            gn += g[j] * g[j];
        }
        if (gn < 1e-22) {
            conv = true;
            break;
        }
        for (int j = 0; j < d; j++) Hs[j][j] += 1e-12;
        // solve Hs * dx = -g
        vector<vector<ld>> M = Hs;
        vector<ld> b(d);
        for (int j = 0; j < d; j++) b[j] = -g[j];
        for (int i = 0; i < d; i++) {
            int p = i;
            for (int j = i; j < d; j++)
                if (fabsl(M[j][i]) > fabsl(M[p][i])) p = j;
            swap(M[i], M[p]);
            swap(b[i], b[p]);
            if (fabsl(M[i][i]) < 1e-30) continue;
            for (int j = i + 1; j < d; j++) {
                ld ff = M[j][i] / M[i][i];
                for (int k = i; k < d; k++) M[j][k] -= ff * M[i][k];
                b[j] -= ff * b[i];
            }
        }
        vector<ld> dx(d, 0);
        for (int i = d - 1; i >= 0; i--) {
            ld s = b[i];
            for (int k = i + 1; k < d; k++) s -= M[i][k] * dx[k];
            dx[i] = fabsl(M[i][i]) < 1e-30 ? 0 : s / M[i][i];
        }
        ld step = 1;
        vector<ld> t2(d), p2(V);
        ld lz2, f2;
        bool acc = false;
        for (int ls = 0; ls < 60; ls++) {
            for (int j = 0; j < d; j++) t2[j] = th[j] + step * dx[j];
            f2 = dual(t2, p2, lz2);
            if (f2 <= f + 1e-15) {
                acc = true;
                break;
            }
            step /= 2;
        }
        if (!acc) break;
        th = t2;
        pi = p2;
        lnZ = lz2;
        f = f2;
    }
    if (!conv) return r;
    ld H = f;  // = lnZ - theta.target = entropy
    r.Veff = expl(H);
    r.ok = true;
    ld lnA = lnelem(pi, n * n);
    for (int i = 2; i <= n * n; i++) lnA += logl(i);
    ld lnB = lnelem(pi, n) + lnfact_n;
    // per-prime marginal distributions of exponents
    vector<int> ex(w);
    vector<vector<ld>> rho(w);
    {
        int row = 0;
        for (int j = 0; j < w; j++) {
            ex[j] = (int)llroundl(tgt[j + 1] * n);
            rho[j].assign(ex[j] + 1, 0);
        }
        for (int i = 0; i < V; i++)
            for (int j = 0; j < w; j++) {
                int k = (int)llroundl(X[i][j + 1]);
                if (k <= ex[j]) rho[j][k] += pi[i];
            }
        (void)row;
    }
    for (int k = 0; k < 3; k++) {
        const Shape& s = SH[k];
        ld corr = -0.5L * s.lndetR;  // value-sum statistic: Gaussian
        for (int j = 0; j < w; j++) {
            if (ex[j] <= EMAX)
                corr += lnFexact(k, rho[j], ex[j], s.m);
            else
                corr += -0.5L * s.lndetR;
        }
        ld v = s.m * (lnfact_n + logl((ld)L)) - (ld)n * (s.m - n) * H + corr + (lnA - s.nlines * lnB) - s.lnsym;
        r.lnE[k] = v;
    }
    return r;
}
// line enumeration
vector<u64> Dv;
unordered_map<u64, int> idx;
vector<int> cur;
vector<vector<int>> LN;  // lines (fixed-sum mode)
void recF(int start, int depth, u64 remS, u64 remP) {
    int left = n - depth;
    if (left == 2) {
        if ((u128)remS * remS < (u128)4 * remP) return;
        u128 disc = (u128)remS * remS - (u128)4 * remP;
        u64 d = (u64)sqrtl((ld)disc);
        while ((u128)d * d > disc) d--;
        while ((u128)(d + 1) * (d + 1) <= disc) d++;
        if ((u128)d * d != disc || d == 0 || ((remS - d) & 1)) return;
        u64 a = (remS - d) / 2, b = (remS + d) / 2;
        if (a == 0) return;
        u64 prev = start > 0 ? Dv[start - 1] : 0;
        if (a <= prev) return;
        auto ia = idx.find(a);
        if (ia == idx.end()) return;
        auto ib = idx.find(b);
        if (ib == idx.end()) return;
        vector<int> l = cur;
        l.push_back(ia->second);
        l.push_back(ib->second);
        LN.push_back(l);
        return;
    }
    for (int i = start; i < (int)Dv.size(); i++) {
        u64 d = Dv[i];
        if ((u128)d * left + (u128)left * (left - 1) / 2 > remS) break;
        if (remP % d) continue;
        ld lp = logl((ld)remP), ldd = logl((ld)d);
        if (ldd * left > lp + 1e-9) break;
        cur.push_back(i);
        recF(i + 1, depth + 1, remS - d, remP / d);
        cur.pop_back();
    }
}
int Smin, Smax;
vector<vector<vector<int>>> LNS;
void recA(int start, int depth, u64 sum, u64 remP) {
    int left = n - depth;
    if (left == 1) {
        u64 prev = start > 0 ? Dv[start - 1] : 0;
        if (remP <= prev) return;
        u64 s = sum + remP;
        if (s > (u64)Smax || s < (u64)Smin) return;
        auto it = idx.find(remP);
        if (it == idx.end()) return;
        vector<int> l = cur;
        l.push_back(it->second);
        LNS[s - Smin].push_back(l);
        return;
    }
    for (int i = start; i < (int)Dv.size(); i++) {
        u64 d = Dv[i];
        if (sum + (u128)d * left + (u128)left * (left - 1) / 2 > (u64)Smax) break;
        if (remP % d) continue;
        ld lp = logl((ld)remP), ldd = logl((ld)d);
        if (ldd * left > lp + 1e-9) break;
        cur.push_back(i);
        recA(i + 1, depth + 1, sum + d, remP / d);
        cur.pop_back();
    }
}
void report(u64 S, u64 P, vector<vector<int>> lines) {
    vector<long long> deg(Dv.size(), 0);
    for (;;) {
        fill(deg.begin(), deg.end(), 0);
        for (auto& l : lines)
            for (int c : l) deg[c]++;
        if (!CORE) break;
        size_t before = lines.size();
        vector<vector<int>> keep;
        for (auto& l : lines) {
            bool ok = true;
            for (int c : l)
                if (deg[c] < 2) {
                    ok = false;
                    break;
                }
            if (ok) keep.push_back(l);
        }
        lines.swap(keep);
        if (lines.size() == before) break;
    }
    Res r = evaluate(S, P, Dv, deg, (long long)lines.size());
    printf("%llu %llu %lld %d %.2Lf %.3Lf %.3Lf %.3Lf\n", S, P, r.L, r.V, r.Veff, r.lnE[0], r.lnE[1], r.lnE[2]);
}
int main(int argc, char** argv) {
    string mode = argv[1];
    n = atoi(argv[2]);
    if (getenv("EMAX")) EMAX = atoi(getenv("EMAX"));
    lnfact_n = 0;
    for (int i = 2; i <= n; i++) lnfact_n += logl(i);
    for (int k = 0; k < 3; k++) SH[k] = mkshape(k);
    if (mode == "shape") {
        for (int k = 0; k < 3; k++) printf("kind %d m=%d lndetR=%.4Lf lnsym=%.4Lf\n", k, SH[k].m, SH[k].lndetR, SH[k].lnsym);
        return 0;
    }
    if (mode == "pairs") {
        if (argc > 3 && string(argv[3]) == "core") CORE = true;
        u64 S, P;
        while (scanf("%llu %llu", &S, &P) == 2) {
            Dv.clear();
            idx.clear();
            for (u64 d = 1; d <= S; d++)
                if (P % d == 0) {
                    idx[d] = Dv.size();
                    Dv.push_back(d);
                }
            LN.clear();
            cur.clear();
            recF(0, 0, S, P);
            report(S, P, LN);
            fflush(stdout);
        }
    } else {
        Smin = atoi(argv[3]);
        Smax = atoi(argv[4]);
        size_t Lmin = atoll(argv[5]);
        if (argc > 6 && string(argv[6]) == "core") CORE = true;
        u64 P;
        while (scanf("%llu", &P) == 1) {
            Dv.clear();
            idx.clear();
            for (u64 d = 1; d <= (u64)Smax; d++)
                if (P % d == 0) {
                    idx[d] = Dv.size();
                    Dv.push_back(d);
                }
            LNS.assign(Smax - Smin + 1, {});
            cur.clear();
            recA(0, 0, 0, P);
            for (int s = Smin; s <= Smax; s++)
                if (LNS[s - Smin].size() >= Lmin) report(s, P, LNS[s - Smin]);
            fflush(stdout);
        }
    }
}
