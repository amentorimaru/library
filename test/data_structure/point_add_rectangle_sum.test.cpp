#define PROBLEM "https://judge.yosupo.jp/problem/point_add_rectangle_sum"
#include <array>
#include <cstdio>
#include <tuple>
#include <vector>

#include "../../cpp/include/data_structure/multi.hpp"

int main() {
  int n, q;
  if (std::scanf("%d %d", &n, &q) != 2) return 1;
  std::vector<std::array<long long, 5>> qs(static_cast<std::size_t>(n + q));
  std::vector<std::pair<long long, long long>> pts;
  for (int i = 0; i < n + q; i++) {
    auto& a = qs[static_cast<std::size_t>(i)];
    if (i < n) {
      a[0] = 0;
      if (std::scanf("%lld %lld %lld", &a[1], &a[2], &a[3]) != 3) return 1;
    } else {
      if (std::scanf("%lld", &a[0]) != 1) return 1;
      if (a[0] == 0) {
        if (std::scanf("%lld %lld %lld", &a[1], &a[2], &a[3]) != 3) return 1;
      } else if (std::scanf("%lld %lld %lld %lld", &a[1], &a[2], &a[3], &a[4]) != 4) return 1;
    }
    if (a[0] == 0) pts.push_back({a[1], a[2]});
  }
  amentorimaru::SparseFenwick2D<long long> f(pts);
  for (auto& a : qs) {
    if (a[0] == 0) f.add(a[1], a[2], a[3]);
    else std::printf("%lld\n", f.sum(a[1], a[2], a[3], a[4]));
  }
}
