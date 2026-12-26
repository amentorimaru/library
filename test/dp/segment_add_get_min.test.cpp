#define PROBLEM "https://judge.yosupo.jp/problem/segment_add_get_min"
#include <cstdio>
#include <limits>

#include "../../cpp/include/dp/optimization.hpp"

int main() {
  int n, q;
  if (std::scanf("%d %d", &n, &q) != 2) return 1;
  amentorimaru::LiChaoTree<long long> lc(-1000000000, 1000000001);
  for (int i = 0; i < n; i++) {
    long long l, r, a, b;
    if (std::scanf("%lld %lld %lld %lld", &l, &r, &a, &b) != 4) return 1;
    lc.add_segment(l, r, a, b);
  }
  while (q--) {
    int t;
    if (std::scanf("%d", &t) != 1) return 1;
    if (t == 0) {
      long long l, r, a, b;
      if (std::scanf("%lld %lld %lld %lld", &l, &r, &a, &b) != 4) return 1;
      lc.add_segment(l, r, a, b);
    } else {
      long long p;
      if (std::scanf("%lld", &p) != 1) return 1;
      long long x = lc.query(p);
      if (x == std::numeric_limits<long long>::max()) std::puts("INFINITY");
      else std::printf("%lld\n", x);
    }
  }
}
