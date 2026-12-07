// Enumerate every exchange of at most D incumbent rows. See README.md for
// input.
#include <bits/stdc++.h>
using namespace std;
using W = uint32_t;
using M = uint64_t;
int D;
vector<W> base;
unordered_map<M, vector<W>> buckets;
vector<W> chosen;
long long tests = 0, expanded = 0;
size_t maxpool = 0;
bool overlap(W x, W y) { return __builtin_popcount(x & y) > 6; }
bool clique(const vector<W> &v, int need) {
  if (!need)
    return true;
  for (int i = 0; i + (need - 1) < (int)v.size(); i++) {
    auto x = v[i];
    chosen.push_back(x);
    if (need == 1)
      return true;
    vector<W> common;
    for (int j = i + 1; j < (int)v.size(); j++)
      if (!overlap(v[j], x))
        common.push_back(v[j]);
    if ((int)common.size() >= need - 1 && clique(common, need - 1))
      return true;
    chosen.pop_back();
  }
  return false;
}
bool consider(M d) {
  vector<W> v;
  for (M s = d;; s = (s - 1) & d) {
    auto it = buckets.find(s);
    if (it != buckets.end())
      v.insert(v.end(), it->second.begin(), it->second.end());
    if (!s)
      break;
  }
  ++tests;
  maxpool = max(maxpool, v.size());
  int need = __builtin_popcountll(d) + 1;
  if ((int)v.size() < need)
    return false;
  ++expanded;
  chosen.clear();
  if (!clique(v, need))
    return false;
  ofstream out("witness-trade.txt");
  for (int i = 0; i < 38; i++)
    if (!(d >> i & 1))
      out << base[i] << "\n";
  for (auto x : chosen)
    out << x << "\n";
  return true;
}
bool combos(M mask, int at, int left) {
  if (left == 0)
    return consider(mask);
  for (int i = at; i <= 38 - left; i++)
    if (combos(mask | (1ULL << i), i + 1, left - 1))
      return true;
  return false;
}
int main(int argc, char **argv) {
  if (argc != 2)
    return 2;
  D = stoi(argv[1]);
  if (D < 0 || D > 8)
    return 2;
  string s;
  while (cin >> s)
    base.push_back(stoul(s, nullptr, 2));
  if (base.size() != 38)
    return 3;
  sort(base.begin(), base.end());
  for (unsigned i = 0; i < 38; i++) {
    if (base[i] >= (1u << 29) || __builtin_popcount(base[i]) != 13)
      return 4;
    for (unsigned j = 0; j < i; j++)
      if (overlap(base[i], base[j]))
        return 4;
  }
  long long hist[16] = {};
  for (W x = (1u << 13) - 1; x < (1u << 29);) {
    M mask = 0;
    int n = 0;
    for (int i = 0; i < 38; i++)
      if (overlap(x, base[i])) {
        if (++n > D)
          break;
        mask |= 1ULL << i;
      }
    if (n <= D && !binary_search(base.begin(), base.end(), x)) {
      buckets[mask].push_back(x);
      hist[n]++;
    }
    W l = x & -x, h = x + l;
    x = h + (((h ^ x) / l) >> 2);
  }
  for (int i = 0; i <= D; i++)
    cout << "conflict " << i << " candidates " << hist[i] << endl;
  for (int i = 0; i <= D; i++) {
    tests = expanded = maxpool = 0;
    bool yes = combos(0, 0, i);
    cout << "deleted " << i << " subsets " << tests << " large enough "
         << expanded << " largest pool " << maxpool << " found " << yes << endl;
    if (yes)
      return 0;
  }
}
