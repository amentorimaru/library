#define PROBLEM "https://judge.yosupo.jp/problem/manhattanmst"
#include <cstdio>
#include <vector>

#include "../../cpp/include/graph/mst_extra.hpp"

int main() {
  int n;
  if (std::scanf("%d", &n) != 1) return 1;
  std::vector<long long> x(static_cast<std::size_t>(n)), y(static_cast<std::size_t>(n));
  for (int i = 0; i < n; i++) if (std::scanf("%lld %lld", &x[static_cast<std::size_t>(i)], &y[static_cast<std::size_t>(i)]) != 2) return 1;
  auto [cost, es] = amentorimaru::manhattan_mst(x, y);
  std::printf("%lld\n", cost);
  for (auto [u, v] : es) std::printf("%d %d\n", u, v);
}
