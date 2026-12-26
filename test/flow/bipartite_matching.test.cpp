#define PROBLEM "https://judge.yosupo.jp/problem/bipartitematching"
#include <cstdio>

#include "../../cpp/include/graph/matching.hpp"

int main() {
  int l, r, m;
  if (std::scanf("%d %d %d", &l, &r, &m) != 3) return 1;
  amentorimaru::BipartiteMatching bm(l, r);
  for (int i = 0; i < m; i++) {
    int a, b;
    if (std::scanf("%d %d", &a, &b) != 2) return 1;
    bm.add_edge(a, b);
  }
  std::printf("%d\n", bm.solve());
  for (auto [a, b] : bm.pairs()) std::printf("%d %d\n", a, b);
}
