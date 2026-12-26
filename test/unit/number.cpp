// INT-03〜13・15、PRIME-01〜11、MOD-01〜16 の愚直比較
#undef NDEBUG
#include <algorithm>
#include <cassert>
#include <climits>
#include <cstdint>
#include <cstdio>
#include <map>
#include <numeric>
#include <random>
#include <set>
#include <vector>

#include "../../cpp/include/math/combinatorics.hpp"
#include "../../cpp/include/math/integer.hpp"
#include "../../cpp/include/math/modint.hpp"
#include "../../cpp/include/math/prime.hpp"

namespace A = amentorimaru;
using ll = long long;
using u64 = unsigned long long;
using mint = A::modint998244353;
static std::mt19937_64 mt(29);
static ll rnd(ll lo, ll hi) { return lo + ll(mt() % u64(hi - lo + 1)); }
static size_t z(ll x) { return static_cast<size_t>(x); }

static bool is_prime_naive(ll x) {
  if (x < 2) return false;
  for (ll d = 2; d * d <= x; d++)
    if (x % d == 0) return false;
  return true;
}

int main() {
  // INT-03〜06
  const u64 MX = ~0ULL;
  assert(A::sat_add(MX - 1, 5, MX) == MX && A::sat_add(3, 4, 10) == 7 && A::sat_add(6, 4, 10) == 10);
  assert(A::sat_mul(1ULL << 32, 1ULL << 32, MX) == MX && A::sat_mul(7, 6, 40) == 40 && A::sat_mul(0, MX, 5) == 0);
  for (u64 x : {0ULL, 1ULL, 3ULL, 4ULL, 15ULL, 16ULL, 17ULL, MX, MX - 1, 18446744065119617025ULL, 18446744065119617024ULL}) {
    u64 r = A::isqrt(x);
    assert((unsigned __int128)r * r <= x && (unsigned __int128)(r + 1) * (r + 1) > x);
  }
  for (int it = 0; it < 3000; it++) {
    u64 x = it < 1000 ? mt() : mt() >> rnd(0, 63);
    int k = int(rnd(1, 65));
    u64 r = A::iroot(x, k);
    auto pw = [&](u64 b) {
      unsigned __int128 p = 1;
      for (int i = 0; i < k; i++) {
        p *= b;
        if (p > x) break;  // 以降は x を超えたまま（b >= 1）か 0（b = 0）
      }
      return p;
    };
    assert(pw(r) <= x && pw(r + 1) > x);
    u64 a = rnd(0, 20), e = rnd(0, 70), cap = mt() % 1000000000000ULL + 1;
    unsigned __int128 p = 1;
    for (u64 i = 0; i < e && p < cap; i++) p *= a;
    assert(A::pow_capped(a, e, cap) == (p < cap ? u64(p) : cap));
  }
  // INT-07〜09
  for (int it = 0; it < 3000; it++) {
    ll a = rnd(0, 1000000), b = rnd(0, 1000000);
    auto [g, x, y] = A::ext_gcd(a, b);
    assert(g == std::gcd(a, b) && a * x + b * y == g);
    if (a > 0 && b > 0) {
      ll c = rnd(-3000000, 3000000);
      auto d = A::linear_diophantine(a, b, c);
      assert(bool(d) == (c % g == 0));
      if (d) {
        assert(0 <= d->x0 && d->x0 < d->dx && a * d->x0 + b * d->y0 == c);
        assert(a * (d->x0 + 3 * d->dx) + b * (d->y0 - 3 * d->dy) == c);
      }
    }
  }
  for (int it = 0; it < 2000; it++) {
    int k = int(rnd(0, 3));
    std::vector<ll> r(z(k)), m(z(k));
    for (int i = 0; i < k; i++) m[z(i)] = rnd(1, 12), r[z(i)] = rnd(-30, 30);
    ll L = 1;
    for (ll x : m) L = std::lcm(L, x);
    ll sol = -1;
    for (ll x = 0; x < L && sol < 0; x++) {
      bool ok = true;
      for (int i = 0; i < k; i++) ok &= A::safe_mod(x - r[z(i)], m[z(i)]) == 0;
      if (ok) sol = x;
    }
    auto c = A::crt(r, m);
    assert(bool(c) == (sol >= 0));
    if (c) assert(c->first == sol && c->second == L);
  }
  {
    auto c = A::crt({1000000006LL, 998244352LL}, {1000000007LL, 998244353LL});
    assert(c && c->first == 1000000007LL * 998244353LL - 1);
  }
  // INT-10・11・12
  for (int it = 0; it < 3000; it++) {
    ll n = rnd(0, 40), m = rnd(1, 20), a = rnd(-30, 30), b = rnd(-30, 30);
    ll e = 0;
    for (ll i = 0; i < n; i++) e += A::floor_div(a * i + b, m);
    assert(A::floor_sum(n, m, a, b) == e);
  }
  for (ll n = 1; n <= 300; n++) {
    ll prev_r = 0;
    for (auto q : A::quotient_ranges(n)) {
      assert(q.l == prev_r + 1 && q.l <= q.r);
      for (ll i = q.l; i <= q.r; i++) assert(n / i == q.q);
      prev_r = q.r;
    }
    assert(prev_r == n);
  }
  for (int it = 0; it < 1000; it++) {
    u64 x = mt() >> rnd(0, 63);
    int base = int(rnd(2, 36));
    auto d = A::to_base(x, base);
    assert(A::from_base(d, base) == x && (d.size() == 1 || d[0] != 0));
  }
  assert((A::to_base(0, 2) == std::vector<int>{0}) && (A::to_base(6, 2) == std::vector<int>{1, 1, 0}));
  // INT-13
  {
    A::Rational a(6, -4), b(1, 3);
    assert(a.num == -3 && a.den == 2 && a + b == A::Rational(-7, 6) && a * b == A::Rational(-1, 2) && a / b == A::Rational(-9, 2));
    assert(a < b && A::Rational(0, 5) == A::Rational(0) && A::Rational(2, 4) == A::Rational(1, 2));
    assert(A::Rational(1000000000000LL, 3) > A::Rational(999999999999LL, 3));
  }
  // INT-15：decode(encode) と木の性質
  for (ll p = 1; p <= 40; p++)
    for (ll q = 1; q <= 40; q++) {
      if (std::gcd(p, q) != 1) continue;
      auto path = A::stern_brocot::encode(p, q);
      assert(A::stern_brocot::decode(path) == std::make_pair(p, q));
      auto [a, b, c, d] = A::stern_brocot::range(p, q);
      // 部分木の区間は (a/b, c/d) で p/q を含む
      assert(a * q < p * b && (d == 0 || p * d < c * q));
      ll depth = 0;
      for (auto [ch, k] : path) depth += k;
      assert(A::stern_brocot::ancestor(depth, p, q) == std::make_pair(p, q) && !A::stern_brocot::ancestor(depth + 1, p, q));
      assert(A::stern_brocot::ancestor(0, p, q) == std::make_pair(1LL, 1LL));
      assert(A::stern_brocot::lca(p, q, p, q) == std::make_pair(p, q));
    }
  assert(A::stern_brocot::lca(1, 3, 2, 5) == std::make_pair(1LL, 3LL));  // 2/5 は 1/3 の右の子
  assert(A::stern_brocot::lca(1, 4, 2, 5) == std::make_pair(1LL, 3LL));
  assert(A::stern_brocot::lca(3, 2, 5, 3) == std::make_pair(3LL, 2LL));

  // PRIME
  {
    const int N = 3000;
    auto ps = A::primes_up_to(N);
    std::vector<int> ex;
    for (int x = 0; x <= N; x++)
      if (is_prime_naive(x)) ex.push_back(x);
    assert(ps == ex && A::primes_up_to(1).empty() && (A::primes_up_to(2) == std::vector<int>{2}));
    A::LinearSieve sv(N);
    assert(sv.primes == ex);
    A::PrimeCounter pc(N);
    auto [dc, ds] = A::divisor_tables(N);
    for (int x = 1; x <= N; x++) {
      auto f = sv.factorize(x);
      auto g = A::factorize(u64(x));
      assert(f.size() == g.size());
      ll prod = 1, phi = x;
      int mu = 1;
      for (size_t i = 0; i < f.size(); i++) {
        assert(u64(f[i].first) == g[i].first && f[i].second == g[i].second && is_prime_naive(f[i].first));
        for (int e = 0; e < f[i].second; e++) prod *= f[i].first;
        phi = phi / f[i].first * (f[i].first - 1);
        mu = f[i].second > 1 ? 0 : -mu;
      }
      assert(prod == x && sv.spf[z(x)] == (x == 1 ? 0 : f[0].first) && sv.phi[z(x)] == phi && sv.mu[z(x)] == mu);
      auto dv = A::divisors(u64(x));
      std::vector<u64> ed;
      ll sum = 0;
      for (int d = 1; d <= x; d++)
        if (x % d == 0) ed.push_back(u64(d)), sum += d;
      assert(dv == ed && dc[z(x)] == int(ed.size()) && ds[z(x)] == sum);
      assert(pc(x) == int(std::upper_bound(ex.begin(), ex.end(), x) - ex.begin()));
      assert(A::prime_pi(x) == pc(x));
      for (ll Nn : {0LL, 1LL, 7LL, 100LL}) {
        ll e = 0;
        for (ll y = 1; y <= Nn; y++) e += std::gcd(ll(x), y) == 1;
        if (x <= 300) assert(A::coprime_count(u64(x), Nn) == e);
      }
    }
    assert(A::prime_pi(100000000) == 5761455 && A::prime_pi(10000000000LL) == 455052511);
    // PRIME-10：φ の和、約数和の和
    ll sphi = 0, ssig = 0;
    for (int x = 1; x <= N; x++) sphi += sv.phi[z(x)], ssig += ds[z(x)];
    assert(A::multiplicative_sum<ll>(N, [](ll p, int, ll pe) { return pe / p * (p - 1); }) == sphi);
    assert(A::multiplicative_sum<ll>(N, [](ll p, int, ll pe) { return (pe * p - 1) / (p - 1); }) == ssig);
  }
  for (int it = 0; it < 200; it++) {
    ll L = rnd(0, 1000000000000LL), R = L + rnd(0, 2000);
    auto seg = A::segment_sieve(L, R);
    std::vector<ll> e;
    for (ll x = L; x <= R; x++)
      if (is_prime_naive(x)) e.push_back(x);
    assert(seg == e);
  }
  assert((A::segment_sieve(0, 10) == std::vector<ll>{2, 3, 5, 7}));
  {
    auto f = A::factorize(1000000007ULL * 998244353ULL);
    assert(f.size() == 2 && f[0].first == 998244353ULL);
    assert(A::factorize(1).empty() && A::divisors(1) == std::vector<u64>{1});
  }

  // MOD-01・02
  for (int it = 0; it < 3000; it++) {
    ll a = rnd(-2000000000000LL, 2000000000000LL), b = rnd(1, 2000000000000LL);
    const ll M = 998244353;
    mint x(a), y(b);
    assert(ll(x.val()) == A::safe_mod(a, M));
    assert(ll((x + y).val()) == A::safe_mod(a + b, M) && ll((x - y).val()) == A::safe_mod(a - b, M));
    assert(ll((x * y).val()) == ll((__int128)A::safe_mod(a, M) * A::safe_mod(b, M) % M));
    if (y.val()) assert((x / y) * y == x && y * y.inv() == mint(1));
    assert(x.pow(M - 1) == (x.val() ? mint(1) : mint(0)) && (-x) + x == mint(0));
  }
  A::modint::set_mod(12);  // 合成数の法
  assert(A::modint(5).inv() == A::modint(5) && A::modint(7) * A::modint(-1) == A::modint(5) && A::modint::mod() == 12);
  assert(A::modint(3).pow(0) == A::modint(1));
  A::DynamicModInt<7>::set_mod(1);
  assert(A::DynamicModInt<7>(5).val() == 0 && A::DynamicModInt<7>(5).pow(0).val() == 0);
  // MOD-03〜05
  {
    std::vector<mint> v;
    for (int i = 1; i <= 100; i++) v.push_back(mint(i * 37 + 1));
    auto inv = A::batch_inverse(v);
    for (size_t i = 0; i < v.size(); i++) assert(inv[i] * v[i] == mint(1));
    A::Factorials<mint> f(1000);
    std::vector<std::vector<mint>> C(61, std::vector<mint>(61, mint(0)));
    for (int n = 0; n <= 60; n++) {
      C[z(n)][0] = 1;
      for (int k = 1; k <= n; k++) C[z(n)][z(k)] = C[z(n - 1)][z(k - 1)] + (k < n ? C[z(n - 1)][z(k)] : mint(0));
    }
    for (int n = 0; n <= 60; n++)
      for (int k = -2; k <= 62; k++) {
        mint e = (k < 0 || k > n) ? mint(0) : C[z(n)][z(k)];
        assert(f.C(n, k) == e);
        if (0 <= k && k <= n) assert(f.P(n, k) == e * f.fact(k));
      }
    assert(f.H(3, 2) == mint(6) && f.H(0, 0) == mint(1) && f.H(0, 3) == mint(0));
    assert(f.multinomial({2, 1, 1}) == mint(12) && f.inv(7) * mint(7) == mint(1));
    assert(f.C(5, 2) == mint(10));
    // MOD-06・07・08
    for (int it = 0; it < 200; it++) {
      ll n = rnd(0, 60), k = rnd(-1, 61);
      assert(A::binom_large_n<mint>(n, k) == ((k < 0 || k > n) ? mint(0) : C[z(n)][z(k)]));
    }
    assert(A::binom_large_n<mint>(1000000000000LL, 3) == mint(1000000000000LL) * mint(999999999999LL) * mint(999999999998LL) / mint(6));
    A::Lucas lc(7);
    for (int n = 0; n <= 60; n++)
      for (int k = 0; k <= n; k++) {
        ll e = 1;  // C(n,k) を正確に（60 までは 64 bit で足りない場合があるので 128 bit で）
        unsigned __int128 c = 1;
        for (int i = 0; i < k; i++) c = c * u64(n - i) / u64(i + 1);
        e = ll(c % 7);
        assert(lc(n, k) == e);
        assert(A::binom_table_mod(n, k, 12) == ll(c % 12));
      }
    assert(A::Lucas(5)(5, 2) == 0 && A::binom_table_mod(5, 2, 7) == 3);
  }
  // MOD-09〜13：既知の数列
  {
    auto cat = A::catalan<mint>(10);
    const int ce[] = {1, 1, 2, 5, 14, 42, 132, 429, 1430, 4862, 16796};
    auto der = A::derangements<mint>(8);
    const int de[] = {1, 0, 1, 2, 9, 44, 265, 1854, 14833};
    auto bl = A::bell<mint>(8);
    const int be[] = {1, 1, 2, 5, 15, 52, 203, 877, 4140};
    auto pt = A::partitions<mint>(10);
    const int pe[] = {1, 1, 2, 3, 5, 7, 11, 15, 22, 30, 42};
    for (int i = 0; i <= 10; i++) assert(cat[z(i)] == mint(ce[i]) && pt[z(i)] == mint(pe[i]));
    for (int i = 0; i <= 8; i++) assert(der[z(i)] == mint(de[i]) && bl[z(i)] == mint(be[i]));
    auto s1 = A::stirling1<mint>(6, 6), s2 = A::stirling2<mint>(6, 6);
    assert(s1[5][2] == mint(50) && s1[6][3] == mint(225) && s2[5][2] == mint(15) && s2[6][3] == mint(90));
    assert(s1[0][0] == mint(1) && s2[3][0] == mint(0));
  }
  // MOD-14
  for (int k = 0; k <= 6; k++)
    for (ll N : {0LL, 1LL, 5LL, 13LL, 100LL}) {
      mint e = 0;
      for (ll i = 1; i <= N; i++) e += mint(i).pow(u64(k));
      assert(A::power_sum<mint>(N, k) == e);
    }
  assert(A::power_sum<mint>(1000000000000LL, 1) == mint(1000000000000LL) * mint(1000000000001LL) / mint(2));
  // MOD-15：1..100 で 2, 3, 5 のどれかで割り切れる数 = 74
  {
    const ll ps[] = {2, 3, 5};
    ll c = A::inclusion_exclusion<ll>(3, [&](u64 mask) {
      ll d = 1;
      for (int i = 0; i < 3; i++)
        if (mask >> i & 1) d *= ps[i];
      return 100 / d;
    });
    assert(c == 74);
  }
  // MOD-16：4 個のビーズの 2 色ネックレス（回転のみ）= 6
  {
    std::vector<ll> fixed;
    for (int r = 0; r < 4; r++) fixed.push_back(1LL << std::gcd(r, 4));
    assert(A::burnside(fixed) == 6);
    std::vector<mint> fm;
    for (ll x : fixed) fm.push_back(mint(x));
    assert(A::burnside(fm) == mint(6));
  }
  {  // MOD-14：小さい法と巨大な指数（NEXT.md 第2回 6）。指数に比例するメモリは確保しない
    using m5 = A::StaticModInt<5>;
    assert(A::power_sum<m5>(6, INT_MAX).val() == 1);
    auto direct = [](long long N, long long k, unsigned p) {
      unsigned long long s = 0;
      for (long long i = 1; i <= N; i++) {
        unsigned long long b = static_cast<unsigned long long>(i) % p, e = static_cast<unsigned long long>(k), t = 1 % p;
        for (; e; e >>= 1, b = b * b % p)
          if (e & 1) t = t * b % p;
        s = (s + t) % p;
      }
      return static_cast<unsigned>(s);
    };
    // 法 5 の分岐境界：k = 2（補間、5 > k + 2）、k = 3（周期、5 = k + 2）、k = 4、N = 0
    for (int k : {2, 3, 4, INT_MAX - 1, INT_MAX})
      for (long long N : {0LL, 1LL, 4LL, 5LL, 6LL, 23LL, 100LL}) assert(A::power_sum<m5>(N, k).val() == direct(N, k, 5));
    for (int k = 0; k <= 6; k++)
      for (long long N = 0; N <= 20; N++) assert(A::power_sum<mint>(N, k).val() == direct(N, k, 998244353));
  }
  std::puts("number: ok");
}
