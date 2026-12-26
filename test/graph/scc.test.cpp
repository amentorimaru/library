#define PROBLEM "https://judge.yosupo.jp/problem/scc"
#include <cstdio>

#include "../../cpp/include/graph/connectivity.hpp"

int main() {
  int n, m;
  if (std::scanf("%d %d", &n, &m) != 2) return 1;
  amentorimaru::Graph<int> g(n);
  for (int i = 0; i < m; i++) {
    int u, v;
    if (std::scanf("%d %d", &u, &v) != 2) return 1;
    g.add_edge(u, v);
  }
  auto r = amentorimaru::scc(g);
  std::printf("%d\n", r.count);
  for (auto& gr : r.groups) {
    std::printf("%zu", gr.size());
    for (int v : gr) std::printf(" %d", v);
    std::printf("\n");
  }
}
