// INT-16〜24・INT-01・02・07〜09（math/euclid.hpp・euclid_bigint.hpp）の検査本体。
// euclid.cpp（assert 有効）と euclid_ndebug.cpp（NDEBUG）の両方から読み、同じ期待値を EC_CHECK で照合する
#pragma once
#include <climits>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <optional>
#include <random>
#include <string>
#include <type_traits>
#include <vector>

#include "../../cpp/include/math/euclid_bigint.hpp"

#define EC_CHECK(c)                                                         \
  do {                                                                      \
    if (!(c)) {                                                             \
      std::fprintf(stderr, "%s:%d: EC_CHECK(%s)\n", __FILE__, __LINE__, #c); \
      std::abort();                                                         \
    }                                                                       \
  } while (0)

namespace euclid_suite {
namespace E = amentorimaru::euclid;
using amentorimaru::BigInt;
using i128 = __int128;
using u128 = unsigned __int128;
using ll = long long;
using ull = unsigned long long;

inline std::mt19937_64 mt(20261227);
inline ll rl(ll lo, ll hi) { return lo + static_cast<ll>(mt() % static_cast<ull>(hi - lo + 1)); }
inline u128 ref_gcd(u128 a, u128 b) {
  while (b) {
    u128 r = a % b;
    a = b, b = r;
  }
  return a;
}
inline u128 uabs128(i128 x) { return x < 0 ? u128(0) - static_cast<u128>(x) : static_cast<u128>(x); }
template <typename X>
BigInt B(const X& x) {
  return BigInt(x);
}
// g は a と b の公約数で、ax + by = g なら g = gcd(a, b)（g ≥ 0）
inline bool is_bezout(const BigInt& a, const BigInt& b, const BigInt& g, const BigInt& x, const BigInt& y) {
  if (g.sign() < 0 || a * x + b * y != g) return false;
  if (g.is_zero()) return a.is_zero() && b.is_zero();
  return (a % g).is_zero() && (b % g).is_zero();
}
// 床除算（参照用、小さい値）
inline ll fl(ll a, ll b) {
  ll q = a / b;
  return (a % b != 0 && ((a < 0) != (b < 0))) ? q - 1 : q;
}

inline void types() {
  static_assert(std::is_same_v<decltype(E::gcd(1, 2)), ull>);
  static_assert(std::is_same_v<decltype(E::gcd(1u, 2u)), ull>);
  static_assert(std::is_same_v<decltype(E::gcd(1u, 2ULL)), ull>);
  static_assert(std::is_same_v<decltype(E::gcd(1, 2ULL)), u128>);  // 符号付きと 64 bit 符号なし → __int128
  static_assert(std::is_same_v<decltype(E::gcd(i128(1), 2)), u128>);
  static_assert(std::is_same_v<decltype(E::gcd(u128(1), 2u)), u128>);
  static_assert(std::is_same_v<decltype(E::gcd(B(1), 2)), BigInt>);
  static_assert(std::is_same_v<decltype(E::gcd<BigInt>(1, 2)), BigInt>);
  static_assert(std::is_same_v<decltype(E::gcd<ll>(1u, 2ULL)), ull>);
  static_assert(std::is_same_v<decltype(E::lcm(short(1), char(2))), ull>);
  static_assert(std::is_same_v<decltype(E::checked_lcm(1, 2)), std::optional<ull>>);
  static_assert(std::is_same_v<decltype(E::ext_gcd(1, 2)), E::ExtGcd<ll>>);
  static_assert(std::is_same_v<decltype(E::ext_gcd(1, 2).x), ll>);
  static_assert(std::is_same_v<decltype(E::ext_gcd(1ULL, 2ULL).x), i128>);
  static_assert(std::is_same_v<decltype(E::ext_gcd(1ULL, 2ULL).g), ull>);
  static_assert(std::is_same_v<decltype(E::ext_gcd<BigInt>(u128(1), 2u).x), BigInt>);
  static_assert(std::is_same_v<decltype(E::divmod(1, 2LL)), E::QuotRem<ll>>);
  static_assert(std::is_same_v<decltype(E::divmod(1ULL, 2u)), E::QuotRem<ull>>);
  static_assert(std::is_same_v<decltype(E::floor_div(-7, 2ULL)), i128>);
  static_assert(std::is_same_v<decltype(E::safe_mod(-7, 3)), ll>);
  static_assert(std::is_same_v<decltype(E::inv_mod(3, 10)), std::optional<ll>>);
  static_assert(std::is_same_v<decltype(E::inv_mod(3)), std::optional<ll>>);
  static_assert(std::is_same_v<decltype(E::pow_mod(3, 5)), ll>);
  static_assert(std::is_same_v<decltype(E::pow_mod(3ULL, 5, 7ULL)), ull>);
  static_assert(std::is_same_v<decltype(E::count_congruent(-7, 7, 0, 3)), ll>);
  static_assert(std::is_same_v<decltype(E::count_diophantine(3, 5, 30, 0, 10, 0, 10)), ll>);
  static_assert(std::is_same_v<decltype(E::linear_congruence(6, 8, 14)), std::optional<E::Congruence<ll>>>);
  static_assert(std::is_same_v<decltype(E::crt({2, 5}, {6, 9})), std::optional<std::pair<ll, ll>>>);
  static_assert(std::is_same_v<decltype(E::crt<BigInt>({2, 5}, {6, 9})), std::optional<std::pair<BigInt, BigInt>>>);
  static_assert(std::is_same_v<decltype(E::gcd_all({12, 18})), ull>);
  static_assert(std::is_same_v<decltype(E::gcd_except_each(std::vector<int>{1})), std::vector<ull>>);
  static_assert(std::is_same_v<decltype(E::linear_diophantine(3, 5, 30)), std::optional<E::LinearSolution<ll>>>);
}

inline void examples() {
  EC_CHECK(E::gcd(-24, 36) == 12 && E::lcm(12, 18) == 36 && E::coprime(-8, 15) && !E::coprime(0, 0) && E::coprime(1, 0));
  {
    auto [d, x, y] = E::ext_gcd(30, 18);
    EC_CHECK(d == 6 && 30 * x + 18 * y == 6);
  }
  EC_CHECK(!E::checked_lcm(12, 18, 35) && E::checked_lcm(12, 18, 36) == 36ULL && E::checked_lcm(12, 18) == 36ULL);
  EC_CHECK(E::ext_gcd(0, 0) == (E::ExtGcd<ll>{0, 0, 0}));
  BigInt n("1000000000000000000000000000000");
  EC_CHECK(E::gcd(n, 96) == B(32) && E::lcm(n, 96) == B("3000000000000000000000000000000"));
  EC_CHECK(E::lcm<BigInt>(4000000000LL, 4000000001LL) == B("16000000004000000000"));
  {
    auto [h, u, v] = E::ext_gcd(n, 96);
    EC_CHECK(h == B(32) && n * u + B(96) * v == h);
  }
  EC_CHECK(E::divmod(-7, 3) == (E::QuotRem<ll>{-2, -1}) && E::divmod_euclid(-7, 3) == (E::QuotRem<ll>{-3, 2}));
  EC_CHECK(E::divmod_euclid(-7, -3) == (E::QuotRem<ll>{3, 2}) && E::floor_div(-7, -3) == 2 && E::ceil_div(-7, -3) == 3);
  EC_CHECK(E::safe_mod(-1, 5) == 4 && E::floor_div(-7, 2) == -4 && E::ceil_div(-7, 2) == -3);
  EC_CHECK(E::gcd_all({12, 18, 24}) == 6 && E::lcm_all({4, 6}) == 12 && E::gcd_all(std::vector<int>{}) == 0);
  EC_CHECK(E::lcm_all(std::vector<int>{}) == 1);
  EC_CHECK((E::gcd_except_each({12, 18, 24}) == std::vector<ull>{6, 12, 6}) && (E::gcd_except_each({5}) == std::vector<ull>{0}));
  EC_CHECK(E::gcd_except_each(std::vector<int>{}).empty());
  EC_CHECK(E::inv_mod(3, 10) == 7 && !E::inv_mod(6, 10) && E::inv_mod(5, 1) == 0 && E::inv_mod(2) == 499122177);
  EC_CHECK(E::linear_congruence(6, 8, 14) == (E::Congruence<ll>{6, 7}) && !E::linear_congruence(6, 7, 14));
  EC_CHECK(E::linear_congruence(0, 0, 5) == (E::Congruence<ll>{0, 1}) && !E::linear_congruence(0, 3, 5));
  EC_CHECK(E::count_congruent(-7, 7, 0, 3) == 5 && E::count_congruent(5, 4, 0, 1) == 0);
  EC_CHECK(E::count_diophantine(3, 5, 30, 0, 10, 0, 10) == 3);
  EC_CHECK(E::pow_mod(-2, 5, 13) == 7 && E::pow_mod(0, 0, 7) == 1 && E::pow_mod(0, 0, 1) == 0 && E::pow_mod(3, 0) == 1);
  EC_CHECK(E::pow_mod(2, 23) == 8388608 && E::pow_mod(3, 998244352) == 1);
  EC_CHECK(E::linear_diophantine(3, 5, 30) == (E::LinearSolution<ll>{0, 6, 5, 3}) && !E::linear_diophantine(2, 4, 5));
  EC_CHECK(E::crt({2, 5}, {6, 9}) == std::make_pair(14LL, 18LL) && !E::crt({1, 2}, {4, 6}));
  EC_CHECK(E::crt(std::vector<ll>{}, std::vector<ll>{}) == std::make_pair(0LL, 1LL));
}

// −40〜40 の全組
inline void small_all() {
  for (ll a = -40; a <= 40; a++)
    for (ll b = -40; b <= 40; b++) {
      const ull g = E::gcd(a, b);
      EC_CHECK(g == static_cast<ull>(ref_gcd(uabs128(a), uabs128(b))));
      EC_CHECK(E::coprime(a, b) == (g == 1));
      const ull l = E::lcm(a, b);
      EC_CHECK(l == (a == 0 || b == 0 ? 0 : static_cast<ull>(uabs128(a) / g * uabs128(b))));
      EC_CHECK(E::checked_lcm(a, b, l) == l && (l == 0 || !E::checked_lcm(a, b, l - 1)));
      auto e = E::ext_gcd(a, b);
      EC_CHECK(e.g == g && a * e.x + b * e.y == static_cast<ll>(g));
      if (a == 0 && b == 0) EC_CHECK(e.x == 0 && e.y == 0);
      EC_CHECK(E::ext_gcd<BigInt>(a, b).g == B(g));
      if (b != 0) {
        auto [q, r] = E::divmod(a, b);
        EC_CHECK(a == b * q + r && (r == 0 || (r < 0) == (a < 0)) && (r < 0 ? -r : r) < (b < 0 ? -b : b));
        auto [qe, re] = E::divmod_euclid(a, b);
        EC_CHECK(a == b * qe + re && 0 <= re && re < (b < 0 ? -b : b));
        EC_CHECK(E::floor_div(a, b) == fl(a, b) && E::ceil_div(a, b) == -fl(-a, b));
        auto [bq, br] = E::divmod(B(a), B(b));
        EC_CHECK(bq == B(q) && br == B(r));
        EC_CHECK(E::divmod_euclid(B(a), b) == (E::QuotRem<BigInt>{B(qe), B(re)}));
        EC_CHECK(E::floor_div(B(a), b) == B(fl(a, b)) && E::ceil_div(a, B(b)) == B(-fl(-a, b)));
        if (b > 0) EC_CHECK(E::safe_mod(a, b) == re && E::safe_mod(B(a), b) == B(re));
      }
    }
}

// 各型の最小・最大付近
template <typename T>
std::vector<T> edges() {
  std::vector<T> v;
  if constexpr (std::is_same_v<T, ll>) v = {LLONG_MIN, LLONG_MIN + 1, LLONG_MIN / 2, -3, -2, -1, 0, 1, 2, 3, 6, 1LL << 32, LLONG_MAX / 2, LLONG_MAX - 1, LLONG_MAX};
  else if constexpr (std::is_same_v<T, ull>) v = {0, 1, 2, 3, 6, 1ULL << 63, (1ULL << 63) + 1, ULLONG_MAX - 1, ULLONG_MAX};
  else if constexpr (std::is_same_v<T, i128>) {
    const i128 mx = static_cast<i128>(~u128(0) >> 1), mn = -mx - 1;
    v = {mn, mn + 1, mn / 2, -6, -1, 0, 1, 2, 6, static_cast<i128>(1) << 64, mx / 3, mx - 1, mx};
  } else {
    v = {0, 1, 2, 6, u128(1) << 64, u128(1) << 127, ~u128(0) - 1, ~u128(0)};
  }
  return v;
}
template <typename T>
void extremes() {
  const auto vs = edges<T>();
  for (T a : vs)
    for (T b : vs) {
      const u128 ua = std::is_signed_v<T> || std::is_same_v<T, i128> ? uabs128(static_cast<i128>(a)) : static_cast<u128>(a);
      const u128 ub = std::is_signed_v<T> || std::is_same_v<T, i128> ? uabs128(static_cast<i128>(b)) : static_cast<u128>(b);
      auto g = E::gcd(a, b);
      EC_CHECK(static_cast<u128>(g) == ref_gcd(ua, ub));
      EC_CHECK(E::gcd(B(a), B(b)) == B(g));
      // lcm は収まる場合だけ（検査版は収まらなければ nullopt）
      auto cl = E::checked_lcm(a, b);
      BigInt bl = E::lcm(B(a), B(b));
      if (cl) EC_CHECK(B(*cl) == bl);
      else EC_CHECK(bl > B(~decltype(g)(0)));
      EC_CHECK(E::checked_lcm(B(a), B(b)) == bl);
      if constexpr (!std::is_same_v<T, u128>) {
        auto [eg, x, y] = E::ext_gcd(a, b);
        EC_CHECK(is_bezout(B(a), B(b), B(eg), B(x), B(y)));
      }
      auto [bg, bx, by] = E::ext_gcd<BigInt>(a, b);
      EC_CHECK(is_bezout(B(a), B(b), bg, bx, by) && bg == B(g));
      if (b != 0) {
        bool bad = false;
        if constexpr (std::is_same_v<T, ll> || std::is_same_v<T, i128>) bad = b == T(-1) && a == vs.front();
        if (!bad) {
          auto [q, r] = E::divmod(a, b);
          auto [qb, rb] = E::divmod(B(a), B(b));
          EC_CHECK(B(q) == qb && B(r) == rb);
          auto [qe, re] = E::divmod_euclid(B(a), B(b));
          EC_CHECK(B(a) == B(b) * qe + re && re.sign() >= 0 && re < B(b).abs());
          if (qe >= B(edges<T>().front()) && qe <= B(edges<T>().back())) {
            auto [q2, r2] = E::divmod_euclid(a, b);
            EC_CHECK(B(q2) == qe && B(r2) == re);
          }
          if constexpr (std::is_same_v<T, ll>) {
            auto fq = E::floor_div(B(a), B(b));
            if (fq >= B(LLONG_MIN) && fq <= B(LLONG_MAX)) EC_CHECK(B(E::floor_div(a, b)) == fq);
          }
        }
      }
    }
}

// 小さい法と閉区間の全探索
inline void small_mod_brute() {
  for (ll m = 1; m <= 24; m++)
    for (ll a = -30; a <= 30; a++) {
      // inv_mod
      std::optional<ll> inv;
      for (ll x = 0; x < m; x++)
        if (((a * x) % m + m) % m == 1 % m) {
          inv = x;
          break;
        }
      EC_CHECK(E::inv_mod(a, m) == inv);
      EC_CHECK(E::inv_mod<BigInt>(a, m) == (inv ? std::optional<BigInt>(B(*inv)) : std::nullopt));
      for (ll b = -30; b <= 30; b += 7) {
        // linear_congruence：0 ≤ x < m の解の集合から最小解と周期
        std::vector<ll> sol;
        for (ll x = 0; x < m; x++)
          if ((((a * x - b) % m) + m) % m == 0) sol.push_back(x);
        auto lc = E::linear_congruence(a, b, m);
        if (sol.empty()) {
          EC_CHECK(!lc);
        } else {
          const ll period = sol.size() == 1 ? m : sol[1] - sol[0];
          EC_CHECK(lc && lc->x0 == sol[0] && lc->period == period && static_cast<ll>(sol.size()) * period == m);
          auto lb = E::linear_congruence(B(a), b, m);
          EC_CHECK(lb && lb->x0 == B(sol[0]) && lb->period == B(period));
        }
      }
      // pow_mod
      ll p = 1 % m;
      for (ll e = 0; e <= 20; e++) {
        EC_CHECK(E::pow_mod(a, e, m) == p);
        EC_CHECK(E::pow_mod(B(a), B(e), m) == B(p));
        EC_CHECK(E::pow_mod(static_cast<i128>(a), static_cast<ull>(e), static_cast<i128>(m)) == static_cast<i128>(p));
        p = ((p * a) % m + m) % m;
      }
    }
  // count_congruent
  for (ll m = 1; m <= 9; m++)
    for (ll r = -20; r <= 20; r += 3)
      for (ll L = -15; L <= 15; L++)
        for (ll R = L - 2; R <= 15; R++) {
          ll c = 0;
          for (ll x = L; x <= R; x++) c += (((x - r) % m) + m) % m == 0;
          EC_CHECK(E::count_congruent(L, R, r, m) == c);
          EC_CHECK(E::count_congruent(B(L), R, r, m) == B(c));
        }
  // count_diophantine（片方・両方が 0、負係数を含む）
  for (ll a = -4; a <= 4; a++)
    for (ll b = -4; b <= 4; b++)
      for (ll c = -9; c <= 9; c += 3) {
        const ll xl = rl(-6, 3), xr = xl + rl(-1, 8), yl = rl(-6, 3), yr = yl + rl(-1, 8);
        ll cnt = 0;
        for (ll x = xl; x <= xr; x++)
          for (ll y = yl; y <= yr; y++) cnt += a * x + b * y == c;
        EC_CHECK(E::count_diophantine(a, b, c, xl, xr, yl, yr) == cnt);
        EC_CHECK(E::count_diophantine(B(a), b, c, xl, xr, yl, yr) == B(cnt));
        if (a > 0 && b > 0) {
          auto s = E::linear_diophantine(a, b, c);
          ll g = static_cast<ll>(E::gcd(a, b));
          EC_CHECK(s.has_value() == (c % g == 0));
          if (s) {
            EC_CHECK(a * s->x0 + b * s->y0 == c && 0 <= s->x0 && s->x0 < s->dx && s->dx == b / g && s->dy == a / g);
            auto sb = E::linear_diophantine<BigInt>(a, b, c);
            EC_CHECK(sb && sb->x0 == B(s->x0) && sb->y0 == B(s->y0) && sb->dx == B(s->dx) && sb->dy == B(s->dy));
          }
        }
      }
  // crt：2〜3 本の小さい法
  for (int t = 0; t < 3000; t++) {
    const int k = static_cast<int>(rl(1, 3));
    std::vector<ll> r(static_cast<std::size_t>(k)), m(static_cast<std::size_t>(k));
    ll L = 1;
    for (int i = 0; i < k; i++) {
      m[static_cast<std::size_t>(i)] = rl(1, 12), r[static_cast<std::size_t>(i)] = rl(-30, 30);
      L = L / static_cast<ll>(E::gcd(L, m[static_cast<std::size_t>(i)])) * m[static_cast<std::size_t>(i)];
    }
    std::optional<ll> x;
    for (ll v = 0; v < L && !x; v++) {
      bool ok = true;
      for (int i = 0; i < k; i++) ok &= (((v - r[static_cast<std::size_t>(i)]) % m[static_cast<std::size_t>(i)]) + m[static_cast<std::size_t>(i)]) % m[static_cast<std::size_t>(i)] == 0;
      if (ok) x = v;
    }
    auto c = E::crt(r, m);
    EC_CHECK(c.has_value() == x.has_value());
    if (c) EC_CHECK(c->first == *x && c->second == L);
    auto cb = E::crt<BigInt>(r, m);
    EC_CHECK(cb.has_value() == x.has_value());
    if (cb) EC_CHECK(cb->first == B(*x) && cb->second == B(L));
  }
}

// 型の境界・中間値だけが大きい場合
inline void large_fixed() {
  const ll MN = LLONG_MIN, MX = LLONG_MAX;
  // gcd・lcm・上限
  EC_CHECK(E::gcd(MN, 0) == 1ULL << 63 && E::gcd(MN, MN) == 1ULL << 63 && E::gcd(0, MN) == 1ULL << 63);
  EC_CHECK(E::lcm(MN, 2) == 1ULL << 63 && E::lcm(-6, -4) == 12);
  EC_CHECK(!E::checked_lcm(MN, 3) && E::checked_lcm(MN, 2) == 1ULL << 63 && !E::checked_lcm(MN, 2, MX));
  EC_CHECK(E::checked_lcm(MX, MX - 1, ULLONG_MAX) == std::nullopt);
  EC_CHECK(E::checked_lcm(1ULL << 32, (1ULL << 32) - 1) == ((1ULL << 32) * ((1ULL << 32) - 1)));
  EC_CHECK(E::checked_lcm(4, 6, -0 + 12) == 12ULL && !E::checked_lcm(4, 6, 0) && E::checked_lcm(0, 6, 0) == 0ULL);
  // 上限の型が戻り値より広い場合は丸める
  EC_CHECK(E::checked_lcm(4, 6, u128(1) << 100) == 12ULL && E::checked_lcm(MN, 2, u128(1) << 100) == 1ULL << 63);
  EC_CHECK(E::checked_lcm<BigInt>(MN, 3, B("1" + std::string(40, '0'))) == B(MN).abs() * B(3));
  // checked_lcm_all：途中で上限を超えても後に 0 があれば 0、空列は 1、空列で上限 0 は nullopt
  EC_CHECK(E::checked_lcm_all(std::vector<ll>{MX, MX - 1, 0}, MX) == 0ULL);
  EC_CHECK(!E::checked_lcm_all(std::vector<ll>{MX, MX - 1, 5}, MX));
  EC_CHECK(E::checked_lcm_all(std::vector<ll>{}, 1) == 1ULL && !E::checked_lcm_all(std::vector<ll>{}, 0));
  EC_CHECK(E::checked_lcm_all(std::vector<ll>{4, 6, 9}, 36) == 36ULL && !E::checked_lcm_all(std::vector<ll>{4, 6, 9}, 35));
  EC_CHECK(E::checked_lcm_all<BigInt>(std::vector<ll>{MX, MX - 1, 5}, 0) == std::nullopt);
  EC_CHECK(E::lcm_all(std::vector<ll>{MX, MX - 1, 0}) == 0ULL);  // 0 を先に見るので途中の積は作らない
  EC_CHECK(E::lcm_all<BigInt>(std::vector<ll>{MX, MX - 1}) == B(MX) * B(MX - 1));
  // 末尾 0 の列
  EC_CHECK(E::gcd_all(std::vector<ll>{12, 18, 0, 0}) == 6 && (E::gcd_except_each({12, 0}) == std::vector<ull>{0, 12}));
  // 割り算の符号 4 通りと最小値
  EC_CHECK(E::divmod(MN, 1) == (E::QuotRem<ll>{MN, 0}) && E::divmod(MN, MN) == (E::QuotRem<ll>{1, 0}));
  EC_CHECK(E::divmod_euclid(MN, MX) == (E::QuotRem<ll>{-2, MX - 1}) && E::divmod_euclid(MN + 1, MN) == (E::QuotRem<ll>{1, 1}));
  EC_CHECK(E::divmod(MN + 1, MN) == (E::QuotRem<ll>{0, MN + 1}) && E::divmod(MX, MN) == (E::QuotRem<ll>{0, MX}));
  EC_CHECK(E::divmod(-7, -3) == (E::QuotRem<ll>{2, -1}) && E::divmod(7, -3) == (E::QuotRem<ll>{-2, 1}) && E::divmod(7, 3) == (E::QuotRem<ll>{2, 1}));
  EC_CHECK(E::divmod_euclid(7, -3) == (E::QuotRem<ll>{-2, 1}) && E::divmod_euclid(7, 3) == (E::QuotRem<ll>{2, 1}));
  EC_CHECK(E::divmod_euclid(MN, -3) == (E::QuotRem<ll>{3074457345618258603LL, 1}));
  EC_CHECK(E::floor_div(MN, 3) == -3074457345618258603LL && E::ceil_div(MX, 2) == (1LL << 62));
  EC_CHECK(E::safe_mod(MN, MX) == MX - 1 && E::safe_mod(MN, 3) == 1);
  EC_CHECK(E::floor_div(MN, 2ULL) == static_cast<i128>(MN / 2));
  // 64 bit 符号なしの拡張 gcd（係数は __int128）
  {
    auto [g, x, y] = E::ext_gcd(ULLONG_MAX, ULLONG_MAX - 1);
    EC_CHECK(g == 1 && static_cast<i128>(ULLONG_MAX) * x + static_cast<i128>(ULLONG_MAX - 1) * y == 1);
  }
  // inv_mod・pow_mod・linear_congruence で中間積が 64 bit を超える
  const ll P = 1000000000000000003LL;  // 素数
  EC_CHECK(E::pow_mod(MX, P - 1, P) == 1 && E::pow_mod(MN, 2, P) == static_cast<ll>(static_cast<i128>(MN) * MN % P));
  EC_CHECK(E::inv_mod(MN, P) == static_cast<ll>(E::pow_mod(MN, P - 2, P)));
  {
    auto lc = E::linear_congruence(MX, MN, P);
    EC_CHECK(lc && lc->period == P && static_cast<i128>(MX) * lc->x0 % P == ((static_cast<i128>(MN) % P) + P) % P);
  }
  // 128 bit の法（倍加法）を BigInt と照合
  {
    const u128 m = (~u128(0)) - 158;  // 2^128 − 159（素数）
    const u128 a = (u128(1) << 127) + 12345;
    const BigInt bm = B(m), ba = B(a);
    EC_CHECK(B(E::pow_mod(a, 1000003, m)) == E::pow_mod(ba, 1000003, bm));
    EC_CHECK(B(*E::inv_mod(a, m)) == *E::inv_mod(ba, bm) && (B(*E::inv_mod(a, m)) * ba % bm) == B(1));
    EC_CHECK(E::pow_mod(a, m - 1, m) == 1);
    auto c128 = E::crt(std::vector<u128>{5, 7}, std::vector<u128>{(u128(1) << 64) + 13, (u128(1) << 63) - 25});
    auto cbig = E::crt<BigInt>(std::vector<u128>{5, 7}, std::vector<u128>{(u128(1) << 64) + 13, (u128(1) << 63) - 25});
    EC_CHECK(c128 && cbig && B(c128->first) == cbig->first && B(c128->second) == cbig->second);
  }
  // count_congruent：L − 1 が型をはみ出す区間
  EC_CHECK(E::count_congruent(MN, MN, 0, 2) == 1 && E::count_congruent(MN, MN + 10, 1, 1) == 11);
  EC_CHECK(E::count_congruent(MN, MX, 0, 1LL << 62) == 4 && E::count_congruent(MN, MX, MX, MX) == 3);
  EC_CHECK(E::count_congruent(MX - 5, MX, MX, 7) == 1 && E::count_congruent(MN, MX, 1, 4) == 1LL << 62);
  EC_CHECK(E::count_congruent<BigInt>(MN, MX, -1, 2) == B(1ULL << 63));  // long long には収まらない個数
  for (int t = 0; t < 2000; t++) {
    const ll L = t % 2 ? MN + rl(0, 1000) : static_cast<ll>(mt()), R = t % 3 ? MX - rl(0, 1000) : static_cast<ll>(mt());
    const ll m = t % 5 ? rl(1, MX) : rl(1, 100), r = static_cast<ll>(mt());
    if (L > R) continue;
    const BigInt bc = E::count_congruent(B(L), B(R), B(r), B(m));
    if (bc <= B(MX)) EC_CHECK(B(E::count_congruent(L, R, r, m)) == bc);
    // BigInt 版は床除算の式で独立に
    EC_CHECK(bc == E::floor_div(B(R) - B(r), B(m)) - E::floor_div(B(L) - B(1) - B(r), B(m)));
  }
  // count_diophantine・linear_diophantine：中間積だけが大きい
  {
    const ll a = 1000000007, b = 998244353, c = MX;
    EC_CHECK(E::count_diophantine(a, b, c, MN, MX, MN, MX) == E::count_diophantine<BigInt>(a, b, c, MN, MX, MN, MX));
    auto s = E::linear_diophantine(a, b, c);
    EC_CHECK(s && B(a) * B(s->x0) + B(b) * B(s->y0) == B(c));
    EC_CHECK(E::count_diophantine(MX, MX - 1, MN, MN, MX, MN, MX) == E::count_diophantine<BigInt>(MX, MX - 1, MN, MN, MX, MN, MX));
    EC_CHECK(E::count_diophantine(0, 0, 0, 0, (1LL << 31) - 1, 0, (1LL << 31) - 1) == 1LL << 62);
  }
  // 64 bit の std::gcd 相当（表現可能な範囲）を乱択で
  for (int t = 0; t < 20000; t++) {
    const ll a = static_cast<ll>(mt() >> rl(0, 63)) * (t % 2 ? -1 : 1), b = static_cast<ll>(mt() >> rl(0, 63));
    EC_CHECK(E::gcd(a, b) == static_cast<ull>(ref_gcd(uabs128(a), uabs128(b))));
    auto [g, x, y] = E::ext_gcd(a, b);
    EC_CHECK(static_cast<i128>(a) * x + static_cast<i128>(b) * y == static_cast<i128>(g));
  }
}

// 多倍長：18・100・1000 桁、桁の差、連続 Fibonacci 数
inline BigInt rnd_big(int digits) {
  std::string s(static_cast<std::size_t>(digits), '0');
  for (auto& ch : s) ch = static_cast<char>('0' + mt() % 10);
  s[0] = static_cast<char>('1' + mt() % 9);
  return BigInt(s);
}
inline void bigint_suite() {
  for (int digits : {18, 100, 1000})
    for (int t = 0; t < (digits == 1000 ? 6 : 40); t++) {
      const BigInt c = rnd_big(digits / 3 + 1);
      BigInt a = rnd_big(digits) * c, b = (t % 3 == 0 ? rnd_big(digits / 2 + 1) : rnd_big(digits)) * c;
      if (t % 2) a = -a;
      if (t % 5 == 0) b = -b;
      const BigInt g = E::gcd(a, b);
      auto [eg, x, y] = E::ext_gcd(a, b);
      EC_CHECK(eg == g && is_bezout(a, b, g, x, y) && (g % c).is_zero());
      EC_CHECK(E::lcm(a, b) == a.abs() / g * b.abs());
      EC_CHECK(E::checked_lcm(a, b, E::lcm(a, b)) == E::lcm(a, b) && !E::checked_lcm(a, b, E::lcm(a, b) - B(1)));
      auto [q, r] = E::divmod(a, b);
      EC_CHECK(q == a / b && r == a % b);
      auto [qe, re] = E::divmod_euclid(a, b);
      EC_CHECK(a == b * qe + re && re.sign() >= 0 && re < b.abs());
      EC_CHECK(E::coprime(a / g, b / g));
      // 片方が短い
      const BigInt s = B(static_cast<ll>(mt() >> 2) + 1);
      auto [sg, sx, sy] = E::ext_gcd(a, s);
      EC_CHECK(is_bezout(a, s, sg, sx, sy) && E::gcd(a, s) == sg);
    }
  // 連続 Fibonacci 数（互除法の段数が最大）
  BigInt f0(0), f1(1);
  for (int i = 0; i < 1500; i++) {
    BigInt f2 = f0 + f1;
    f0 = f1, f1 = f2;
  }
  auto [g, x, y] = E::ext_gcd(f1, f0);
  EC_CHECK(g == B(1) && is_bezout(f1, f0, g, x, y));
  EC_CHECK(E::inv_mod(f0, f1) && (*E::inv_mod(f0, f1) * f0 % f1) == B(1));
  // 大きい CRT と合同式
  const BigInt m1 = rnd_big(60), m2 = rnd_big(50) * B(6), m3 = rnd_big(40) * B(10);
  const BigInt x0 = rnd_big(100);
  auto c = E::crt(std::vector<BigInt>{x0 % m1, x0 % m2, x0 % m3}, std::vector<BigInt>{m1, m2, m3});
  EC_CHECK(c && (c->first - x0) % m1 == B(0) && (c->first - x0) % m2 == B(0) && (c->first - x0) % m3 == B(0));
  EC_CHECK(c->second == E::lcm_all(std::vector<BigInt>{m1, m2, m3}) && c->first < c->second && c->first.sign() >= 0);
  auto lc = E::linear_congruence(m2, x0 * B(6), m3);
  if (lc) EC_CHECK(((m2 * lc->x0 - x0 * B(6)) % m3).is_zero() && lc->period == m3 / E::gcd(m2, m3));
  EC_CHECK(E::pow_mod(B(2), B("1000000000000000000000"), 1000000007) == B(E::pow_mod(2, 1000000000000000000LL % 1000000006 * 1000 % 1000000006, 1000000007)));
  // 符号なし 64 bit・128 bit を long long を経由せずに変換する
  EC_CHECK(E::lcm<BigInt>(ULLONG_MAX, ULLONG_MAX - 1) == B("340282366920938463408034375210639556610"));
  EC_CHECK(B(~u128(0)).to_string() == "340282366920938463463374607431768211455" && B(ULLONG_MAX).to_string() == "18446744073709551615");
  const i128 m128 = -static_cast<i128>(~u128(0) >> 1) - 1;
  EC_CHECK(B(m128).to_string() == "-170141183460469231731687303715884105728");
  // 符号付きと unsigned __int128 は BigInt で
  auto [ug, ux, uy] = E::ext_gcd<BigInt>(~u128(0), -6);
  EC_CHECK(ug == B(3) && is_bezout(B(~u128(0)), B(-6), ug, ux, uy));
}

inline void run_all() {
  types();
  examples();
  small_all();
  extremes<ll>();
  extremes<ull>();
  extremes<i128>();
  extremes<u128>();
  small_mod_brute();
  large_fixed();
  bigint_suite();
}
}  // namespace euclid_suite
