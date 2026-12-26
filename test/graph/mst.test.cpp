#define PROBLEM "https://judge.yosupo.jp/problem/minimum_spanning_tree"
#include <cstdio>

#include "../../cpp/include/graph/mst.hpp"

int main() {
  int n, m;
  if (std::scanf("%d %d", &n, &m) != 2) return 1;
  amentorimaru::Graph<long long> g(n);
  g.read(m, false, true, false);
  auto f = amentorimaru::kruskal(n, g.edges);
  std::printf("%lld\n", f.cost);
  for (std::size_t i = 0; i < f.edges.size(); i++) std::printf("%d%c", f.edges[i], i + 1 == f.edges.size() ? '\n' : ' ');
}
