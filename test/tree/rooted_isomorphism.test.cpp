#define PROBLEM "https://judge.yosupo.jp/problem/rooted_tree_isomorphism_classification"
#include <cstdio>

#include "../../cpp/include/tree/tree_extra.hpp"

int main() {
  int n;
  if (std::scanf("%d", &n) != 1) return 1;
  amentorimaru::Graph<int> g(n);
  for (int i = 1; i < n; i++) {
    int p;
    if (std::scanf("%d", &p) != 1) return 1;
    g.add_undirected_edge(p, i);
  }
  amentorimaru::TreeIsomorphism d;
  auto ids = d.ids(amentorimaru::RootedTree<int>(g, 0));
  std::printf("%d\n", d.count());
  for (int i = 0; i < n; i++) std::printf("%d%c", ids[static_cast<std::size_t>(i)], i + 1 == n ? '\n' : ' ');
}
