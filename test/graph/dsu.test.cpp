#define PROBLEM "https://judge.yosupo.jp/problem/unionfind"
#include <cstdio>

#include "../../cpp/include/graph/dsu.hpp"

int main() {
  int n, q;
  if (std::scanf("%d %d", &n, &q) != 2) return 0;
  amentorimaru::DSU d(n);
  while (q--) {
    int t, u, v;
    if (std::scanf("%d %d %d", &t, &u, &v) != 3) return 1;
    if (t == 0) {
      d.merge(u, v);
    } else {
      std::printf("%d\n", d.same(u, v) ? 1 : 0);
    }
  }
}
