#define PROBLEM "https://judge.yosupo.jp/problem/bipartite_edge_coloring"
#include <algorithm>
#include <cstdio>
#include <vector>

#include "../../cpp/include/graph/matching.hpp"

int main() {
  int l, r, m;
  if (std::scanf("%d %d %d", &l, &r, &m) != 3) return 1;
  std::vector<std::pair<int, int>> es(static_cast<std::size_t>(m));
  for (auto& [a, b] : es) if (std::scanf("%d %d", &a, &b) != 2) return 1;
  auto c = amentorimaru::bipartite_edge_coloring(l, r, es);
  int k = 0;
  for (int x : c) k = std::max(k, x + 1);
  std::printf("%d\n", k);
  for (int x : c) std::printf("%d\n", x);
}
