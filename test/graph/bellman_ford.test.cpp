#define PROBLEM "https://onlinejudge.u-aizu.ac.jp/courses/library/5/GRL/1/GRL_1_B"
#include <cstdio>

#include "../../cpp/include/graph/shortest_path.hpp"

int main() {
  int n, m, r;
  if (std::scanf("%d %d %d", &n, &m, &r) != 3) return 1;
  amentorimaru::Graph<long long> g(n);
  g.read(m, true, true, false);
  auto bf = amentorimaru::bellman_ford(g, r);
  for (int v = 0; v < n; v++)
    if (bf.state[static_cast<std::size_t>(v)] == amentorimaru::BellmanFord<long long>::NEG_INF) {
      std::puts("NEGATIVE CYCLE");
      return 0;
    }
  for (int v = 0; v < n; v++) {
    if (bf.state[static_cast<std::size_t>(v)] == amentorimaru::BellmanFord<long long>::UNREACHABLE) {
      std::puts("INF");
    } else {
      std::printf("%lld\n", bf.dist[static_cast<std::size_t>(v)]);
    }
  }
}
