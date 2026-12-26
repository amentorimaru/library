#define PROBLEM "https://judge.yosupo.jp/problem/rectangle_sum"
#include <array>
#include <cstdio>
#include <tuple>
#include <vector>

#include "../../cpp/include/data_structure/multi.hpp"

int main() {
  int n, q;
  if (std::scanf("%d %d", &n, &q) != 2) return 1;
  std::vector<std::tuple<long long, long long, long long>> p(static_cast<std::size_t>(n));
  for (auto& [x, y, w] : p) if (std::scanf("%lld %lld %lld", &x, &y, &w) != 3) return 1;
  std::vector<std::array<long long, 4>> r(static_cast<std::size_t>(q));
  for (auto& a : r) if (std::scanf("%lld %lld %lld %lld", &a[0], &a[1], &a[2], &a[3]) != 4) return 1;
  for (long long v : amentorimaru::rectangle_sum<long long>(p, r)) std::printf("%lld\n", v);
}
