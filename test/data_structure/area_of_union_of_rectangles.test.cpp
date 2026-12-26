#define PROBLEM "https://judge.yosupo.jp/problem/area_of_union_of_rectangles"
#include <array>
#include <cstdio>
#include <vector>

#include "../../cpp/include/data_structure/multi.hpp"

int main() {
  int n;
  if (std::scanf("%d", &n) != 1) return 1;
  std::vector<std::array<long long, 4>> r(static_cast<std::size_t>(n));
  for (auto& a : r) if (std::scanf("%lld %lld %lld %lld", &a[0], &a[1], &a[2], &a[3]) != 4) return 1;
  std::printf("%lld\n", amentorimaru::union_area(r));
}
