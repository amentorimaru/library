#define PROBLEM "https://judge.yosupo.jp/problem/dominatortree"
#include <cstdio>

#include "../../cpp/include/graph/connectivity.hpp"

int main() {
  int n, m, s;
  if (std::scanf("%d %d %d", &n, &m, &s) != 3) return 1;
  amentorimaru::Graph<int> g(n);
  for (int i = 0; i < m; i++) {
    int u, v;
    if (std::scanf("%d %d", &u, &v) != 2) return 1;
    g.add_edge(u, v);
  }
  auto idom = amentorimaru::dominator_tree(g, s);
  for (int i = 0; i < n; i++) std::printf("%d%c", idom[static_cast<std::size_t>(i)], i + 1 == n ? '\n' : ' ');
}
