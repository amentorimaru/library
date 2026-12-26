#define PROBLEM "https://judge.yosupo.jp/problem/static_convex_hull"
#include <cstdio>
#include <vector>

#include "../../cpp/include/geometry/geometry.hpp"

int main() {
  int t;
  if (std::scanf("%d", &t) != 1) return 1;
  while (t--) {
    int n;
    if (std::scanf("%d", &n) != 1) return 1;
    std::vector<amentorimaru::Point2<long long>> p(static_cast<std::size_t>(n));
    for (auto& q : p) if (std::scanf("%lld %lld", &q.x, &q.y) != 2) return 1;
    auto h = amentorimaru::convex_hull(p);
    std::printf("%zu\n", h.size());
    for (auto& q : h) std::printf("%lld %lld\n", q.x, q.y);
  }
}
