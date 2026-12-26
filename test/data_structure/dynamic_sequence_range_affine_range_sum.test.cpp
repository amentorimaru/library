#define PROBLEM "https://judge.yosupo.jp/problem/dynamic_sequence_range_affine_range_sum"
#include <cstdio>
#include <utility>
#include <vector>

#include "../../cpp/include/data_structure/sequence.hpp"

using u64 = unsigned long long;
constexpr u64 MOD = 998244353;
struct S {
  u64 sum, len;
};

int main() {
  int n, q;
  if (std::scanf("%d %d", &n, &q) != 2) return 1;
  std::vector<S> a(static_cast<std::size_t>(n));
  for (auto& x : a) {
    if (std::scanf("%llu", &x.sum) != 1) return 1;
    x.len = 1;
  }
  using F = std::pair<u64, u64>;
  auto t = amentorimaru::make_treap(
      a, [](const S& x, const S& y) { return S{(x.sum + y.sum) % MOD, x.len + y.len}; }, S{0, 0},
      [](const F& f, const S& x) { return S{(f.first * x.sum + f.second * x.len) % MOD, x.len}; },
      [](const F& f, const F& g) { return F{f.first * g.first % MOD, (f.first * g.second + f.second) % MOD}; }, F{1, 0});
  while (q--) {
    int c;
    if (std::scanf("%d", &c) != 1) return 1;
    if (c == 0) {
      int i;
      u64 x;
      if (std::scanf("%d %llu", &i, &x) != 2) return 1;
      t.insert(i, S{x, 1});
    } else if (c == 1) {
      int i;
      if (std::scanf("%d", &i) != 1) return 1;
      t.erase(i);
    } else if (c == 2) {
      int l, r;
      if (std::scanf("%d %d", &l, &r) != 2) return 1;
      t.reverse(l, r);
    } else if (c == 3) {
      int l, r;
      u64 b, cc;
      if (std::scanf("%d %d %llu %llu", &l, &r, &b, &cc) != 4) return 1;
      t.apply(l, r, F{b, cc});
    } else {
      int l, r;
      if (std::scanf("%d %d", &l, &r) != 2) return 1;
      std::printf("%llu\n", t.prod(l, r).sum);
    }
  }
}
