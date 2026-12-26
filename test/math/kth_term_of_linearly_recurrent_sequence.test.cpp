#define PROBLEM "https://judge.yosupo.jp/problem/kth_term_of_linearly_recurrent_sequence"
#include <cstdio>
#include <vector>

#include "../../cpp/include/math/fps.hpp"
#include "../../cpp/include/math/modint.hpp"

static long long rd() { long long x; if (std::scanf("%lld", &x) != 1) x = 0; return x; }
template <typename V> static void pr(const V& v) { for (std::size_t i = 0; i < v.size(); i++) std::printf("%u%c", v[i].val(), i + 1 == v.size() ? '\n' : ' '); if (v.empty()) std::printf("\n"); }
using mint = amentorimaru::modint998244353;
static std::vector<mint> rdv(std::size_t n) { std::vector<mint> v(n); for (auto& x : v) x = rd(); return v; }

int main() {
  std::size_t d = static_cast<std::size_t>(rd());
  std::uint64_t k = static_cast<std::uint64_t>(rd());
  auto a = rdv(d), c = rdv(d);
  std::vector<mint> Q{1};
  for (auto x : c) Q.push_back(-x);
  auto P = amentorimaru::poly_mul(a, Q);
  P.resize(d);
  std::printf("%u\n", amentorimaru::bostan_mori(P, Q, k).val());
}
