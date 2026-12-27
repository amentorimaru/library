#pragma once
// BEGIN https://github.com/amentorimaru/library/blob/main/cpp/include/math/euclid.hpp

// INT-16〜24 gcd・lcm・商余り・列の gcd・逆元・一次合同式・個数・不定方程式・剰余べき（負数・型推論・BigInt 対応）
//
// INT-16 gcd・coprime / INT-17 lcm・checked_lcm / INT-18 divmod・divmod_euclid / INT-19 列の gcd・lcm
// INT-20 inv_mod / INT-21 linear_congruence / INT-22 count_congruent / INT-23 count_diophantine / INT-24 pow_mod
// 既存 INT-01・02（floor_div・ceil_div・safe_mod）、INT-07（ext_gcd）、INT-08（linear_diophantine）、INT-09（crt）の
// 負数・型推論・多倍長対応版。名前空間は amentorimaru::euclid（std::gcd・std::lcm や ACL と区別する）。
// 多倍長（BigInt）も使うときは math/euclid_bigint.hpp を読む（このヘッダは BigInt・Fraction を引き込まない）。
//
//   namespace E = amentorimaru::euclid;
//   E::gcd(-24, 36) == 12、E::lcm(12, 18) == 36、E::checked_lcm(12, 18, 35) == std::nullopt
//   auto [g, x, y] = E::ext_gcd(30, 18);  // g = 6、30x + 18y = 6
//
// 型の推論（関数名の後の <R> で明示もできる。明示すると入力を R に変換してから計算する）
// - 32 bit 以下同士、64 bit 符号付き → long long。64 bit 符号なし同士（32 bit 以下の符号なしを含む）→ unsigned long long
// - 符号付きと 64 bit 符号なしの混在 → __int128。__int128 を含む → __int128。unsigned __int128 と符号なし → unsigned __int128
// - 符号付きと unsigned __int128 の混在は <BigInt> を明示する。BigInt を含む → BigInt。bool・浮動小数点・modint は不可
// - 明示できる R は long long・unsigned long long・__int128・unsigned __int128・BigInt
// 戻り値の型
// - gcd・lcm・checked_lcm・列の gcd/lcm の値は推論型と同じ幅の符号なし型（gcd(LLONG_MIN, 0) = 2^63 も返せる）。BigInt は BigInt
// - ext_gcd の係数は符号付き。unsigned long long は __int128。unsigned __int128 は <BigInt> を指定する
// - それ以外（商・余り・逆元・解・個数）は推論型。結果がその型に収まることが前提（assert で検査）
// 符号付き整数のオーバーフローは内部でも起こさない（絶対値を符号なしで扱い、積は 2 倍幅か倍加法で剰余を取る）。
// linear_diophantine・count_diophantine は固定幅では long long（32 bit 以下を含む）まで。より広い型は <BigInt> を使う。
//
// 計算量（固定幅の除算を 1 操作、U は入力の絶対値の最大値 + 2）
// gcd・lcm・ext_gcd・inv_mod・linear_congruence・count_diophantine O(log U)、divmod・count_congruent O(1)、
// pow_mod O(log(e + 2)) 回の剰余乗算（128 bit の法では 1 回 O(128)）、crt は q 本の式で O(q log U)、列は n 要素で O(n log U)。
// BigInt（n, m は 10^9 進ブロック数）は各段の除算 O(n + m(n − m + 1)) の和。ext_gcd は商と余りを 1 回の除算で求める。

#include <cassert>
#include <cstddef>
#include <optional>
#include <type_traits>
#include <utility>
#include <vector>

namespace amentorimaru {

struct BigInt;

namespace euclid {
namespace detail {
using i128 = __int128;
using u128 = unsigned __int128;
template <typename X>
using rc_t = std::remove_cv_t<std::remove_reference_t<X>>;
template <typename X>
inline constexpr bool big_v = std::is_same_v<rc_t<X>, BigInt>;

// 種類：0 = 32 bit 以下の符号付き、1 = 32 bit 以下の符号なし、2 = 64 bit 符号付き、3 = 64 bit 符号なし、
// 4 = __int128、5 = unsigned __int128、6 = BigInt、−1 = 対象外
template <typename X0>
constexpr int kind() {
  using X = rc_t<X0>;
  if constexpr (std::is_same_v<X, BigInt>) return 6;
  else if constexpr (std::is_same_v<X, i128>) return 4;
  else if constexpr (std::is_same_v<X, u128>) return 5;
  else if constexpr (std::is_same_v<X, bool> || !std::is_integral_v<X>) return -1;
  else if constexpr (sizeof(X) <= 4) return std::is_signed_v<X> ? 0 : 1;
  else if constexpr (sizeof(X) == 8) return std::is_signed_v<X> ? 2 : 3;
  else return -1;
}
constexpr bool unsigned_kind(int k) { return k == 1 || k == 3 || k == 5; }
constexpr int combine(int a, int b) {
  if (a == 7) return b;  // 7：まだ型がない
  if (a < 0 || b < 0) return a < b ? a : b;
  if (a == 6 || b == 6) return 6;
  if (a == 5 || b == 5) return unsigned_kind(a) && unsigned_kind(b) ? 5 : -2;  // −2：符号付きと unsigned __int128
  if (a == 4 || b == 4) return 4;
  if (a == 3 || b == 3) return unsigned_kind(a) && unsigned_kind(b) ? 3 : 4;
  return 2;
}
template <int K>
struct type_of {
  static_assert(K != -1, "euclid: 整数型（bool・浮動小数点・modint は不可）を渡す");
  static_assert(K != -2, "euclid: 符号付きと unsigned __int128 の混在は <BigInt> を明示する");
  using type = long long;
};
template <>
struct type_of<3> {
  using type = unsigned long long;
};
template <>
struct type_of<4> {
  using type = i128;
};
template <>
struct type_of<5> {
  using type = u128;
};
template <>
struct type_of<6> {
  using type = BigInt;
};
template <typename... Xs>
constexpr int kind_all() {
  int k = 7;
  ((k = combine(k, kind<Xs>())), ...);
  return k;
}
template <typename R, typename... Xs>
struct select {
  static_assert(std::is_same_v<R, long long> || std::is_same_v<R, unsigned long long> || std::is_same_v<R, i128> ||
                    std::is_same_v<R, u128> || std::is_same_v<R, BigInt>,
                "euclid: 明示できる型は long long・unsigned long long・__int128・unsigned __int128・BigInt");
  using type = R;
};
template <typename... Xs>
struct select<void, Xs...> {
  using type = typename type_of<kind_all<Xs...>()>::type;
};
// 計算に使う型 T（R が void なら引数から推論）
template <typename R, typename... Xs>
using select_t = typename select<R, Xs...>::type;
// braced-init-list の列を渡したときの既定の要素型
template <typename R>
using elem_default_t = std::conditional_t<std::is_void_v<R>, long long, R>;

template <typename T>
inline constexpr bool signed_v = std::is_same_v<T, long long> || std::is_same_v<T, i128> || big_v<T>;
// 絶対値の型（gcd・lcm の戻り値）
template <typename T>
using mag_t = std::conditional_t<std::is_same_v<T, long long> || std::is_same_v<T, unsigned long long>, unsigned long long,
                                 std::conditional_t<big_v<T>, T, u128>>;
// ext_gcd の係数の型
template <typename T>
struct coef {
  using type = std::conditional_t<std::is_same_v<T, long long>, long long, std::conditional_t<big_v<T>, T, i128>>;
  static_assert(!std::is_same_v<T, u128>, "euclid: unsigned __int128 の ext_gcd は <BigInt> を指定する");
};
template <typename T>
using coef_t = typename coef<T>::type;
// 絶対値 M に対する内部の係数の型（M = unsigned long long・unsigned __int128 は __int128）
template <typename M>
using mcoef_t = std::conditional_t<big_v<M>, M, i128>;

template <typename T>
constexpr T max_v() {
  if constexpr (std::is_same_v<T, u128>) return ~u128(0);
  else if constexpr (std::is_same_v<T, i128>) return static_cast<i128>((~u128(0)) >> 1);
  else if constexpr (std::is_same_v<T, long long>) return static_cast<long long>((~0ULL) >> 1);
  else return ~0ULL;
}

// 型 T へ変換する
template <typename T, typename X>
T cv(const X& x) {
  if constexpr (std::is_same_v<rc_t<X>, T>) return x;
  else if constexpr (big_v<T>) return T(x);
  else {
    static_assert(!big_v<X>, "euclid: BigInt を固定幅の型へは変換しない（<BigInt> を指定する）");
    return static_cast<T>(x);
  }
}
template <typename T>
bool neg(const T& x) {
  if constexpr (big_v<T>) return x.sign() < 0;
  else if constexpr (std::is_same_v<rc_t<T>, i128> || (std::is_integral_v<T> && std::is_signed_v<T>)) return x < 0;
  else return false;
}
// |x|（最小値でもあふれない）
template <typename T>
mag_t<T> uabs(const T& x) {
  using M = mag_t<T>;
  if constexpr (big_v<T>) return x.abs();
  else if constexpr (signed_v<T>) return x < 0 ? M(0) - static_cast<M>(x) : static_cast<M>(x);
  else return static_cast<M>(x);
}
// (−1)^ng · m を T に格納する（収まることを assert）
template <typename T, typename M>
T from_mag(bool ng, const M& m) {
  if constexpr (big_v<T>) {
    T r = cv<T>(m);
    return ng ? -r : r;
  } else {
    if (m == M(0)) return T(0);
    if constexpr (signed_v<T>) {
      assert(static_cast<u128>(m) <= static_cast<u128>(max_v<T>()) + (ng ? 1 : 0));
      if (!ng) return static_cast<T>(m);
      return static_cast<T>(-static_cast<T>(m - 1) - 1);
    } else {
      assert(!ng && static_cast<u128>(m) <= static_cast<u128>(max_v<T>()));
      return static_cast<T>(m);
    }
  }
}
// 符号付きの値 v（mcoef_t）を T の係数として格納する
template <typename S, typename C>
S narrow_coef(const C& v) {
  if constexpr (std::is_same_v<S, C>) return v;
  else {
    assert(-static_cast<C>(max_v<S>()) - 1 <= v && v <= static_cast<C>(max_v<S>()));
    return static_cast<S>(v);
  }
}

// 商と余り（0 方向に丸める）。BigInt は 1 回の除算で両方
template <typename X>
std::pair<X, X> qr(const X& a, const X& b) {
  if constexpr (big_v<X>) return divmod(a, b);
  else return {static_cast<X>(a / b), static_cast<X>(a % b)};
}
template <typename M>
M gcd_m(M a, M b) {
  while (b != M(0)) {
    M r = a % b;
    a = std::move(b), b = std::move(r);
  }
  return a;
}
// A·x + B·y = g（A, B ≥ 0）。最後の不要な係数は作らないので、係数の絶対値は max(A, B) / g を超えない
template <typename M>
struct ExtM {
  M g;
  mcoef_t<M> x, y;
};
template <typename M>
ExtM<M> ext_m(const M& A, const M& B) {
  using C = mcoef_t<M>;
  if (B == M(0)) return {A, C(A == M(0) ? 0 : 1), C(0)};
  M a = A, b = B;
  C x0 = 1, y0 = 0, x1 = 0, y1 = 1;
  while (true) {
    auto [q, r] = qr(a, b);
    if (r == M(0)) return {b, x1, y1};
    const C cq = cv<C>(q);
    C x2 = x0 - cq * x1, y2 = y0 - cq * y1;
    x0 = std::move(x1), x1 = std::move(x2), y0 = std::move(y1), y1 = std::move(y2);
    a = std::move(b), b = std::move(r);
  }
}
// x mod m を [0, m) で（m > 0）
template <typename T, typename M>
M mod_m(const T& x, const M& m) {
  const M r = uabs(x) % m;
  return neg(x) && r != M(0) ? M(m - r) : r;
}
template <typename M>
M add_mod(const M& a, const M& b, const M& m) {  // a, b < m
  return a >= m - b ? M(a - (m - b)) : M(a + b);
}
template <typename M>
M mul_mod(const M& a, const M& b, const M& m) {  // a, b < m
  if constexpr (std::is_same_v<M, unsigned long long>) {
    return static_cast<M>(static_cast<u128>(a) * b % m);
  } else if constexpr (std::is_same_v<M, u128>) {
    if (!(m >> 64)) return static_cast<u128>(static_cast<unsigned long long>(a)) * static_cast<unsigned long long>(b) % m;
    M r = 0;  // 128 bit の法は倍加法
    for (int i = 127; i >= 0; i--) {
      r = add_mod(r, r, m);
      if (b >> i & 1) r = add_mod(r, a, m);
    }
    return r;
  } else {
    return a * b % m;
  }
}
// a の法 m での逆元（gcd(a, m) = 1、0 ≤ a < m、m ≥ 2）
template <typename M>
M inv_m(const M& a, const M& m) {
  auto e = ext_m(a, m);
  assert(e.g == M(1));
  const M r = static_cast<M>(uabs(e.x) % m);
  return neg(e.x) && r != M(0) ? M(m - r) : r;
}
// 符号なしの積（収まることを assert。NDEBUG では折り返す）
template <typename M>
M mul_u(const M& a, const M& b) {
  if constexpr (big_v<M>) {
    return a * b;
  } else {
    M r = 0;
    [[maybe_unused]] const bool over = __builtin_mul_overflow(a, b, &r);
    assert(!over);
    return r;
  }
}
// x / g · y が limit を超えれば nullopt（x, y > 0、g = gcd(x, y)）。limit なしは無制限
template <typename M>
std::optional<M> lcm_m(const M& x, const M& y, const std::optional<M>& limit) {
  if (x == M(0) || y == M(0)) return M(0);
  const M a = x / gcd_m(x, y);
  if (limit && a > *limit / y) return std::nullopt;
  return a * y;
}
// x / gcd · y（収まることを assert）
template <typename M>
M lcm_mag(const M& x, const M& y) {
  if (x == M(0) || y == M(0)) return M(0);
  return mul_u(M(x / gcd_m(x, y)), y);
}
template <typename M, typename L>
std::optional<M> to_limit(const L& limit) {
  if constexpr (big_v<M>) {
    assert(!neg(limit));
    return cv<M>(limit);
  } else {
    static_assert(!big_v<L>, "euclid: BigInt の上限は <BigInt> の計算で使う");
    assert(!neg(limit));
    const u128 l = static_cast<u128>(limit);
    return l >= static_cast<u128>(max_v<M>()) ? max_v<M>() : static_cast<M>(l);
  }
}
template <typename M>
std::optional<M> default_limit() {
  if constexpr (big_v<M>) return std::nullopt;
  else return max_v<M>();
}
// 一次不定方程式などで使う、中間値があふれない符号付きの型
template <typename T>
struct wide {
  static_assert(std::is_same_v<T, long long> || big_v<T>,
                "euclid: linear_diophantine・count_diophantine は固定幅では long long まで。より広い型は <BigInt> を指定する");
  using type = std::conditional_t<big_v<T>, T, i128>;
};
template <typename T>
using wide_t = typename wide<T>::type;
template <typename S>
S sfloor(const S& a, const S& b) {
  auto [q, r] = qr(a, b);
  return r != S(0) && (neg(r) != neg(b)) ? S(q - S(1)) : q;
}
template <typename S>
S sceil(const S& a, const S& b) {
  auto [q, r] = qr(a, b);
  return r != S(0) && (neg(r) == neg(b)) ? S(q + S(1)) : q;
}
template <typename T, typename S>
T narrow_s(const S& v) {
  return from_mag<T>(neg(v), uabs(v));
}
}  // namespace detail

/// ext_gcd の結果 {g, x, y}（ax + by = g、g ≥ 0）
template <typename T>
struct ExtGcd {
  detail::mag_t<T> g;
  detail::coef_t<T> x, y;
  friend bool operator==(const ExtGcd&, const ExtGcd&) = default;
};
/// divmod の結果 {q, r}（a = bq + r）
template <typename T>
struct QuotRem {
  T q, r;
  friend bool operator==(const QuotRem&, const QuotRem&) = default;
};
/// 合同式の全解 x = x0 + k·period（0 ≤ x0 < period）
template <typename T>
struct Congruence {
  T x0, period;
  friend bool operator==(const Congruence&, const Congruence&) = default;
};
/// ax + by = c の一般解 x = x0 + t·dx、y = y0 − t·dy
template <typename T>
struct LinearSolution {
  T x0, y0, dx, dy;
  friend bool operator==(const LinearSolution&, const LinearSolution&) = default;
};

/// 最大公約数（非負、gcd(0, 0) = 0）を返す。O(log U)
template <typename R = void, typename A, typename B>
auto gcd(const A& a, const B& b) {
  using T = detail::select_t<R, A, B>;
  return detail::gcd_m(detail::uabs(detail::cv<T>(a)), detail::uabs(detail::cv<T>(b)));
}
/// gcd(a, b) = 1 か。O(log U)
template <typename R = void, typename A, typename B>
bool coprime(const A& a, const B& b) {
  using T = detail::select_t<R, A, B>;
  return gcd<T>(a, b) == detail::mag_t<T>(1);
}
/// 最小公倍数（非負、片方が 0 なら 0）を返す。結果が型に収まること（assert）。O(log U)
template <typename R = void, typename A, typename B>
auto lcm(const A& a, const B& b) {
  using T = detail::select_t<R, A, B>;
  using M = detail::mag_t<T>;
  return detail::lcm_mag<M>(detail::uabs(detail::cv<T>(a)), detail::uabs(detail::cv<T>(b)));
}
/// 最小公倍数が上限 limit（省略時は戻り値の型の最大値、BigInt は無制限）以下ならその値、超えれば nullopt を返す。O(log U)
template <typename R = void, typename A, typename B>
auto checked_lcm(const A& a, const B& b) {
  using T = detail::select_t<R, A, B>;
  using M = detail::mag_t<T>;
  return detail::lcm_m(detail::uabs(detail::cv<T>(a)), detail::uabs(detail::cv<T>(b)), detail::default_limit<M>());
}
template <typename R = void, typename A, typename B, typename L>
auto checked_lcm(const A& a, const B& b, const L& limit) {
  using T = detail::select_t<R, A, B>;
  using M = detail::mag_t<T>;
  return detail::lcm_m(detail::uabs(detail::cv<T>(a)), detail::uabs(detail::cv<T>(b)), detail::to_limit<M>(limit));
}
/// ax + by = g = gcd(a, b) となる {g, x, y} を返す（負数可、両方 0 は {0, 0, 0}）。O(log U)
template <typename R = void, typename A, typename B>
ExtGcd<detail::select_t<R, A, B>> ext_gcd(const A& a, const B& b) {
  using T = detail::select_t<R, A, B>;
  using S = detail::coef_t<T>;
  const T ta = detail::cv<T>(a), tb = detail::cv<T>(b);
  auto e = detail::ext_m(detail::uabs(ta), detail::uabs(tb));
  if (detail::neg(ta)) e.x = -e.x;
  if (detail::neg(tb)) e.y = -e.y;
  return {e.g, detail::narrow_coef<S>(e.x), detail::narrow_coef<S>(e.y)};
}
/// 商（0 方向に丸める）と余り（符号は 0 か a と同じ）を返す（b != 0）。O(1)
template <typename R = void, typename A, typename B>
QuotRem<detail::select_t<R, A, B>> divmod(const A& a, const B& b) {
  using T = detail::select_t<R, A, B>;
  const T ta = detail::cv<T>(a), tb = detail::cv<T>(b);
  assert(tb != T(0));
  if constexpr (std::is_same_v<T, long long> || std::is_same_v<T, detail::i128>)
    assert(!(tb == T(-1) && ta == -detail::max_v<T>() - 1));  // 最小値 ÷ (−1) は表せない
  auto [q, r] = detail::qr(ta, tb);
  return {q, r};
}
/// a = bq + r、0 ≤ r < |b| となる {q, r} を返す（b != 0）。O(1)
template <typename R = void, typename A, typename B>
QuotRem<detail::select_t<R, A, B>> divmod_euclid(const A& a, const B& b) {
  using T = detail::select_t<R, A, B>;
  auto [q, r] = divmod<T>(a, b);
  if (detail::neg(r)) {
    const T tb = detail::cv<T>(b);
    if (detail::neg(tb)) q = q + T(1), r = r - tb;
    else q = q - T(1), r = r + tb;
  }
  return {q, r};
}
/// ⌊a / b⌋ を返す（b != 0）。O(1)
template <typename R = void, typename A, typename B>
auto floor_div(const A& a, const B& b) {
  using T = detail::select_t<R, A, B>;
  auto [q, r] = divmod<T>(a, b);
  return r != T(0) && detail::neg(r) != detail::neg(detail::cv<T>(b)) ? T(q - T(1)) : q;
}
/// ⌈a / b⌉ を返す（b != 0）。O(1)
template <typename R = void, typename A, typename B>
auto ceil_div(const A& a, const B& b) {
  using T = detail::select_t<R, A, B>;
  auto [q, r] = divmod<T>(a, b);
  return r != T(0) && detail::neg(r) == detail::neg(detail::cv<T>(b)) ? T(q + T(1)) : q;
}
/// a mod m を [0, m) で返す（m > 0）。O(1)
template <typename R = void, typename A, typename B>
auto safe_mod(const A& a, const B& m) {
  using T = detail::select_t<R, A, B>;
  const T tm = detail::cv<T>(m);
  assert(tm > T(0));
  return detail::from_mag<T>(false, detail::mod_m(detail::cv<T>(a), detail::uabs(tm)));
}

/// 列の最大公約数を返す（空列は 0）。O(n log U)
template <typename R = void, typename V = detail::elem_default_t<R>>
auto gcd_all(const std::vector<V>& v) {
  using T = detail::select_t<R, V>;
  detail::mag_t<T> g(0);
  for (const auto& x : v) g = detail::gcd_m(std::move(g), detail::uabs(detail::cv<T>(x)));
  return g;
}
/// 列の最小公倍数を返す（空列は 1、0 を含めば 0）。結果が型に収まること（assert）。O(n log U)
template <typename R = void, typename V = detail::elem_default_t<R>>
auto lcm_all(const std::vector<V>& v) {
  using T = detail::select_t<R, V>;
  using M = detail::mag_t<T>;
  M l(1);
  for (const auto& x : v)
    if (detail::cv<T>(x) == T(0)) return M(0);
  for (const auto& x : v) l = detail::lcm_mag(l, detail::uabs(detail::cv<T>(x)));
  return l;
}
/// 列の最小公倍数が上限以下ならその値、超えれば nullopt を返す（0 を含めば 0、空列は 1。空列で上限 0 は nullopt）。O(n log U)
template <typename R = void, typename V = detail::elem_default_t<R>, typename L = long long>
auto checked_lcm_all(const std::vector<V>& v, const L& limit) {
  using T = detail::select_t<R, V>;
  using M = detail::mag_t<T>;
  const std::optional<M> lim = detail::to_limit<M>(limit);
  for (const auto& x : v)
    if (detail::cv<T>(x) == T(0)) return std::optional<M>(M(0));
  std::optional<M> l = M(1);
  if (*l > *lim) return std::optional<M>();
  for (const auto& x : v) {
    l = detail::lcm_m(*l, detail::uabs(detail::cv<T>(x)), lim);
    if (!l) return l;
  }
  return l;
}
/// 各 i について v[i] だけを除いた gcd の列を返す（1 要素なら [0]）。O(n log U)
template <typename R = void, typename V = detail::elem_default_t<R>>
auto gcd_except_each(const std::vector<V>& v) {
  using T = detail::select_t<R, V>;
  using M = detail::mag_t<T>;
  const std::size_t n = v.size();
  std::vector<M> suf(n + 1, M(0)), res(n, M(0));
  for (std::size_t i = n; i-- > 0;) suf[i] = detail::gcd_m(suf[i + 1], detail::uabs(detail::cv<T>(v[i])));
  M pre(0);
  for (std::size_t i = 0; i < n; i++) {
    res[i] = detail::gcd_m(pre, suf[i + 1]);
    pre = detail::gcd_m(std::move(pre), detail::uabs(detail::cv<T>(v[i])));
  }
  return res;
}

/// ax ≡ 1 (mod m) の最小非負解を返す（無ければ nullopt、m = 1 は 0）。m > 0、省略時 998244353。O(log U)
template <typename R = void, typename A, typename B = long long>
std::optional<detail::select_t<R, A, B>> inv_mod(const A& a, const B& m = 998244353) {
  using T = detail::select_t<R, A, B>;
  using M = detail::mag_t<T>;
  const T tm = detail::cv<T>(m);
  assert(tm > T(0));
  const M mm = detail::uabs(tm), am = detail::mod_m(detail::cv<T>(a), mm);
  if (mm == M(1)) return T(0);
  if (detail::gcd_m(am, mm) != M(1)) return std::nullopt;
  return detail::from_mag<T>(false, detail::inv_m(am, mm));
}
/// ax ≡ b (mod m) の全解 {x0, period}（x = x0 + k·period）を返す（無ければ nullopt）。m > 0。O(log U)
template <typename R = void, typename A, typename B, typename C>
std::optional<Congruence<detail::select_t<R, A, B, C>>> linear_congruence(const A& a, const B& b, const C& m) {
  using T = detail::select_t<R, A, B, C>;
  using M = detail::mag_t<T>;
  const T tm = detail::cv<T>(m);
  assert(tm > T(0));
  const M mm = detail::uabs(tm), am = detail::mod_m(detail::cv<T>(a), mm), bm = detail::mod_m(detail::cv<T>(b), mm);
  const M g = detail::gcd_m(am, mm);
  if (bm % g != M(0)) return std::nullopt;
  const M period = mm / g;
  if (period == M(1)) return Congruence<T>{T(0), T(1)};
  const M x0 = detail::mul_mod(M(bm / g), detail::inv_m(M(am / g), period), period);
  return Congruence<T>{detail::from_mag<T>(false, x0), detail::from_mag<T>(false, period)};
}
/// 閉区間 [L, R] で x ≡ r (mod m) となる x の個数を返す（m > 0、L > R は 0）。O(1)
template <typename R0 = void, typename A, typename B, typename C, typename D>
detail::select_t<R0, A, B, C, D> count_congruent(const A& L, const B& R, const C& r, const D& m) {
  using T = detail::select_t<R0, A, B, C, D>;
  using M = detail::mag_t<T>;
  const T tl = detail::cv<T>(L), tr = detail::cv<T>(R), tm = detail::cv<T>(m);
  assert(tm > T(0));
  if (tl > tr) return T(0);
  const M mm = detail::uabs(tm), rm = detail::mod_m(detail::cv<T>(r), mm), lm = detail::mod_m(tl, mm);
  const M d = rm >= lm ? M(rm - lm) : M(rm + (mm - lm));  // L + d が L 以上で最初の解
  M len;                                                   // R − L（L − 1 などの中間値は作らない）
  if constexpr (detail::big_v<T>) len = tr - tl;
  else len = static_cast<M>(static_cast<M>(tr) - static_cast<M>(tl));
  if (len < d) return T(0);
  const M q = (len - d) / mm;
  if constexpr (!detail::big_v<T>) assert(static_cast<detail::u128>(q) < static_cast<detail::u128>(detail::max_v<T>()));
  return detail::from_mag<T>(false, q) + T(1);
}
/// ax + by = c を満たす整数点 (x, y) を [xl, xr] × [yl, yr] で数える（係数は負や 0 も可）。O(log U)
template <typename R = void, typename A, typename B, typename C, typename X1, typename X2, typename Y1, typename Y2>
detail::select_t<R, A, B, C, X1, X2, Y1, Y2> count_diophantine(const A& a, const B& b, const C& c, const X1& xl,
                                                                 const X2& xr, const Y1& yl, const Y2& yr) {
  using T = detail::select_t<R, A, B, C, X1, X2, Y1, Y2>;
  using S = detail::wide_t<T>;
  const S sa = detail::cv<S>(detail::cv<T>(a)), sb = detail::cv<S>(detail::cv<T>(b)), sc = detail::cv<S>(detail::cv<T>(c));
  const S x1 = detail::cv<S>(detail::cv<T>(xl)), x2 = detail::cv<S>(detail::cv<T>(xr));
  const S y1 = detail::cv<S>(detail::cv<T>(yl)), y2 = detail::cv<S>(detail::cv<T>(yr));
  if (x1 > x2 || y1 > y2) return T(0);
  const S lx = x2 - x1 + S(1), ly = y2 - y1 + S(1);
  if (sa == S(0) && sb == S(0)) {
    if (sc != S(0)) return T(0);
    if constexpr (!detail::big_v<T>) assert(lx <= static_cast<S>(detail::max_v<T>()) / ly);
    return detail::narrow_s<T>(S(lx * ly));
  }
  if (sa == S(0) || sb == S(0)) {  // 片方の変数だけが決まる
    const S& k = sa == S(0) ? sb : sa;
    auto [v, rem] = detail::qr(sc, k);
    if (rem != S(0)) return T(0);
    const bool in = sa == S(0) ? (y1 <= v && v <= y2) : (x1 <= v && v <= x2);
    return in ? detail::narrow_s<T>(sa == S(0) ? lx : ly) : T(0);
  }
  auto e = detail::ext_m(detail::uabs(sa), detail::uabs(sb));
  const S g = detail::cv<S>(e.g);
  S ex = detail::cv<S>(e.x), ey = detail::cv<S>(e.y);
  if (detail::neg(sa)) ex = -ex;
  if (detail::neg(sb)) ey = -ey;
  auto [cg, cr] = detail::qr(sc, g);
  if (cr != S(0)) return T(0);
  // x = x0 + t p、y = y0 + t q（p > 0）
  const S x0 = ex * cg, y0 = ey * cg;
  S p = sb / g, q = -(sa / g);
  if (detail::neg(p)) p = -p, q = -q;
  S lo = detail::sceil(S(x1 - x0), p), hi = detail::sfloor(S(x2 - x0), p);
  S ylo = detail::neg(q) ? detail::sceil(S(y2 - y0), q) : detail::sceil(S(y1 - y0), q);
  S yhi = detail::neg(q) ? detail::sfloor(S(y1 - y0), q) : detail::sfloor(S(y2 - y0), q);
  if (ylo > lo) lo = ylo;
  if (yhi < hi) hi = yhi;
  if (hi < lo) return T(0);
  return detail::narrow_s<T>(S(hi - lo + S(1)));
}
/// a^e mod m の最小非負剰余を返す（e ≥ 0、m > 0、省略時 998244353。0^0 = 1 mod m）。O(log(e + 2)) 回の剰余乗算
template <typename R = void, typename A, typename E, typename B = long long>
detail::select_t<R, A, B> pow_mod(const A& a, const E& e, const B& m = 998244353) {
  using T = detail::select_t<R, A, B>;
  using M = detail::mag_t<T>;
  const T tm = detail::cv<T>(m);
  assert(tm > T(0) && !detail::neg(e));
  const M mm = detail::uabs(tm);
  if (mm == M(1)) return T(0);
  M base = detail::mod_m(detail::cv<T>(a), mm), r(1);
  if constexpr (detail::big_v<E>) {
    E k = e;
    while (k.sign() > 0) {
      auto [h, bit] = divmod(k, E(2));
      if (!bit.is_zero()) r = detail::mul_mod(r, base, mm);
      k = std::move(h);
      if (k.sign() > 0) base = detail::mul_mod(base, base, mm);
    }
  } else {
    static_assert(detail::kind<E>() >= 0 && detail::kind<E>() <= 5, "euclid::pow_mod: 指数は整数型");
    detail::u128 k = static_cast<detail::u128>(e);
    for (; k; k >>= 1) {
      if (k & 1) r = detail::mul_mod(r, base, mm);
      if (k > 1) base = detail::mul_mod(base, base, mm);
    }
  }
  return detail::from_mag<T>(false, r);
}
/// ax + by = c（a, b > 0）の一般解 {x0, y0, dx, dy}（0 ≤ x0 < dx）を返す（無ければ nullopt）。O(log U)
template <typename R = void, typename A, typename B, typename C>
std::optional<LinearSolution<detail::select_t<R, A, B, C>>> linear_diophantine(const A& a, const B& b, const C& c) {
  using T = detail::select_t<R, A, B, C>;
  using S = detail::wide_t<T>;
  const S sa = detail::cv<S>(detail::cv<T>(a)), sb = detail::cv<S>(detail::cv<T>(b)), sc = detail::cv<S>(detail::cv<T>(c));
  assert(sa > S(0) && sb > S(0));
  auto e = detail::ext_m(detail::uabs(sa), detail::uabs(sb));
  const S g = detail::cv<S>(e.g);
  auto [cg, cr] = detail::qr(sc, g);
  if (cr != S(0)) return std::nullopt;
  const S dx = sb / g, dy = sa / g;
  S x0 = detail::cv<S>(e.x) * cg % dx;
  if (detail::neg(x0)) x0 = x0 + dx;
  const S y0 = (sc - sa * x0) / sb;
  return LinearSolution<T>{detail::narrow_s<T>(x0), detail::narrow_s<T>(y0), detail::narrow_s<T>(dx), detail::narrow_s<T>(dy)};
}
/// x ≡ r[i] (mod m[i]) をまとめた {x, lcm}（0 ≤ x < lcm）を返す（矛盾なら nullopt、空は {0, 1}）。法は互いに素でなくてよい。O(q log U)
template <typename R = void, typename A = detail::elem_default_t<R>, typename B = A>
std::optional<std::pair<detail::select_t<R, A, B>, detail::select_t<R, A, B>>> crt(const std::vector<A>& r,
                                                                                   const std::vector<B>& m) {
  using T = detail::select_t<R, A, B>;
  using M = detail::mag_t<T>;
  assert(r.size() == m.size());
  M x(0), L(1);
  for (std::size_t i = 0; i < r.size(); i++) {
    const T tm = detail::cv<T>(m[i]);
    assert(tm > T(0));
    const M mi = detail::uabs(tm), ri = detail::mod_m(detail::cv<T>(r[i]), mi);
    const M g = detail::gcd_m(L, mi);
    if (x % g != ri % g) return std::nullopt;
    const M mg = mi / g;
    if (mg == M(1)) continue;
    const M xm = x % mi;
    const M dm = ri >= xm ? M(ri - xm) : M(ri + (mi - xm));  // ≡ ri − x (mod mi)、g の倍数
    const M t = detail::mul_mod(M(dm / g % mg), detail::inv_m(M(L / g % mg), mg), mg);
    const M nl = detail::mul_u(L, mg);  // 新しい周期が型に収まることを先に確かめる
    x = x + L * t;                      // < L · mg
    L = nl;
  }
  return std::make_pair(detail::from_mag<T>(false, x), detail::from_mag<T>(false, L));
}

}  // namespace euclid
}  // namespace amentorimaru
// END cpp/include/math/euclid.hpp
