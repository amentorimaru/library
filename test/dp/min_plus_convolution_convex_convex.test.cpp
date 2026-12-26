#define PROBLEM "https://judge.yosupo.jp/problem/min_plus_convolution_convex_convex"
#include <cstdio>
#include <vector>

#include "../../cpp/include/dp/optimization.hpp"

int main() {
  int n, m;
  if (std::scanf("%d %d", &n, &m) != 2) return 1;
  std::vector<long long> a(static_cast<std::size_t>(n)), b(static_cast<std::size_t>(m));
  for (auto& x : a) if (std::scanf("%lld", &x) != 1) return 1;
  for (auto& x : b) if (std::scanf("%lld", &x) != 1) return 1;
  auto c = amentorimaru::min_plus_convex(a, b);
  for (std::size_t i = 0; i < c.size(); i++) std::printf("%lld%c", c[i], i + 1 == c.size() ? '\n' : ' ');
}
