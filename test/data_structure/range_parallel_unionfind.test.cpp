#define PROBLEM "https://judge.yosupo.jp/problem/range_parallel_unionfind"
#include <cstdio>
#include <vector>

#include "../../cpp/include/graph/dsu.hpp"
#include "../../cpp/include/graph/dsu_extra.hpp"

int main() {
  constexpr unsigned long long MOD = 998244353;
  int n, q;
  if (std::scanf("%d %d", &n, &q) != 2) return 1;
  std::vector<unsigned long long> x(static_cast<std::size_t>(n));
  for (auto& v : x) if (std::scanf("%llu", &v) != 1) return 1;
  amentorimaru::RangeParallelDSU rp(n);
  amentorimaru::DSU d(n);
  unsigned long long ans = 0;
  while (q--) {
    int k, a, b;
    if (std::scanf("%d %d %d", &k, &a, &b) != 3) return 1;
    rp.merge(a, b, k, [&](int u, int v) {
      int lu = d.leader(u), lv = d.leader(v);
      ans = (ans + x[static_cast<std::size_t>(lu)] * x[static_cast<std::size_t>(lv)]) % MOD;
      unsigned long long s = (x[static_cast<std::size_t>(lu)] + x[static_cast<std::size_t>(lv)]) % MOD;
      x[static_cast<std::size_t>(d.merge(lu, lv))] = s;
    });
    std::printf("%llu\n", ans);
  }
}
