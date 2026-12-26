#define PROBLEM "https://judge.yosupo.jp/problem/cartesian_tree"
#include <cstdio>
#include <vector>

#include "../../cpp/include/tree/tree_extra.hpp"

int main() {
  int n;
  if (std::scanf("%d", &n) != 1) return 1;
  std::vector<int> a(static_cast<std::size_t>(n));
  for (auto& x : a) if (std::scanf("%d", &x) != 1) return 1;
  auto c = amentorimaru::cartesian_tree(a);
  for (int i = 0; i < n; i++) {
    const int p = c.parent[static_cast<std::size_t>(i)];
    std::printf("%d%c", p < 0 ? i : p, i + 1 == n ? '\n' : ' ');
  }
}
