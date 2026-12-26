#define PROBLEM "https://judge.yosupo.jp/problem/sum_of_floor_of_linear"
#include <cstdio>

#include "../../cpp/include/math/integer.hpp"

int main() {
  int t;
  if (std::scanf("%d", &t) != 1) return 1;
  while (t--) {
    long long n, m, a, b;
    if (std::scanf("%lld %lld %lld %lld", &n, &m, &a, &b) != 4) return 1;
    std::printf("%lld\n", amentorimaru::floor_sum(n, m, a, b));
  }
}
