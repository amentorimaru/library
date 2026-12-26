#define PROBLEM "https://judge.yosupo.jp/problem/eulerian_trail_undirected"
#include <cstdio>

#include "../../cpp/include/graph/graph_extra.hpp"

int main() {
  int t;
  if (std::scanf("%d", &t) != 1) return 1;
  while (t--) {
    int n, m;
    if (std::scanf("%d %d", &n, &m) != 2) return 1;
    amentorimaru::Graph<int> g(n);
    for (int i = 0; i < m; i++) {
      int u, v;
      if (std::scanf("%d %d", &u, &v) != 2) return 1;
      g.add_undirected_edge(u, v);
    }
    auto p = amentorimaru::euler_path(g, false);
    if (!p) {
      std::printf("No\n");
      continue;
    }
    std::printf("Yes\n");
    for (std::size_t i = 0; i < p->vertices.size(); i++) std::printf("%d%c", p->vertices[i], i + 1 == p->vertices.size() ? '\n' : ' ');
    for (std::size_t i = 0; i < p->edges.size(); i++) std::printf("%d%c", p->edges[i], i + 1 == p->edges.size() ? '\n' : ' ');
    if (p->edges.empty()) std::printf("\n");
  }
}
