#define PROBLEM "https://judge.yosupo.jp/problem/enumerate_primes"
#include <cstdio>
#include <vector>

#include "../../cpp/include/math/prime.hpp"

int main() {
  int n, a, b;
  if (std::scanf("%d %d %d", &n, &a, &b) != 3) return 1;
  auto ps = amentorimaru::primes_up_to(n);
  std::vector<int> out;
  for (std::size_t i = static_cast<std::size_t>(b); i < ps.size(); i += static_cast<std::size_t>(a)) out.push_back(ps[i]);
  std::printf("%zu %zu\n", ps.size(), out.size());
  for (std::size_t i = 0; i < out.size(); i++) std::printf("%d%c", out[i], i + 1 == out.size() ? '\n' : ' ');
  if (out.empty()) std::printf("\n");
}
