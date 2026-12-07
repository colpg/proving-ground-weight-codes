// Enumerate binary necklaces and their possible arbitrary extensions.
#include <bits/stdc++.h>
#include <cassert>
using namespace std;
using W = uint32_t;
const W F = (1u << 29) - 1;
vector<W> reps, good, canonical;
int digits[31];
W rot(W x) { return ((x << 1) & F) | (x >> 28); }
void gen(int t, int p, int ones, W val) {
  if (ones > 13 || ones + 30 - t < 13)
    return;
  if (t > 29) {
    if (29 % p == 0 && ones == 13)
      reps.push_back(val);
    return;
  }
  digits[t] = digits[t - p];
  gen(t + 1, p, ones + digits[t], (val << 1) | digits[t]);
  if (!digits[t - p]) {
    digits[t] = 1;
    gen(t + 1, t, ones + 1, (val << 1) | 1);
  }
}
W norm(W x) {
  W best = x;
  for (int j = 1; j < 29; j++) {
    x = rot(x);
    best = min(best, x);
  }
  return best;
}
W mul(W x, int k) {
  W v = 0;
  while (x) {
    int b = __builtin_ctz(x);
    v |= 1u << (b * k % 29);
    x &= x - 1;
  }
  return v;
}
bool ok(W a, W b) { return __builtin_popcount(a & b) <= 6; }
bool clique(vector<W> const &v, int n, vector<W> &chosen) {
  if (n == 0)
    return true;
  for (int i = 0; i + n <= (int)v.size(); i++) {
    chosen.push_back(v[i]);
    if (n == 1)
      return true;
    vector<W> next;
    for (int j = i + 1; j < (int)v.size(); j++)
      if (ok(v[i], v[j]))
        next.push_back(v[j]);
    if ((int)next.size() >= n - 1 && clique(next, n - 1, chosen))
      return true;
    chosen.pop_back();
  }
  return false;
}
int main() {
  gen(1, 1, 0, 0);
  assert(reps.size() == 67863915 / 29);
  for (W a : reps) {
    W b = a;
    bool valid = true;
    for (int i = 1; i <= 14; i++) {
      b = rot(b);
      if (!ok(a, b)) {
        valid = false;
        break;
      }
    }
    if (valid) {
      good.push_back(a);
      bool low = true;
      for (int k = 2; k <= 28; k++)
        if (norm(mul(a, k)) < a) {
          low = false;
          break;
        }
      if (low)
        canonical.push_back(a);
    }
  }
  cout << "necklaces " << reps.size() << " feasible " << good.size()
       << " affine reps " << canonical.size() << endl;
  ofstream all("orbit29-seeds.txt");
  for (W x : canonical)
    all << x << "\n";
  all.close();
  int highest = 0;
  vector<W> chosen;
  for (int idx = 0; idx < (int)canonical.size(); idx++) {
    W seed = canonical[idx];
    W x = seed;
    vector<W> orbit;
    for (int j = 0; j < 29; j++) {
      orbit.push_back(x);
      x = rot(x);
    }
    vector<W> candidates;
    for (W y : reps) {
      bool good = true;
      for (W row : orbit)
        if (!ok(y, row)) {
          good = false;
          break;
        }
      if (good)
        for (int j = 0; j < 29; j++) {
          candidates.push_back(y);
          y = rot(y);
        }
    }
    vector<W> anchors;
    for (W a : candidates)
      if (norm(a) == a)
        anchors.push_back(a);
    int best = 0;
    vector<W> record;
    for (W a : anchors) {
      vector<W> neighbors;
      for (auto b : candidates)
        if (ok(a, b))
          neighbors.push_back(b);
      for (int k = 10; k > best; k--) {
        chosen = {a};
        if (clique(neighbors, k - 1, chosen)) {
          best = k;
          record = chosen;
          break;
        }
      }
      if (best == 10)
        break;
    }
    if (best > highest) {
      highest = best;
      ofstream out("best29-" + to_string(best) + ".txt");
      for (W a : orbit)
        out << a << "\n";
      for (W a : record)
        out << a << "\n";
    }
    cout << "seed " << idx << " " << seed << " extras " << candidates.size()
         << " max capped-at-10 " << best << endl;
    if (best == 10)
      return 0;
  }
}
