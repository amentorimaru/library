#define PROBLEM "https://judge.yosupo.jp/problem/sort_points_by_argument"
#include <cstdio>
#include <vector>

#include "../../cpp/include/geometry/geometry.hpp"

int main() {
  int n;
  if (std::scanf("%d", &n) != 1) return 1;
  std::vector<amentorimaru::Point2<long long>> p(static_cast<std::size_t>(n));
  for (auto& q : p) if (std::scanf("%lld %lld", &q.x, &q.y) != 2) return 1;
  for (int i : amentorimaru::arg_sort(p)) std::printf("%lld %lld\n", p[static_cast<std::size_t>(i)].x, p[static_cast<std::size_t>(i)].y);
}
