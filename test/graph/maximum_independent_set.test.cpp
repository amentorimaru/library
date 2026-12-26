#define PROBLEM "https://judge.yosupo.jp/problem/maximum_independent_set"
#include <cstdio>

#include "../../cpp/include/graph/graph_search.hpp"

int main() {
  int n, m;
  if (std::scanf("%d %d", &n, &m) != 2) return 1;
  amentorimaru::Graph<int> g(n);
  for (int i = 0; i < m; i++) {
    int u, v;
    if (std::scanf("%d %d", &u, &v) != 2) return 1;
    g.add_undirected_edge(u, v);
  }
  auto s = amentorimaru::maximum_independent_set(g);
  std::printf("%zu\n", s.size());
  for (std::size_t i = 0; i < s.size(); i++) std::printf("%d%c", s[i], i + 1 == s.size() ? '\n' : ' ');
  if (s.empty()) std::printf("\n");
}
