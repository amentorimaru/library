#define PROBLEM "https://judge.yosupo.jp/problem/static_range_count_distinct"
#include <cstdio>
#include <utility>
#include <vector>

#include "../../cpp/include/data_structure/wavelet.hpp"

int main() {
  int n, q;
  if (std::scanf("%d %d", &n, &q) != 2) return 1;
  std::vector<int> a(static_cast<std::size_t>(n));
  for (auto& x : a) if (std::scanf("%d", &x) != 1) return 1;
  std::vector<std::pair<int, int>> qs(static_cast<std::size_t>(q));
  for (auto& [l, r] : qs) if (std::scanf("%d %d", &l, &r) != 2) return 1;
  for (int v : amentorimaru::distinct_count(a, qs)) std::printf("%d\n", v);
}
