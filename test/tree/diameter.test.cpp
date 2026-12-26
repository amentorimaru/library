#define PROBLEM "https://judge.yosupo.jp/problem/tree_diameter"
#include <cstdio>

#include "../../cpp/include/tree/tree.hpp"

int main() {
  int n;
  if (std::scanf("%d", &n) != 1) return 1;
  amentorimaru::Graph<long long> g(n);
  g.read(n - 1, false, true, false);
  auto d = amentorimaru::diameter(g);
  std::printf("%lld %zu\n", d.length, d.path.size());
  for (std::size_t i = 0; i < d.path.size(); i++) std::printf("%d%c", d.path[i], i + 1 == d.path.size() ? '\n' : ' ');
}
