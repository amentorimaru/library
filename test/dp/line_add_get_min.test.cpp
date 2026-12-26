#define PROBLEM "https://judge.yosupo.jp/problem/line_add_get_min"
#include <cstdio>

#include "../../cpp/include/dp/optimization.hpp"

int main() {
  int n, q;
  if (std::scanf("%d %d", &n, &q) != 2) return 1;
  amentorimaru::DynamicCHT<long long> h;
  amentorimaru::LiChaoTree<long long> lc(-1000000000, 1000000001);
  auto add = [&](long long a, long long b) { h.add(a, b), lc.add_line(a, b); };
  for (int i = 0; i < n; i++) {
    long long a, b;
    if (std::scanf("%lld %lld", &a, &b) != 2) return 1;
    add(a, b);
  }
  while (q--) {
    int t;
    if (std::scanf("%d", &t) != 1) return 1;
    if (t == 0) {
      long long a, b;
      if (std::scanf("%lld %lld", &a, &b) != 2) return 1;
      add(a, b);
    } else {
      long long p;
      if (std::scanf("%lld", &p) != 1) return 1;
      long long x = h.query(p);
      if (x != lc.query(p)) return 1;
      std::printf("%lld\n", x);
    }
  }
}
