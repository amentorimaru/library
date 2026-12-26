#define PROBLEM "https://judge.yosupo.jp/problem/enumerate_triangles"
#include <cstdio>
#include <vector>

#include "../../cpp/include/graph/graph_search.hpp"

int main() {
  int n, m;
  if (std::scanf("%d %d", &n, &m) != 2) return 1;
  std::vector<long long> x(static_cast<std::size_t>(n));
  for (auto& v : x) if (std::scanf("%lld", &v) != 1) return 1;
  amentorimaru::Graph<int> g(n);
  for (int i = 0; i < m; i++) {
    int u, v;
    if (std::scanf("%d %d", &u, &v) != 2) return 1;
    g.add_undirected_edge(u, v);
  }
  const long long MOD = 998244353;
  long long s = 0;
  amentorimaru::for_each_triangle(g, [&](int a, int b, int c) {
    s = (s + x[static_cast<std::size_t>(a)] * x[static_cast<std::size_t>(b)] % MOD * x[static_cast<std::size_t>(c)]) % MOD;
  });
  std::printf("%lld\n", s);
}
