#define PROBLEM "https://onlinejudge.u-aizu.ac.jp/courses/library/5/GRL/1/GRL_1_C"
#include <cstdio>
#include <vector>

#include "../../cpp/include/graph/shortest_path.hpp"

int main() {
  int n, m;
  if (std::scanf("%d %d", &n, &m) != 2) return 1;
  const long long INF = amentorimaru::INF64;
  std::vector<std::vector<long long>> d(static_cast<std::size_t>(n), std::vector<long long>(static_cast<std::size_t>(n), INF));
  for (int i = 0; i < n; i++) d[static_cast<std::size_t>(i)][static_cast<std::size_t>(i)] = 0;
  for (int i = 0; i < m; i++) {
    int a, b;
    long long c;
    if (std::scanf("%d %d %lld", &a, &b, &c) != 3) return 1;
    d[static_cast<std::size_t>(a)][static_cast<std::size_t>(b)] = c;
  }
  if (amentorimaru::floyd_warshall(d)) {
    std::puts("NEGATIVE CYCLE");
    return 0;
  }
  for (auto& row : d) {
    for (std::size_t j = 0; j < row.size(); j++) {
      if (j) std::putchar(' ');
      if (row[j] == INF) std::printf("INF");
      else std::printf("%lld", row[j]);
    }
    std::putchar('\n');
  }
}
