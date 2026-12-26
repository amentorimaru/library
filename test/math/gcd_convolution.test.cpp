#define PROBLEM "https://judge.yosupo.jp/problem/gcd_convolution"
#include <cstdio>
#include <vector>

#include "../../cpp/include/math/set_function.hpp"
#include "../../cpp/include/math/modint.hpp"

static long long rd() { long long x; if (std::scanf("%lld", &x) != 1) x = 0; return x; }
template <typename V> static void pr(const V& v) { for (std::size_t i = 0; i < v.size(); i++) std::printf("%u%c", v[i].val(), i + 1 == v.size() ? '\n' : ' '); if (v.empty()) std::printf("\n"); }
using mint = amentorimaru::modint998244353;
static std::vector<mint> rdv(std::size_t n) { std::vector<mint> v(n); for (auto& x : v) x = rd(); return v; }

int main() {
  std::size_t n = static_cast<std::size_t>(rd());
  std::vector<mint> a(n + 1), b(n + 1);
  for (std::size_t i = 1; i <= n; i++) a[i] = rd();
  for (std::size_t i = 1; i <= n; i++) b[i] = rd();
  auto c = amentorimaru::gcd_convolution(a, b);
  c.erase(c.begin());
  pr(c);
}
