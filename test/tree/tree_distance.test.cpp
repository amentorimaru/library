#define PROBLEM "https://judge.yosupo.jp/problem/frequency_table_of_tree_distance"
#include <cstdio>

#include "../../cpp/include/tree/tree_advanced.hpp"

int main() {
  int n;
  if (std::scanf("%d", &n) != 1) return 1;
  amentorimaru::Graph<int> g(n);
  for (int i = 0; i + 1 < n; i++) {
    int u, v;
    if (std::scanf("%d %d", &u, &v) != 2) return 1;
    g.add_undirected_edge(u, v);
  }
  auto c = amentorimaru::tree_distance_counts(g);
  for (int d = 1; d < n; d++) std::printf("%lld%c", c[static_cast<std::size_t>(d)], d + 1 == n ? '\n' : ' ');
}
