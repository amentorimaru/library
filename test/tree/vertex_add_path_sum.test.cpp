#define PROBLEM "https://judge.yosupo.jp/problem/vertex_add_path_sum"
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
  for (int i = 0; i + 1 < n; i++) {
    int u, v;
    if (std::scanf("%d %d", &u, &v) != 2) return 1;
    g.add_undirected_edge(u, v);
  }
  amentorimaru::HLD h(g);
  amentorimaru::Fenwick<long long> fw(n);
  for (int v = 0; v < n; v++) fw.add(h.in[static_cast<std::size_t>(v)], a[static_cast<std::size_t>(v)]);
  while (q--) {
    int t, x, y;
    if (std::scanf("%d %d %d", &t, &x, &y) != 3) return 1;
    if (t == 0) {
      fw.add(h.in[static_cast<std::size_t>(x)], y);
    } else {
      long long s = 0;
      for (auto seg : h.path(x, y)) s += fw.sum(seg.l, seg.r);
      std::printf("%lld\n", s);
    }
  }
}
