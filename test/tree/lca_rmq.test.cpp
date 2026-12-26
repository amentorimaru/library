#define PROBLEM "https://judge.yosupo.jp/problem/lca"
#include <cstdio>

#include "../../cpp/include/tree/tree_extra.hpp"

int main() {
  int n, q;
  if (std::scanf("%d %d", &n, &q) != 2) return 1;
  amentorimaru::Graph<int> g(n);
  for (int i = 1; i < n; i++) {
    int p;
    if (std::scanf("%d", &p) != 1) return 1;
    g.add_undirected_edge(p, i);
  }
  amentorimaru::RootedTree<int> t(g, 0);
  amentorimaru::LcaRmq<int> l(t);
  while (q--) {
    int u, v;
    if (std::scanf("%d %d", &u, &v) != 2) return 1;
    std::printf("%d\n", l.lca(u, v));
  }
}
