#define PROBLEM "https://judge.yosupo.jp/problem/range_affine_range_sum"
#include <cstdio>
#include <vector>

#include "../../cpp/include/data_structure/segtree.hpp"
#include "../../cpp/include/math/modint.hpp"

using Mint = amentorimaru::modint998244353;

int main() {
  int n, q;
  if (std::scanf("%d %d", &n, &q) != 2) return 1;
  std::vector<Mint> a(static_cast<std::size_t>(n));
  for (auto& x : a) {
    long long t;
    if (std::scanf("%lld", &t) != 1) return 1;
    x = Mint(t);
  }
  amentorimaru::RangeAffineSum<Mint> seg(a);
  while (q--) {
    int t, l, r;
    if (std::scanf("%d %d %d", &t, &l, &r) != 3) return 1;
    if (t == 0) {
      long long b, c;
      if (std::scanf("%lld %lld", &b, &c) != 2) return 1;
      seg.affine(l, r, Mint(b), Mint(c));
    } else {
      std::printf("%u\n", seg.sum(l, r).val());
    }
  }
}
