#define PROBLEM "https://judge.yosupo.jp/problem/furthest_pair"
#include <cstdio>
#include <map>
#include <utility>
#include <vector>

#include "../../cpp/include/geometry/geometry.hpp"

int main() {
  int t;
  if (std::scanf("%d", &t) != 1) return 1;
  while (t--) {
    int n;
    if (std::scanf("%d", &n) != 1) return 1;
    std::vector<amentorimaru::Point2<long long>> p(static_cast<std::size_t>(n));
    std::map<std::pair<long long, long long>, int> id;
    for (int i = 0; i < n; i++) {
      auto& q = p[static_cast<std::size_t>(i)];
      if (std::scanf("%lld %lld", &q.x, &q.y) != 2) return 1;
      id[{q.x, q.y}] = i;
    }
    auto h = amentorimaru::convex_hull(p);
    if (h.size() == 1) {
      std::printf("0 %d\n", n > 1 ? 1 : 0);
      continue;
    }
    auto [d, i, j] = amentorimaru::convex_diameter(h);
    (void)d;
    auto a = h[static_cast<std::size_t>(i)], b = h[static_cast<std::size_t>(j)];
    std::printf("%d %d\n", id[{a.x, a.y}], id[{b.x, b.y}]);
  }
}
