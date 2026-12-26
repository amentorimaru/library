#define PROBLEM "https://judge.yosupo.jp/problem/persistent_unionfind"
#include <cstdio>

#include "../../cpp/include/graph/dsu_extra.hpp"

int main() {
  int n, q;
  if (std::scanf("%d %d", &n, &q) != 2) return 1;
  amentorimaru::PersistentDSU d(n);
  while (q--) {
    int t, k, u, v;
    if (std::scanf("%d %d %d %d", &t, &k, &u, &v) != 4) return 1;
    if (t == 0) {
      d.merge(k + 1, u, v);
    } else {
      std::printf("%d\n", d.same(k + 1, u, v) ? 1 : 0);
      d.merge(k + 1, u, u);
    }
  }
}
