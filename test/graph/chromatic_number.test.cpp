#define PROBLEM "https://judge.yosupo.jp/problem/chromatic_number"
#include <cstdio>

#include "../../cpp/include/graph/graph_search.hpp"

int main() {
  int n, m;
  if (std::scanf("%d %d", &n, &m) != 2) return 1;
  amentorimaru::Graph<int> g(n);
  for (int i = 0; i < m; i++) {
    int u, v;
    if (std::scanf("%d %d", &u, &v) != 2) return 1;
    g.add_undirected_edge(u, v);
  }
  std::printf("%d\n", amentorimaru::chromatic_number(g));
}
