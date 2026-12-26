#define PROBLEM "https://judge.yosupo.jp/problem/vertex_set_path_composite"
#include <cstdio>
#include <vector>

#include "../../cpp/include/data_structure/segtree.hpp"
#include "../../cpp/include/math/modint.hpp"
#include "../../cpp/include/tree/hld.hpp"

using mint = amentorimaru::modint998244353;
struct F {
  mint a, b;  // x ↦ a x + b
};
// 先に l、次に r を適用
static F compose(const F& l, const F& r) { return {r.a * l.a, r.a * l.b + r.b}; }
static F compose_rev(const F& l, const F& r) { return compose(r, l); }

int main() {
  int n, q;
  if (std::scanf("%d %d", &n, &q) != 2) return 1;
  std::vector<F> f(static_cast<std::size_t>(n));
  for (auto& x : f) {
    int a, b;
    if (std::scanf("%d %d", &a, &b) != 2) return 1;
    x = {mint(a), mint(b)};
  }
  amentorimaru::Graph<int> g(n);
  for (int i = 0; i + 1 < n; i++) {
    int u, v;
    if (std::scanf("%d %d", &u, &v) != 2) return 1;
    g.add_undirected_edge(u, v);
  }
  amentorimaru::HLD h(g);
  std::vector<F> init(static_cast<std::size_t>(n));
  for (int v = 0; v < n; v++) init[static_cast<std::size_t>(h.in[static_cast<std::size_t>(v)])] = f[static_cast<std::size_t>(v)];
  const F id{mint(1), mint(0)};
  amentorimaru::SegTree fwd(init, compose, id);
  amentorimaru::SegTree rev(init, compose_rev, id);
  while (q--) {
    int t, x, y, z;
    if (std::scanf("%d %d %d %d", &t, &x, &y, &z) != 4) return 1;
    if (t == 0) {
      F nf{mint(y), mint(z)};
      fwd.set(h.in[static_cast<std::size_t>(x)], nf);
      rev.set(h.in[static_cast<std::size_t>(x)], nf);
    } else {
      F r = amentorimaru::path_fold(
          h, x, y, id, compose, [&](int l, int r2) { return fwd.prod(l, r2); }, [&](int l, int r2) { return rev.prod(l, r2); });
      std::printf("%u\n", (r.a * mint(z) + r.b).val());
    }
  }
}
