#define PROBLEM "https://judge.yosupo.jp/problem/general_weighted_matching"
#include <cstdio>
#include <vector>

#include "../../cpp/include/graph/matching.hpp"

int main() {
  int n, m;
  if (std::scanf("%d %d", &n, &m) != 2) return 1;
  amentorimaru::WeightedMatching wm(n);
  for (int i = 0; i < m; i++) {
    int u, v;
    long long w;
    if (std::scanf("%d %d %lld", &u, &v, &w) != 3) return 1;
    wm.add_edge(u, v, w);
  }
  auto [tot, mate] = wm.solve();
  std::vector<std::pair<int, int>> ps;
  for (int v = 0; v < n; v++) if (mate[static_cast<std::size_t>(v)] > v) ps.push_back({v, mate[static_cast<std::size_t>(v)]});
  std::printf("%zu %lld\n", ps.size(), tot);
  for (auto [u, v] : ps) std::printf("%d %d\n", u, v);
}
