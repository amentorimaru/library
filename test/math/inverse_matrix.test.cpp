#define PROBLEM "https://judge.yosupo.jp/problem/inverse_matrix"
#include <cstdio>
#include <vector>

#include "../../cpp/include/math/matrix.hpp"
#include "../../cpp/include/math/modint.hpp"

static long long rd() { long long x; if (std::scanf("%lld", &x) != 1) x = 0; return x; }
template <typename V> static void pr(const V& v) { for (std::size_t i = 0; i < v.size(); i++) std::printf("%u%c", v[i].val(), i + 1 == v.size() ? '\n' : ' '); if (v.empty()) std::printf("\n"); }
using mint = amentorimaru::modint998244353;
static std::vector<mint> rdv(std::size_t n) { std::vector<mint> v(n); for (auto& x : v) x = rd(); return v; }

int main() {
  std::size_t n = static_cast<std::size_t>(rd());
  amentorimaru::Matrix<mint> a(n, n);
  for (std::size_t i = 0; i < n; i++)
    for (std::size_t j = 0; j < n; j++) a[i][j] = rd();
  auto b = amentorimaru::inverse(a);
  if (!b) {
    std::puts("-1");
    return 0;
  }
  for (std::size_t i = 0; i < n; i++) pr((*b)[i]);
}
