#define PROBLEM "https://judge.yosupo.jp/problem/counting_spanning_tree_undirected"
#include <cstdio>

#include "../../cpp/include/graph/mst_extra.hpp"

int main() {
  int n, m;
  if (std::scanf("%d %d", &n, &m) != 2) return 1;
  std::vector<std::pair<int, int>> es;
  for (int i = 0; i < m; i++) {
    int u, v;
    if (std::scanf("%d %d", &u, &v) != 2) return 1;
    es.push_back({u, v});
  }
  std::printf("%lld\n", amentorimaru::count_spanning_trees(n, es, 998244353));
}
