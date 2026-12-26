#define PROBLEM "https://judge.yosupo.jp/problem/biconnected_components"
#include <cstdio>
#include <vector>

#include "../../cpp/include/graph/connectivity.hpp"

int main() {
  int n, m;
  if (std::scanf("%d %d", &n, &m) != 2) return 1;
  amentorimaru::Graph<int> g(n);
  for (int i = 0; i < m; i++) {
    int u, v;
    if (std::scanf("%d %d", &u, &v) != 2) return 1;
    g.add_undirected_edge(u, v);
  }
  auto r = amentorimaru::biconnected_components(g);
  std::printf("%zu\n", r.block_vertices.size());
  for (auto& vs : r.block_vertices) {
    std::printf("%zu", vs.size());
    for (int v : vs) std::printf(" %d", v);
    std::printf("\n");
  }
}
