#define PROBLEM "https://judge.yosupo.jp/problem/staticrmq"
#include <algorithm>
#include <cstdio>
#include <vector>

#include "../../cpp/include/data_structure/segtree_extra.hpp"

int main() {
  int n, q;
  if (std::scanf("%d %d", &n, &q) != 2) return 1;
  std::vector<int> a(static_cast<std::size_t>(n));
  for (auto& x : a) if (std::scanf("%d", &x) != 1) return 1;
  amentorimaru::LinearRmq<int> rmq(a);
  auto mn = [](int x, int y) { return std::min(x, y); };
  amentorimaru::DisjointSparseTable<int, decltype(mn)> ds(a, mn);
  while (q--) {
    int l, r;
    if (std::scanf("%d %d", &l, &r) != 2) return 1;
    int x = a[static_cast<std::size_t>(rmq.argmin(l, r))];
    if (x != ds.prod(l, r)) return 1;
    std::printf("%d\n", x);
  }
}
