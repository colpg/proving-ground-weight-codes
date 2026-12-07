// Clique search split between pair-union words and exceptions (see README.md).
#include <bits/stdc++.h>
using namespace std;
using W = uint32_t;
using U = uint64_t;
const int NW = 48, SW = 80;
template <int N> struct B {
  U w[N]{};
  bool any() const {
    for (auto x : w)
      if (x)
        return true;
    return false;
  }
  int size() const {
    int n = 0;
    for (auto x : w)
      n += __builtin_popcountll(x);
    return n;
  }
  void set(int i) { w[i / 64] |= 1ULL << (i % 64); }
  void clear(int i) { w[i / 64] &= ~(1ULL << (i % 64)); }
  int pop() {
    for (int j = 0; j < N; j++)
      if (w[j]) {
        int k = __builtin_ctzll(w[j]);
        w[j] &= w[j] - 1;
        return j * 64 + k;
      }
    return -1;
  }
  B intersect(const B &b) const {
    B z;
    for (int i = 0; i < N; i++)
      z.w[i] = w[i] & b.w[i];
    return z;
  }
  void minus(const B &b) {
    for (int i = 0; i < N; i++)
      w[i] &= ~b.w[i];
  }
};
using SN = B<SW>;
using NN = B<NW>;
vector<W> S, N;
vector<SN> ss;
vector<NN> sn, nn;
vector<int> sp, np;
long long visited[20] = {};
int low, high, K, root;
string tag;
vector<W> bestwords;
bool ok(W x, W y) { return __builtin_popcount(x & y) <= 6; }
template <int n>
void color(B<n> todo, const vector<B<n>> &edges, vector<int> &ord,
           vector<int> &colors) {
  int color = 0;
  while (todo.any()) {
    color++;
    B<n> can = todo;
    int z;
    while ((z = can.pop()) >= 0) {
      todo.clear(z);
      can.minus(edges[z]);
      ord.push_back(z);
      colors.push_back(color);
    }
  }
}
bool ordinary(NN cur, int need) {
  if (!need) {
    bestwords.clear();
    for (int a : sp)
      bestwords.push_back(S[a]);
    for (int a : np)
      bestwords.push_back(N[a]);
    return true;
  }
  if (cur.size() < need)
    return false;
  vector<int> order, cols;
  color(cur, nn, order, cols);
  for (int j = (int)order.size() - 1; j >= 0; j--) {
    if (cols[j] < need)
      return false;
    int a = order[j];
    np.push_back(a);
    if (ordinary(cur.intersect(nn[a]), need - 1))
      return true;
    np.pop_back();
    cur.clear(a);
  }
  return false;
}
bool special(SN cur, NN nor) {
  int k = sp.size();
  visited[k]++;
  if (k >= low && k <= high && ordinary(nor, K - k))
    return true;
  if (k == high)
    return false;
  vector<int> ord, cols;
  color(cur, ss, ord, cols);
  for (int j = (int)ord.size() - 1; j >= 0; j--) {
    if (k + cols[j] < low)
      return false;
    int a = ord[j];
    sp.push_back(a);
    if (special(cur.intersect(ss[a]), nor.intersect(sn[a])))
      return true;
    sp.pop_back();
    cur.clear(a);
  }
  return false;
}
int main(int argc, char **argv) {
  if (argc != 5 && argc != 6)
    return 2;
  low = atoi(argv[1]);
  high = atoi(argv[2]);
  K = atoi(argv[3]);
  if (low < 0 || high < low || K < high || K > 19)
    return 2;
  tag = argv[4];
  root = argc > 5 ? atoi(argv[5]) : -1;
  W x;
  while (cin >> x)
    if (((x ^ (x >> 14)) & 16383) != 0)
      S.push_back(x);
    else
      N.push_back(x);
  if (!cin.eof() || (S.empty() && N.empty()) || S.size() > SW * 64 ||
      N.size() > NW * 64)
    return 4;
  mt19937 rng(717);
  shuffle(S.begin(), S.end(), rng);
  shuffle(N.begin(), N.end(), rng);
  ss.resize(S.size());
  sn.resize(S.size());
  nn.resize(N.size());
  SN all;
  NN na;
  for (int i = 0; i < (int)S.size(); i++) {
    all.set(i);
    for (int j = 0; j < (int)S.size(); j++)
      if (ok(S[i], S[j]))
        ss[i].set(j);
    for (int j = 0; j < (int)N.size(); j++)
      if (ok(S[i], N[j]))
        sn[i].set(j);
  }
  for (int i = 0; i < (int)N.size(); i++) {
    na.set(i);
    for (int j = 0; j < (int)N.size(); j++)
      if (ok(N[i], N[j]))
        nn[i].set(j);
  }
  if (root >= 0) {
    int idx = find(S.begin(), S.end(), (W)root) - S.begin();
    if (idx >= (int)S.size())
      return 5;
    sp.push_back(idx);
    all = ss[idx];
    na = sn[idx];
  }
  bool found = special(all, na);
  if (found) {
    ofstream out("mixed-" + tag + ".txt");
    for (auto y : bestwords)
      out << y << "\n";
  }
  cout << "found " << found << " special between " << low << " and " << high
       << " target extras " << K << " root " << root << " visits";
  for (int i = 0; i <= high; i++)
    cout << " " << visited[i];
  cout << endl;
}
