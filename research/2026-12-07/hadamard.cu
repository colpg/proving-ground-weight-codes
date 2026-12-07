// All 28 row and 28 column normalizations for each order-28 representative.
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cuda_runtime.h>
#include <fstream>
#include <iostream>
#include <numeric>
#include <random>
#include <sstream>
#include <string>
#include <vector>
using W = unsigned;
using U = uint64_t;
using namespace std;
#define CK(x)                                                                  \
  do {                                                                         \
    auto e = (x);                                                              \
    if (e != cudaSuccess) {                                                    \
      cerr << cudaGetErrorString(e) << endl;                                   \
      exit(2);                                                                 \
    }                                                                          \
  } while (0)
const int L = 32;
struct Set {
  U w[L] = {};
};
vector<Set> graph;
vector<int> path;
int best, glob;
long long nodes;
vector<W> candidates, base;
string flavor;
bool branch(Set rem, int l) {
  ++nodes;
  if (l > best) {
    best = l;
    if (l > glob) {
      glob = l;
      cout << "NEW total " << (27 + l) << " at " << flavor << " nodes " << nodes
           << endl;
      ofstream o("had-" + flavor + "-" + to_string(27 + l) + ".txt");
      for (W x : base)
        o << x << "\n";
      for (int a : path)
        o << ((3u << 27) | candidates[a]) << "\n";
    }
  }
  if (l == 12)
    return true;
  vector<int> order, colors;
  Set todo = rem;
  int col = 0, words = (candidates.size() + 63) / 64;
  while (true) {
    bool any = false;
    for (int j = 0; j < words; j++)
      if (todo.w[j]) {
        any = true;
        break;
      }
    if (!any)
      break;
    ++col;
    Set can = todo;
    for (int j = 0; j < words; j++)
      while (can.w[j]) {
        int bit = __builtin_ctzll(can.w[j]), a = 64 * j + bit;
        can.w[j] &= ~(1ULL << bit);
        todo.w[j] &= ~(1ULL << bit);
        order.push_back(a);
        colors.push_back(col);
        for (int k = j; k < words; k++)
          can.w[k] &= ~graph[a].w[k];
      }
  }
  int limit = max(best, glob);
  for (int t = (int)order.size() - 1; t >= 0; t--) {
    if (l + colors[t] <= limit)
      return false;
    int a = order[t];
    Set q{};
    for (int j = 0; j < words; j++)
      q.w[j] = rem.w[j] & graph[a].w[j];
    path.push_back(a);
    if (branch(q, l + 1))
      return true;
    path.pop_back();
    limit = max(best, glob);
    rem.w[a / 64] &= ~(1ULL << (a % 64));
  }
  return false;
}
const int CAP = 2048;
__global__ void allsieve(W *diff, W *masks, int n, W *result, int *counts) {
  int i = blockIdx.x * blockDim.x + threadIdx.x;
  if (i >= n)
    return;
  W x = masks[i], valid = ((1u << 28) - 1) ^ x;
  for (int j = 0; j < 27 && valid; j++) {
    W d = diff[j];
    int k = __popc(x & d);
    if (k <= 4)
      valid &= d;
    else if (k >= 7)
      valid &= ~d;
  }
  while (valid) {
    int c = __ffs(valid) - 1;
    int pos = atomicAdd(counts + c, 1);
    if (pos < CAP)
      result[c * CAP + pos] = x;
    valid &= valid - 1;
  }
}
int main(int argc, char **argv) {
  if (argc != 5)
    return 2;
  CK(cudaSetDevice(atoi(argv[1])));
  int lo = atoi(argv[2]), hi = atoi(argv[3]), nr = atoi(argv[4]);
  if (lo < 0 || hi > 487 || hi <= lo || nr < 1 || nr > 28)
    return 2;
  vector<W> masks;
  for (W x = (1u << 11) - 1; x < (1u << 28);) {
    masks.push_back(x);
    W l = x & -x, h = x + l;
    x = h + (((x ^ h) / l) >> 2);
  }
  W *diff, *arr, *res;
  int *cnt;
  CK(cudaMalloc(&diff, 27 * 4));
  CK(cudaMalloc(&arr, masks.size() * 4));
  CK(cudaMemcpy(arr, masks.data(), masks.size() * 4, cudaMemcpyHostToDevice));
  CK(cudaMalloc(&res, CAP * 28 * 4));
  CK(cudaMalloc(&cnt, 28 * 4));
  vector<W> pool(28 * CAP);
  ifstream file("had28.txt");
  if (!file) {
    cerr << "Cannot read the catalogue had28.txt" << endl;
    return 2;
  }
  string line;
  int idx = 0;
  glob = 9;
  int maxpool = 0, skips = 0, done = 0;
  long totalnodes = 0;
  while (getline(file, line)) {
    if (idx < lo) {
      idx++;
      continue;
    }
    if (idx >= hi)
      break;
    istringstream is(line);
    vector<W> raw;
    W u;
    while (is >> hex >> u)
      raw.push_back(u);
    assert(raw.size() == 28);
    for (int r = 0; r < nr; r++) {
      vector<W> d;
      for (int i = 0; i < 28; i++)
        if (i != r)
          d.push_back(raw[r] ^ raw[i]);
      CK(cudaMemcpy(diff, d.data(), 108, cudaMemcpyHostToDevice));
      CK(cudaMemset(cnt, 0, 28 * 4));
      allsieve<<<(masks.size() + 255) / 256, 256>>>(diff, arr, masks.size(),
                                                    res, cnt);
      CK(cudaGetLastError());
      int counts[28];
      CK(cudaMemcpy(counts, cnt, 28 * 4, cudaMemcpyDeviceToHost));
      CK(cudaMemcpy(pool.data(), res, CAP * 28 * 4, cudaMemcpyDeviceToHost));
      for (int c = 0; c < 28; c++) {
        int n = counts[c];
        if (n > CAP) {
          skips++;
          cerr << "overflow " << idx << " " << r << " " << c << " " << n
               << endl;
          continue;
        }
        done++;
        maxpool = max(maxpool, n);
        if (n <= glob)
          continue;
        auto compact = [c](W x) {
          return (x & ((1u << c) - 1)) | ((x >> (c + 1)) << c);
        };
        base.clear();
        for (W y : d) {
          W z = compact(y >> c & 1 ? y : (y ^ ((1u << 28) - 1)));
          assert(__builtin_popcount(z) == 13);
          base.push_back(z);
        }
        candidates.clear();
        for (int i = 0; i < n; i++)
          candidates.push_back(compact(pool[c * CAP + i]));
        sort(candidates.begin(), candidates.end());
        graph.assign(n, Set());
        Set all{};
        for (int i = 0; i < n; i++) {
          all.w[i / 64] |= 1ULL << (i % 64);
          for (int j = 0; j < n; j++)
            if (__builtin_popcount(candidates[i] & candidates[j]) <= 4)
              graph[i].w[j / 64] |= 1ULL << (j % 64);
        }
        best = 0;
        nodes = 0;
        flavor = to_string(idx) + "-" + to_string(r) + "-" + to_string(c);
        path.clear();
        if (branch(all, 0))
          return 0;
        totalnodes += nodes;
      }
    }
    if (idx % 5 == 0)
      cout << "finished matrix " << idx << " configurations " << done
           << " maxpool " << maxpool << " max incl Paley " << glob + 27
           << " graph nodes " << totalnodes << " overflows " << skips << endl;
    idx++;
  }
  if (skips || done != (hi - lo) * nr * 28) {
    cerr << "Incomplete run" << endl;
    return 3;
  }
  cout << "DONE " << lo << " " << idx << " row count " << nr
       << " configurations " << done << " maxpool " << maxpool
       << " max incl Paley " << glob + 27 << " overflows " << skips << endl;
}
