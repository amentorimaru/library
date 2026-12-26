#define PROBLEM "https://judge.yosupo.jp/problem/staticrmq"
#include <algorithm>
#include <cstdio>
#include <vector>

#include "../../cpp/include/data_structure/segtree.hpp"

int main() {
  int n, q;
  if (std::scanf("%d %d", &n, &q) != 2) return 1;
  std::vector<int> a(static_cast<std::size_t>(n));
  for (auto& x : a)
    if (std::scanf("%d", &x) != 1) return 1;
  amentorimaru::SparseTable st(a, [](int x, int y) { return std::min(x, y); });
  while (q--) {
    int l, r;
    if (std::scanf("%d %d", &l, &r) != 2) return 1;
    std::printf("%d\n", st.prod(l, r));
  }
}
