#define PROBLEM "https://judge.yosupo.jp/problem/dynamic_tree_vertex_add_path_sum"
#include <cstdio>
#include <vector>

#include "../../cpp/include/tree/link_cut_tree.hpp"

struct Add {
  long long operator()(long long a, long long b) const { return a + b; }
};

int main() {
  int n, q;
  if (std::scanf("%d %d", &n, &q) != 2) return 1;
  std::vector<long long> a(static_cast<std::size_t>(n));
  for (auto& x : a) if (std::scanf("%lld", &x) != 1) return 1;
  amentorimaru::LinkCutTree<long long, Add> t(a, Add{}, 0);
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
      t.set(p, t.get(p) + x);
    } else {
      int u, v;
      if (std::scanf("%d %d", &u, &v) != 2) return 1;
      std::printf("%lld\n", t.prod(u, v));
    }
  }
}
