#pragma once
// BEGIN https://github.com/amentorimaru/library/blob/main/cpp/include/math/integer.hpp

// INT-01 符号付き floor_div・ceil_div / INT-02 非負剰余 / INT-03 飽和加算・乗算 / INT-04 整数平方根
// INT-05 整数 k 乗根 / INT-06 べき乗と上限判定 / INT-07 拡張 gcd / INT-08 一次不定方程式 / INT-09 CRT
// INT-10 floor_sum / INT-11 商が一定の区間列挙 / INT-12 進数変換 / INT-13 有理数 / INT-15 Stern-Brocot 木
// 負数・型推論・BigInt に対応した gcd・lcm・ext_gcd・商余り・合同式などは math/euclid.hpp（名前空間 amentorimaru::euclid）
//
// - floor_div(a, b) = ⌊a/b⌋、ceil_div(a, b) = ⌈a/b⌉。b != 0。結果が型に収まること（MIN / -1 は不可）
//   例 floor_div(-7, 2) = -4、ceil_div(-7, 2) = -3、floor_div(7, -2) = -4
// - safe_mod(a, m)  0 <= r < m かつ a ≡ r (mod m)。m > 0。例 safe_mod(-1, 5) = 4
// いずれも O(1)。符号付き・符号なしの整数型。
// 以下 u64 = unsigned long long、ll = long long。
// - sat_add(a, b, cap) / sat_mul(a, b, cap)  非負の a, b の和・積を cap で打ち切る。O(1)
// - isqrt(x)  r² <= x の最大の r。iroot(x, k) は r^k <= x の最大の r（k >= 1）。u64 の全域。O(log x) 以下
// - pow_capped(a, k, cap)  min(a^k, cap)。非負の a。O(log k)
// - ext_gcd(a, b)  {g, x, y} で a x + b y = g = gcd(a, b)、|x| <= b/g, |y| <= a/g 程度。O(log min(a, b))
// - linear_diophantine(a, b, c)  a, b > 0。a x + b y = c の解 x = x0 + t·dx、y = y0 - t·dy（dx = b/g、dy = a/g）。
//   x0 は 0 <= x0 < dx の最小非負。解が無ければ std::nullopt
// - crt(r, m)  x ≡ r[i] (mod m[i]) をまとめた {x, lcm}（0 <= x < lcm）。矛盾なら std::nullopt。
//   lcm は long long に収まること（中間は 128 bit）
// - floor_sum(n, m, a, b)  Σ_{i=0}^{n-1} ⌊(a i + b) / m⌋。n >= 0、m >= 1、a, b は負でもよい。O(log m)
// - quotient_ranges(n)  floor(n / i) が一定の区間 {l, r, q}（l <= i <= r で n / i = q）を i の昇順に。O(√n)
// - to_base(x, base)  非負の x の base 進の桁列（上位から、0 は {0}）。from_base(digits, base) は逆変換
// - Rational = Fraction<long long>（math/fraction.hpp）。分子 num、分母 den > 0 の既約分数。四則（中間 128 bit）、丸めない比較
// - stern_brocot::encode(p, q)  既約な正の分数 p/q へ根 1/1 からの道を {('L' か 'R'), 回数} の列で。
//   decode(path)、lca(a, b, c, d)、ancestor(k, p, q)（深さ k の祖先、無ければ std::nullopt）、
//   range(p, q)（部分木の分数の開区間の両端 {a, b, c, d} = (a/b, c/d)、1/0 は無限大）。O(log max(p, q))

#include <algorithm>
#include <cassert>
#include <cstdint>
#include <limits>
#include <optional>
#include <ostream>
#include <tuple>
#include <type_traits>
#include <utility>
#include <vector>

#include "fraction.hpp"

namespace amentorimaru {

/// ⌊a / b⌋ を返す（b != 0）。O(1)
template <typename T>
constexpr T floor_div(T a, T b) {
  static_assert(std::is_integral<T>::value);
  assert(b != 0);
  if constexpr (std::is_signed<T>::value) {
    assert(!(a == std::numeric_limits<T>::min() && b == -1));
    T q = a / b;
    if (a % b != 0 && ((a < 0) != (b < 0))) --q;
    return q;
  } else {
    return a / b;
  }
}

/// ⌈a / b⌉ を返す（b != 0）。O(1)
template <typename T>
constexpr T ceil_div(T a, T b) {
  static_assert(std::is_integral<T>::value);
  assert(b != 0);
  if constexpr (std::is_signed<T>::value) {
    assert(!(a == std::numeric_limits<T>::min() && b == -1));
    T q = a / b;
    if (a % b != 0 && ((a < 0) == (b < 0))) ++q;
    return q;
  } else {
    return a / b + (a % b != 0);
  }
}

/// a mod m を [0, m) で返す（m > 0）。O(1)
template <typename T>
constexpr T safe_mod(T a, T m) {
  static_assert(std::is_integral<T>::value);
  assert(m > 0);
  T r = a % m;
  if constexpr (std::is_signed<T>::value) {
    if (r < 0) r += m;
  }
  return r;
}

using u64 = unsigned long long;

/// min(a + b, cap) を返す（a, b は非負）。O(1)
inline u64 sat_add(u64 a, u64 b, u64 cap) { return a >= cap || b >= cap - a ? cap : a + b; }
/// min(a × b, cap) を返す（a, b は非負）。O(1)
inline u64 sat_mul(u64 a, u64 b, u64 cap) {
  if (a == 0 || b == 0) return std::min<u64>(0, cap);
  return a > cap / b ? cap : std::min(a * b, cap);
}

/// r^k <= x の最大の r を返す。O(log x)
inline u64 iroot(u64 x, int k) {
  assert(k >= 1);
  if (k == 1 || x <= 1) return x;
  if (k >= 64) return 1;
  // r^k <= x を満たす最大の r を二分探索（累乗は x+1 で打ち切る）
  auto ok = [&](u64 r) {
    u64 p = 1;
    for (int i = 0; i < k; i++) {
      if (p > x / r) return false;
      p *= r;
    }
    return true;
  };
  u64 lo = 1, hi = k == 2 ? 4294967296ULL : (k == 3 ? 2642246ULL : 65536ULL);  // hi は必ず不可
  while (hi - lo > 1) {
    u64 mid = lo + (hi - lo) / 2;
    (ok(mid) ? lo : hi) = mid;
  }
  return lo;
}
/// r² <= x の最大の r を返す。O(log x)
inline u64 isqrt(u64 x) { return iroot(x, 2); }

/// min(a^k, cap) を返す。O(log k)
inline u64 pow_capped(u64 a, u64 k, u64 cap) {
  u64 r = std::min<u64>(1, cap);
  while (k) {
    if (k & 1) r = sat_mul(r, a, cap);
    k >>= 1;
    if (k) a = sat_mul(a, a, cap);
  }
  return r;
}

/// ax + by = g = gcd(a, b) となる {g, x, y} を返す。O(log min(a, b))
inline std::tuple<long long, long long, long long> ext_gcd(long long a, long long b) {
  // a x + b y = g。a, b >= 0
  assert(a >= 0 && b >= 0);
  long long x0 = 1, y0 = 0, x1 = 0, y1 = 1;
  while (b) {
    long long q = a / b;
    std::tie(a, b) = std::make_pair(b, a - q * b);
    std::tie(x0, x1) = std::make_pair(x1, x0 - q * x1);
    std::tie(y0, y1) = std::make_pair(y1, y0 - q * y1);
  }
  return {a, x0, y0};
}

/// ax + by = c の一般解 x = x0 + t dx、y = y0 − t dy
struct Diophantine {
  long long x0, y0, dx, dy;  // x = x0 + t dx、y = y0 - t dy
};
/// ax + by = c（a, b > 0）の一般解を返す（無ければ nullopt）。O(log min(a, b))
inline std::optional<Diophantine> linear_diophantine(long long a, long long b, long long c) {
  assert(a > 0 && b > 0);
  auto [g, x, y] = ext_gcd(a, b);
  if (c % g != 0) return std::nullopt;
  long long dx = b / g, dy = a / g;
  // x0 = x * (c/g) mod dx（128 bit で）
  __int128 X = static_cast<__int128>(x) * (c / g) % dx;
  if (X < 0) X += dx;
  long long x0 = static_cast<long long>(X);
  long long y0 = static_cast<long long>((static_cast<__int128>(c) - static_cast<__int128>(a) * x0) / b);
  return Diophantine{x0, y0, dx, dy};
}

/// x ≡ r[i] (mod m[i]) をまとめた {x, lcm} を返す（矛盾なら nullopt）。O(n log)
inline std::optional<std::pair<long long, long long>> crt(const std::vector<long long>& r, const std::vector<long long>& m) {
  assert(r.size() == m.size());
  long long x = 0, M = 1;
  for (std::size_t i = 0; i < r.size(); i++) {
    assert(m[i] >= 1);
    long long ri = safe_mod(r[i], m[i]), mi = m[i];
    // x + M t ≡ ri (mod mi)
    auto [g, p, q] = ext_gcd(M, mi);
    (void)q;
    if ((ri - x) % g != 0) return std::nullopt;
    long long mg = mi / g;
    __int128 t = static_cast<__int128>((ri - x) / g) % mg * p % mg;
    if (t < 0) t += mg;
    __int128 nx = x + static_cast<__int128>(M) * t;
    M *= mg;
    x = static_cast<long long>(nx % M);
  }
  return std::make_pair(x, M);
}

/// Σ_{i=0}^{n−1} ⌊(ai + b) / m⌋ を返す。O(log m)
inline long long floor_sum(long long n, long long m, long long a, long long b) {
  assert(n >= 0 && m >= 1);
  // a, b を [0, m) に寄せる（ACL と同じ）
  unsigned long long ans = 0;
  if (a < 0) {
    long long a2 = safe_mod(a, m);
    ans -= 1ULL * static_cast<unsigned long long>(n) * static_cast<unsigned long long>(n - 1) / 2 * static_cast<unsigned long long>((a2 - a) / m);
    a = a2;
  }
  if (b < 0) {
    long long b2 = safe_mod(b, m);
    ans -= 1ULL * static_cast<unsigned long long>(n) * static_cast<unsigned long long>((b2 - b) / m);
    b = b2;
  }
  unsigned long long N = static_cast<unsigned long long>(n), M = static_cast<unsigned long long>(m), A = static_cast<unsigned long long>(a),
                     B = static_cast<unsigned long long>(b);
  while (true) {
    if (A >= M) ans += N * (N - 1) / 2 * (A / M), A %= M;
    if (B >= M) ans += N * (B / M), B %= M;
    unsigned long long y_max = A * N + B;
    if (y_max < M) break;
    N = y_max / M, B = y_max % M;
    std::swap(M, A);
  }
  return static_cast<long long>(ans);
}

/// ⌊n / i⌋ = q となる i の区間 [l, r]
struct QuotientRange {
  long long l, r, q;
};
/// ⌊n / i⌋ が一定の区間を i の昇順に返す。O(√n)
inline std::vector<QuotientRange> quotient_ranges(long long n) {
  assert(n >= 1);
  std::vector<QuotientRange> res;
  for (long long l = 1; l <= n;) {
    long long q = n / l, r = n / q;
    res.push_back({l, r, q});
    l = r + 1;
  }
  return res;
}

/// 非負の x を base 進の桁列（上位から）にする。O(桁数)
inline std::vector<int> to_base(u64 x, int base) {
  assert(base >= 2);
  std::vector<int> d;
  do d.push_back(static_cast<int>(x % static_cast<u64>(base))), x /= static_cast<u64>(base);
  while (x);
  std::reverse(d.begin(), d.end());
  return d;
}
/// base 進の桁列を整数に戻す。O(桁数)
inline u64 from_base(const std::vector<int>& d, int base) {
  assert(base >= 2);
  u64 x = 0;
  for (int v : d) {
    assert(0 <= v && v < base);
    x = x * static_cast<u64>(base) + static_cast<u64>(v);
  }
  return x;
}

// INT-13 の本体は math/fraction.hpp（Fraction<T>）。従来の名前を残す
/// Fraction<long long> の別名
using Rational = Fraction<long long>;

namespace stern_brocot {
/// Stern-Brocot 木の道（{'L' か 'R', 回数} の列）
using Path = std::vector<std::pair<char, long long>>;

// 根 1/1 から p/q への道。L は左（小さい側）、R は右
/// 根 1/1 から既約な p/q への道を返す。O(log max(p, q))
inline Path encode(long long p, long long q) {
  assert(p > 0 && q > 0 && std::get<0>(ext_gcd(p, q)) == 1);
  Path path;
  // 連分数展開に沿って進む
  bool right = true;
  while (p != 1 || q != 1) {
    long long k;
    if (p > q) {
      k = (p - 1) / q;  // p/q が 1 になる手前まで
      p -= k * q;
      right = true;
    } else {
      k = (q - 1) / p;
      q -= k * p;
      right = false;
    }
    path.emplace_back(right ? 'R' : 'L', k);
  }
  return path;
}

// 道を辿った分数。左境界 a/b、右境界 c/d の中間を取る
/// 道から分数 {p, q} を返す。O(道の長さ)
inline std::pair<long long, long long> decode(const Path& path) {
  long long a = 0, b = 1, c = 1, d = 0;  // (a/b, c/d)
  for (auto [ch, k] : path) {
    assert(ch == 'L' || ch == 'R');
    if (ch == 'R') {
      a += k * c, b += k * d;
    } else {
      c += k * a, d += k * b;
    }
  }
  return {a + c, b + d};
}

/// p/q の深さ k の祖先を返す（無ければ nullopt）。O(log max(p, q))
inline std::optional<std::pair<long long, long long>> ancestor(long long k, long long p, long long q) {
  Path path = encode(p, q), cut;
  for (auto [ch, cnt] : path) {
    if (k == 0) break;
    long long take = std::min(k, cnt);
    cut.emplace_back(ch, take);
    k -= take;
  }
  if (k > 0) return std::nullopt;
  return decode(cut);
}

/// a/b と c/d の最小共通祖先を返す。O(log max)
inline std::pair<long long, long long> lca(long long a, long long b, long long c, long long d) {
  Path x = encode(a, b), y = encode(c, d), common;
  for (std::size_t i = 0; i < std::min(x.size(), y.size()); i++) {
    if (x[i].first != y[i].first) break;
    long long t = std::min(x[i].second, y[i].second);
    common.emplace_back(x[i].first, t);
    if (x[i].second != y[i].second) break;
  }
  return decode(common);
}

/// p/q の部分木の分数の開区間 (a/b, c/d) を返す（1/0 は無限大）。O(log max(p, q))
inline std::tuple<long long, long long, long long, long long> range(long long p, long long q) {
  long long a = 0, b = 1, c = 1, d = 0;
  for (auto [ch, k] : encode(p, q)) {
    if (ch == 'R') {
      a += k * c, b += k * d;
    } else {
      c += k * a, d += k * b;
    }
  }
  return {a, b, c, d};
}
}  // namespace stern_brocot

}  // namespace amentorimaru
// END cpp/include/math/integer.hpp
