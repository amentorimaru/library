#define PROBLEM "https://onlinejudge.u-aizu.ac.jp/courses/library/5/GRL/6/GRL_6_A"
#include <cstdio>

#include "../../cpp/include/graph/flow.hpp"

int main() {
  int n, m;
  if (std::scanf("%d %d", &n, &m) != 2) return 1;
  amentorimaru::MaxFlow<int> f(n);
  for (int i = 0; i < m; i++) {
    int u, v, c;
    if (std::scanf("%d %d %d", &u, &v, &c) != 3) return 1;
    f.add_edge(u, v, c);
  }
  std::printf("%d\n", f.flow(0, n - 1));
}
