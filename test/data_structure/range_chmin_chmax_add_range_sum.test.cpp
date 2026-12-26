#define PROBLEM "https://judge.yosupo.jp/problem/range_chmin_chmax_add_range_sum"
#include <cstdio>
#include <vector>

#include "../../cpp/include/data_structure/segtree_extra.hpp"

int main() {
  int n, q;
  if (std::scanf("%d %d", &n, &q) != 2) return 1;
  std::vector<long long> a(static_cast<std::size_t>(n));
  for (auto& x : a) if (std::scanf("%lld", &x) != 1) return 1;
  amentorimaru::SegTreeBeats b(a);
  while (q--) {
    int t, l, r;
    if (std::scanf("%d %d %d", &t, &l, &r) != 3) return 1;
    if (t == 3) {
      std::printf("%lld\n", b.sum(l, r));
      continue;
    }
    long long x;
    if (std::scanf("%lld", &x) != 1) return 1;
    if (t == 0) b.chmin(l, r, x);
    else if (t == 1) b.chmax(l, r, x);
    else b.add(l, r, x);
  }
}
