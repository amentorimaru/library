#define PROBLEM "https://judge.yosupo.jp/problem/general_matching"
#include <cstdio>
#include <vector>

#include "../../cpp/include/graph/matching.hpp"

int main() {
  int n, m;
  if (std::scanf("%d %d", &n, &m) != 2) return 1;
  std::vector<std::pair<int, int>> es;
  for (int i = 0; i < m; i++) {
    int u, v;
    if (std::scanf("%d %d", &u, &v) != 2) return 1;
    es.push_back({u, v});
  }
  auto mate = amentorimaru::general_matching(n, es);
  std::vector<std::pair<int, int>> ps;
  for (int v = 0; v < n; v++) if (mate[static_cast<std::size_t>(v)] > v) ps.push_back({v, mate[static_cast<std::size_t>(v)]});
  std::printf("%zu\n", ps.size());
  for (auto [u, v] : ps) std::printf("%d %d\n", u, v);
}
