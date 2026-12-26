#define PROBLEM "https://judge.yosupo.jp/problem/shortest_path"
#include <cstdio>

#include "../../cpp/include/graph/shortest_path.hpp"

int main() {
  int n, m, s, t;
  if (std::scanf("%d %d %d %d", &n, &m, &s, &t) != 4) return 1;
  amentorimaru::Graph<long long> g(n);
  for (int i = 0; i < m; i++) {
    int a, b;
    long long c;
    if (std::scanf("%d %d %lld", &a, &b, &c) != 3) return 1;
    g.add_edge(a, b, c);
  }
  auto sp = amentorimaru::dijkstra(g, s);
  auto p = sp.path(t);
  if (!p) {
    std::puts("-1");
    return 0;
  }
  std::printf("%lld %zu\n", sp.dist[static_cast<std::size_t>(t)], p->edges.size());
  for (std::size_t i = 0; i + 1 < p->vertices.size(); i++) std::printf("%d %d\n", p->vertices[i], p->vertices[i + 1]);
}
