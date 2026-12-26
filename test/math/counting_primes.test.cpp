#define PROBLEM "https://judge.yosupo.jp/problem/counting_primes"
#include <cstdio>

#include "../../cpp/include/math/prime.hpp"

int main() {
  long long n;
  if (std::scanf("%lld", &n) != 1) return 1;
  std::printf("%lld\n", amentorimaru::prime_pi(n));
}
