#define PROBLEM "https://onlinejudge.u-aizu.ac.jp/courses/library/5/GRL/6/GRL_6_B"
#include <cstdio>

#include "../../cpp/include/graph/flow.hpp"

int main() {
  int n, m, f;
  if (std::scanf("%d %d %d", &n, &m, &f) != 3) return 1;
  amentorimaru::MinCostFlow<int, long long> g(n);
  for (int i = 0; i < m; i++) {
    int u, v, c;
    long long d;
    if (std::scanf("%d %d %d %lld", &u, &v, &c, &d) != 4) return 1;
    g.add_edge(u, v, c, d);
  }
  auto r = g.exact(0, n - 1, f);
  std::printf("%lld\n", r ? *r : -1LL);
}
