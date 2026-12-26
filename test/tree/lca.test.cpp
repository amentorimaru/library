#define PROBLEM "https://judge.yosupo.jp/problem/lca"
#include <cstdio>

#include "../../cpp/include/tree/tree.hpp"

int main() {
  int n, q;
  if (std::scanf("%d %d", &n, &q) != 2) return 1;
  amentorimaru::Graph<long long> g(n);
  for (int i = 1; i < n; i++) {
    int p;
    if (std::scanf("%d", &p) != 1) return 1;
    g.add_undirected_edge(p, i);
  }
  amentorimaru::RootedTree<long long> t(g, 0);
  while (q--) {
    int u, v;
    if (std::scanf("%d %d", &u, &v) != 2) return 1;
    std::printf("%d\n", t.lca(u, v));
  }
}
