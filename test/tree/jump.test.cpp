#define PROBLEM "https://judge.yosupo.jp/problem/jump_on_tree"
#include <cstdio>

#include "../../cpp/include/tree/tree.hpp"

int main() {
  int n, q;
  if (std::scanf("%d %d", &n, &q) != 2) return 1;
  amentorimaru::Graph<long long> g(n);
  g.read(n - 1, false, false, false);
  amentorimaru::RootedTree<long long> t(g, 0);
  while (q--) {
    int s, u, k;
    if (std::scanf("%d %d %d", &s, &u, &k) != 3) return 1;
    std::printf("%d\n", t.jump(s, u, k));
  }
}
