#define PROBLEM "https://judge.yosupo.jp/problem/point_add_range_sum"
#include <cstdio>
#include <vector>

#include "../../cpp/include/data_structure/fenwick.hpp"

int main() {
  int n, q;
  if (std::scanf("%d %d", &n, &q) != 2) return 1;
  std::vector<long long> a(static_cast<std::size_t>(n));
  for (auto& x : a)
    if (std::scanf("%lld", &x) != 1) return 1;
  amentorimaru::Fenwick<long long> f(a);
  while (q--) {
    int t, x;
    long long y;
    if (std::scanf("%d %d %lld", &t, &x, &y) != 3) return 1;
    if (t == 0) f.add(x, y);
    else std::printf("%lld\n", f.sum(x, static_cast<int>(y)));
  }
}
