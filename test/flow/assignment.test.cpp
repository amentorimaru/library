#define PROBLEM "https://judge.yosupo.jp/problem/assignment"
#include <cstdio>
#include <vector>

#include "../../cpp/include/graph/matching.hpp"

int main() {
  int n;
  if (std::scanf("%d", &n) != 1) return 1;
  std::vector<std::vector<long long>> a(static_cast<std::size_t>(n), std::vector<long long>(static_cast<std::size_t>(n)));
  for (auto& row : a) for (auto& x : row) if (std::scanf("%lld", &x) != 1) return 1;
  auto [cost, p] = amentorimaru::hungarian(a);
  std::printf("%lld\n", cost);
  for (int i = 0; i < n; i++) std::printf("%d%c", p[static_cast<std::size_t>(i)], i + 1 == n ? '\n' : ' ');
}
