using Mask = __uint128_t;
inline int pc(Mask x) { return popcount(U(x)) + popcount(U(x >> 64)); }
inline bool single(Mask u) { return u && !(u & (u - 1)); }
inline int pos(Mask x) {
  return U(x) ? countr_zero(U(x)) : 64 + countr_zero(U(x >> 64));
}
// The first index is the depth. Indices 0..4 are rows, 5..9 are columns, 10 is
// the diagonals.
vector<Mask> sets[12][11];
int val[128], id[701];
Mask row[6], col[6];
U currP;
long long ac = 0;
// Once d is placed on the main diagonal, e must define an involution without
// fixed points.
void verify(vector<Mask> &D) {
  ++leaves;
  for (auto d : D) {
    int q[6];
    for (int i = 0; i < 6; i++)
      for (int j = 0; j < 6; j++)
        if (d & row[i] & col[j])
          q[i] = j;
    for (auto e : D)
      if (e > d && !(e & d)) {
        int perm[6];
        for (int i = 0; i < 6; i++)
          for (int j = 0; j < 6; j++)
            if (e & row[i] & col[q[j]])
              perm[i] = j;
        bool ok = true;
        for (int i = 0; i < 6; i++)
          if (perm[perm[i]] != i)
            ok = false;
        if (!ok)
          continue;
        int ord[6], n = 0;
        for (int i = 0; i < 6; i++)
          if (i < perm[i]) {
            ord[n] = i;
            ord[5 - n++] = perm[i];
          }
        cout << "SOLVED S=" << S << " P=" << currP << endl;
        for (int i : ord) {
          for (int j : ord)
            cout << val[pos(row[i] & col[q[j]])] << " ";
          cout << "\n";
        }
        exit(0);
      }
  }
}
void dfs(int step, int open) {
  nodes++;
  auto &L = sets[step];
  if (!open) {
    verify(L[10]);
    return;
  }
  int best = countr_zero(unsigned(open));
  for (int k = open & (open - 1); k; k &= k - 1) {
    int i = countr_zero(unsigned(k));
    if (L[i].size() < L[best].size())
      best = i;
  }
  int left = open ^ (1 << best);
  for (auto x : L[best]) {
    auto &Z = sets[step + 1];
    bool go = true;
    for (int k = left; k; k &= k - 1) {
      int i = countr_zero(unsigned(k));
      Z[i].clear();
      if ((i < 5) == (best < 5)) {
        for (Mask m : L[i])
          if (!(m & x))
            Z[i].push_back(m);
      } else {
        for (Mask m : L[i])
          if (single(m & x))
            Z[i].push_back(m);
      }
      if (Z[i].empty()) {
        go = false;
        break;
      }
    }
    if (!go)
      continue;
    Z[10].clear();
    for (Mask m : L[10])
      if (single(m & x))
        Z[10].push_back(m);
    if (Z[10].size() < 2)
      continue;
    (best < 5 ? row[best + 1] : col[best - 4]) = x;
    dfs(step + 1, left);
  }
}
// r and c meet only in the maximal number, which is encoded by the bit hi.
void runpair(Mask r, Mask c, Mask hi, const vector<Mask> &a, int n) {
  ++calls;
  row[0] = r;
  col[0] = c;
  int ix[128], u = 0;
  for (Mask z = c ^ hi; z; z &= z - 1)
    ix[pos(z)] = u++;
  for (Mask z = r ^ hi; z; z &= z - 1)
    ix[pos(z)] = u++;
  auto &L = sets[0];
  for (auto &j : L)
    j.clear();
  Mask center = r | c;
  for (int k = 0; k < n; k++) {
    Mask q = a[k], z = q & center;
    if (z == hi || (single(z & r) && single(z & c)))
      L[10].push_back(q);
    else if (single(z))
      L[ix[pos(z)]].push_back(q);
  }
  if (L[10].size() < 2)
    return;
  Mask A = ~Mask(0), C = ~Mask(0);
  for (int i = 0; i < 10; i++)
    if (!L[i].size())
      return;
  // The remaining 25 numbers must occur among the candidates of both directions.
  Mask common = ~center;
  while (true) {
    A = C = 0;
    for (int k = 0; k < 10; k++) {
      auto &g = L[k];
      Mask w = 0;
      for (int j = 0; j < int(g.size());) {
        Mask z = g[j] & ~center;
        if (z & ~common) {
          g[j] = g.back();
          g.pop_back();
        } else {
          w |= z;
          j++;
        }
      }
      if (!w)
        return;
      if (k < 5)
        A |= w;
      else
        C |= w;
    }
    if (pc(A & C) < 25)
      return;
    if (common == (A & C))
      break;
    common = A & C;
  }
  for (int j = 0; j < (int)L[10].size();) {
    if (L[10][j] & ~(common | center)) {
      L[10][j] = L[10].back();
      L[10].pop_back();
    } else
      j++;
  }
  if (L[10].size() < 2)
    return;
  ++ac;
  dfs(0, 1023);
}
void solve(U P, vector<Line> &a) {
  currP = P;
  fill(id, id + S + 1, -1);
  int sz = 0;
  for (auto &t : a)
    for (int x : t.a)
      id[x] = 0;
  for (int i = 1; i <= S; i++)
    if (id[i] >= 0) {
      assert(sz < 128);
      id[i] = sz;
      val[sz++] = i;
    }
  if (sz < 36 || val[sz - 1] < M)
    return;
  static vector<Mask> masks;
  masks.clear();
  static vector<int> at[128];
  for (int i = 0; i < sz; i++)
    at[i].clear();
  for (auto &t : a) {
    Mask z = 0;
    for (int x : t.a)
      z |= Mask(1) << id[x];
    at[id[t.a[5]]].push_back(masks.size());
    masks.push_back(z);
  }
  static vector<Mask> b;
  b.clear();
  Mask one = 0, two = 0, three = 0;
  for (int j = 0; j < sz; j++) {
    int from = b.size();
    for (int k : at[j]) {
      auto z = masks[k];
      b.push_back(z);
      three |= z & two;
      two |= z & one;
      one |= z;
    }
    if (val[j] < M || pc(two) < 36 || pc(three) < 12)
      continue;
    Mask x = Mask(1) << j;
    for (int u = from; u < (int)b.size(); u++)
      for (int v = from; v < u; v++) {
        if ((b[u] & b[v]) == x && !((b[u] | b[v]) & ~two))
          runpair(b[u], b[v], x, b, b.size());
      }
  }
}
