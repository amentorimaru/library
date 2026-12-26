#define PROBLEM "https://judge.yosupo.jp/problem/cycle_detection"
#include <cstdio>

#include "../../cpp/include/graph/graph_extra.hpp"

int main() {
  int n, m;
  if (std::scanf("%d %d", &n, &m) != 2) return 1;
  amentorimaru::Graph<int> g(n);
  for (int i = 0; i < m; i++) {
    int u, v;
    if (std::scanf("%d %d", &u, &v) != 2) return 1;
    g.add_edge(u, v);
  }
  auto c = amentorimaru::directed_cycle(g);
  if (!c) {
    std::printf("-1\n");
    return 0;
  }
  std::printf("%zu\n", c->size());
  for (int e : *c) std::printf("%d\n", e);
}
