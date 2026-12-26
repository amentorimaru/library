#define PROBLEM "https://judge.yosupo.jp/problem/convolution_mod_1000000007"
#include <cstdio>
#include <vector>

#include "../../cpp/include/math/convolution.hpp"
#include "../../cpp/include/math/modint.hpp"

static long long rd() { long long x; if (std::scanf("%lld", &x) != 1) x = 0; return x; }
template <typename V> static void pr(const V& v) { for (std::size_t i = 0; i < v.size(); i++) std::printf("%u%c", v[i].val(), i + 1 == v.size() ? '\n' : ' '); if (v.empty()) std::printf("\n"); }
using mint = amentorimaru::modint998244353;
static std::vector<mint> rdv(std::size_t n) { std::vector<mint> v(n); for (auto& x : v) x = rd(); return v; }

int main() {
  std::size_t n = static_cast<std::size_t>(rd()), m = static_cast<std::size_t>(rd());
  std::vector<long long> a(n), b(m);
  for (auto& x : a) x = rd();
  for (auto& x : b) x = rd();
  auto c = amentorimaru::convolution_mod(a, b, 1000000007);
  for (std::size_t i = 0; i < c.size(); i++) std::printf("%lld%c", c[i], i + 1 == c.size() ? '\n' : ' ');
}
