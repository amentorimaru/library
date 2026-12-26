#define PROBLEM "https://judge.yosupo.jp/problem/vertex_add_subtree_sum"
#include <cstdio>
#include <vector>

#include "../../cpp/include/data_structure/fenwick.hpp"
#include "../../cpp/include/tree/hld.hpp"

int main() {
  int n, q;
  if (std::scanf("%d %d", &n, &q) != 2) return 1;
  std::vector<long long> a(static_cast<std::size_t>(n));
  for (auto& x : a) if (std::scanf("%lld", &x) != 1) return 1;
  amentorimaru::Graph<int> g(n);
  for (int i = 1; i < n; i++) {
    int p;
    if (std::scanf("%d", &p) != 1) return 1;
    g.add_undirected_edge(p, i);
  }
  amentorimaru::HLD h(g);
  amentorimaru::Fenwick<long long> fw(n);
  for (int v = 0; v < n; v++) fw.add(h.in[static_cast<std::size_t>(v)], a[static_cast<std::size_t>(v)]);
  while (q--) {
    int t;
    if (std::scanf("%d", &t) != 1) return 1;
    if (t == 0) {
      int u, x;
      if (std::scanf("%d %d", &u, &x) != 2) return 1;
      fw.add(h.in[static_cast<std::size_t>(u)], x);
    } else {
      int u;
      if (std::scanf("%d", &u) != 1) return 1;
      auto [l, r] = h.subtree(u);
      std::printf("%lld\n", fw.sum(l, r));
    }
  }
}
