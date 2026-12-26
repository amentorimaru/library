#define PROBLEM "https://judge.yosupo.jp/problem/division_of_polynomials"
#include <cstdio>
#include <vector>

#include "../../cpp/include/math/fps.hpp"
#include "../../cpp/include/math/modint.hpp"

static long long rd() { long long x; if (std::scanf("%lld", &x) != 1) x = 0; return x; }
template <typename V> static void pr(const V& v) { for (std::size_t i = 0; i < v.size(); i++) std::printf("%u%c", v[i].val(), i + 1 == v.size() ? '\n' : ' '); if (v.empty()) std::printf("\n"); }
using mint = amentorimaru::modint998244353;
static std::vector<mint> rdv(std::size_t n) { std::vector<mint> v(n); for (auto& x : v) x = rd(); return v; }

int main() {
  std::size_t n = static_cast<std::size_t>(rd()), m = static_cast<std::size_t>(rd());
  auto f = rdv(n), g = rdv(m);
  auto [q, r] = amentorimaru::poly_divmod(f, g);
  std::printf("%zu %zu\n", q.size(), r.size());
  pr(q);
  pr(r);
}
