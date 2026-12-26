#define PROBLEM "https://judge.yosupo.jp/problem/point_set_range_composite"
#include <cstdio>
#include <utility>
#include <vector>

#include "../../cpp/include/data_structure/segtree.hpp"

using P = std::pair<long long, long long>;
constexpr long long MOD = 998244353;

int main() {
  int n, q;
  if (std::scanf("%d %d", &n, &q) != 2) return 1;
  std::vector<P> v(static_cast<std::size_t>(n));
  for (auto& [a, b] : v)
    if (std::scanf("%lld %lld", &a, &b) != 2) return 1;
  // 左から順に合成：f の後に g
  amentorimaru::SegTree seg(v, [](P f, P g) { return P{f.first * g.first % MOD, (f.second * g.first + g.second) % MOD}; }, P{1, 0});
  while (q--) {
    int t;
    long long a, b, c;
    if (std::scanf("%d %lld %lld %lld", &t, &a, &b, &c) != 4) return 1;
    if (t == 0) {
      seg.set(static_cast<int>(a), {b, c});
    } else {
      P f = seg.prod(static_cast<int>(a), static_cast<int>(b));
      std::printf("%lld\n", (f.first * c + f.second) % MOD);
    }
  }
}
