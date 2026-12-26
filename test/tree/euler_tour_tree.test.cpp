#define PROBLEM "https://judge.yosupo.jp/problem/dynamic_tree_vertex_add_subtree_sum"
#include <cstdio>
#include <vector>

#include "../../cpp/include/tree/euler_tour_tree.hpp"

int main() {
  int n, q;
  if (std::scanf("%d %d", &n, &q) != 2) return 1;
  std::vector<long long> a(static_cast<std::size_t>(n));
  for (auto& x : a) if (std::scanf("%lld", &x) != 1) return 1;
  amentorimaru::EulerTourTree<long long> t(a);
  for (int i = 0; i + 1 < n; i++) {
    int u, v;
    if (std::scanf("%d %d", &u, &v) != 2) return 1;
    t.link(u, v);
  }
  while (q--) {
    int op;
    if (std::scanf("%d", &op) != 1) return 1;
    if (op == 0) {
      int u, v, w, x;
      if (std::scanf("%d %d %d %d", &u, &v, &w, &x) != 4) return 1;
      t.cut(u, v);
      t.link(w, x);
    } else if (op == 1) {
      int p;
      long long x;
      if (std::scanf("%d %lld", &p, &x) != 2) return 1;
      t.add(p, x);
    } else {
      int v, p;
      if (std::scanf("%d %d", &v, &p) != 2) return 1;
      std::printf("%lld\n", t.subtree_sum(v, p));
    }
  }
}
