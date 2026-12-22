// Independent enumeration of the candidates for the last sum of each part.
// No pruning by primes while the 5-sets are generated.
#define main enumeration_main
#include "sum.cpp"
#undef main
using Five = array<int, 5>;
struct Item {
  U p;
  Five v;
};
int max_prime(U x) {
  int hi = 1;
  for (U i = 2; i * i <= x; i++)
    if (x % i == 0) {
      hi = i;
      do {
        x /= i;
      } while (x % i == 0);
    }
  return max(hi, int(x));
}
void five(vector<Item> &v, Five t, int i, int s, U p) {
  if (i == 5) {
    if (!s)
      v.push_back({p, t});
    return;
  }
  int l = i ? t[i - 1] + 1 : 1;
  if (i == 4)
    l = max(l, s);
  for (int j = l; j * (5 - i) <= s; j++) {
    t[i] = j;
    five(v, t, i + 1, s - j, p * j);
  }
}
int main() {
  lo = 255;
  hi = 400;
  M = 240;
  base = 0;
  setup();
  for (int s : {350, 370, 380, 390, 394, 397, 400}) {
    vector<U> found;
    for (int x = M; x + 15 <= s; x++) {
      if (max_prime(x) * 6 > x)
        continue;
      vector<Item> v;
      five(v, {}, 0, s - x, 1);
      sort(v.begin(), v.end(), [](auto &a, auto &b) { return a.p < b.p; });
      for (int i = 0; i < int(v.size());) {
        int j = i;
        while (j < int(v.size()) && v[j].p == v[i].p)
          j++;
        bool ok = false;
        for (int a = i; a < j && !ok; a++)
          for (int b = i; b < a && !ok; b++) {
            int scratch[5];
            ok = set_intersection(v[a].v.begin(), v[a].v.end(), v[b].v.begin(),
                                  v[b].v.end(), scratch) == scratch;
          }
        if (ok && max_prime(v[i].p * x) * 6 <= x)
          found.push_back(v[i].p * x);
        i = j;
      }
    }
    sort(found.begin(), found.end());
    sort(goals[s].begin(), goals[s].end());
    assert(found == goals[s]);
    cout << "S=" << s << " matches=" << found.size() << " OK" << endl;
  }
}
