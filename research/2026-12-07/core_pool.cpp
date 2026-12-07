// Keep the incumbent rows without bit 28, optionally removing given zero-based
// line numbers.
#include <bits/stdc++.h>
using namespace std;
using W = unsigned;
int main(int argc, char **argv) {
  set<int> del;
  for (int i = 1; i < argc; i++)
    del.insert(atoi(argv[i]));
  vector<W> base;
  string s;
  int idx = 0;
  while (cin >> s) {
    if (s.size() != 29 || s.find_first_not_of("01") != string::npos)
      return 2;
    W x = stoul(s, nullptr, 2);
    if (__builtin_popcount(x) != 13)
      return 2;
    if (!(x >> 28) && !del.count(idx))
      base.push_back(x);
    idx++;
  }
  if (idx != 38 || base.empty())
    return 2;
  for (W x = (1u << 13) - 1; x < (1u << 29);) {
    bool ok = true;
    for (auto b : base)
      if (__builtin_popcount(b & x) > 6) {
        ok = false;
        break;
      }
    if (ok)
      cout << x << "\n";
    W l = x & -x, h = x + l;
    x = h + (((h ^ x) / l) >> 2);
  }
}
