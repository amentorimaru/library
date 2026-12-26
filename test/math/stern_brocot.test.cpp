#define PROBLEM "https://judge.yosupo.jp/problem/stern_brocot_tree"
#include <cstdio>
#include <cstring>

#include "../../cpp/include/math/integer.hpp"

namespace sb = amentorimaru::stern_brocot;

int main() {
  int t;
  if (std::scanf("%d", &t) != 1) return 1;
  char op[32];
  while (t--) {
    if (std::scanf("%31s", op) != 1) return 1;
    if (!std::strcmp(op, "ENCODE_PATH")) {
      long long a, b;
      if (std::scanf("%lld %lld", &a, &b) != 2) return 1;
      auto p = sb::encode(a, b);
      std::printf("%zu", p.size());
      for (auto [c, k] : p) std::printf(" %c %lld", c, k);
      std::printf("\n");
    } else if (!std::strcmp(op, "DECODE_PATH")) {
      int k;
      if (std::scanf("%d", &k) != 1) return 1;
      sb::Path p;
      for (int i = 0; i < k; i++) {
        char c;
        long long n;
        if (std::scanf(" %c %lld", &c, &n) != 2) return 1;
        p.emplace_back(c, n);
      }
      auto [a, b] = sb::decode(p);
      std::printf("%lld %lld\n", a, b);
    } else if (!std::strcmp(op, "LCA")) {
      long long a, b, c, d;
      if (std::scanf("%lld %lld %lld %lld", &a, &b, &c, &d) != 4) return 1;
      auto [x, y] = sb::lca(a, b, c, d);
      std::printf("%lld %lld\n", x, y);
    } else if (!std::strcmp(op, "ANCESTOR")) {
      long long k, a, b;
      if (std::scanf("%lld %lld %lld", &k, &a, &b) != 3) return 1;
      auto r = sb::ancestor(k, a, b);
      if (r) std::printf("%lld %lld\n", r->first, r->second);
      else std::printf("-1\n");
    } else {
      long long a, b;
      if (std::scanf("%lld %lld", &a, &b) != 2) return 1;
      auto [p, q, r, s] = sb::range(a, b);
      std::printf("%lld %lld %lld %lld\n", p, q, r, s);
    }
  }
}
