#define PROBLEM "https://judge.yosupo.jp/problem/binomial_coefficient_prime_mod"
#include <algorithm>
#include <cstdio>

#include "../../cpp/include/math/combinatorics.hpp"
#include "../../cpp/include/math/modint.hpp"

using mint = amentorimaru::modint;

int main() {
  int t, m;
  if (std::scanf("%d %d", &t, &m) != 2) return 1;
  mint::set_mod(m);
  amentorimaru::Factorials<mint> f(std::min(10000000, m - 1));
  while (t--) {
    int n, k;
    if (std::scanf("%d %d", &n, &k) != 2) return 1;
    std::printf("%u\n", f.C(n, k).val());
  }
}
