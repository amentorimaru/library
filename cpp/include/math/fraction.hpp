#pragma once
// BEGIN https://github.com/amentorimaru/library/blob/main/cpp/include/math/fraction.hpp

// INT-13 有理数（分数）Fraction<T>
//
// 分子 num、分母 den > 0 の既約分数。0 は 0/1。T は符号付き整数（int、long long、__int128）。
// 型の既定: T = long long。Fraction(3, 4) のように整数から推論すると long long
// （128 bit の整数からは __int128）。
//
// - Fraction(n)、Fraction(n, d)  d != 0。符号は分子へ寄せ、gcd で約分する。O(log)
// - 四則 + - * /（÷0 は assert）、単項 -、複合代入、++ --。整数との混在可（整数は n/1 に変換）
//   符号と絶対値（符号なし 128 bit）に分け、約分してから掛け、最後に符号を戻して T に格納する。
//   約分後の値が T に収まらない場合（__int128 で途中の積が 128 bit を超える場合も）は assert で止める。
//   NDEBUG では検査しないので、結果が T に収まることが前提。T の最小値も、約分すれば表せる結果なら扱える。O(log)
// - 比較 == != < <= > >=  丸めずに比較する。64 bit 以下は 128 bit の交差乗算、__int128 は連分数で O(log)
// - inv()（0 は不可）、abs(x)、単項 -  結果が T に収まらない場合（分子が最小値のときなど）は assert
// - floor() / ceil() / round_half_up()（T を返す。答えが T に収まれば常に正しい）、sign()
// - pow(x, e)（e < 0 は逆数のべき。e = LLONG_MIN も可）
// - to<F>() / explicit operator double・long double  浮動小数点への変換
// - mediant(a, b)  (a.num + b.num) / (a.den + b.den)
// - 入出力  << は "n/d"（den = 1 でも "n/1"）。to_string(x, true) は den = 1 のとき "n"。
//   >> は "n" または "n/d" の 1 語を読む
// - std::hash<Fraction<T>> を定義（unordered_map のキーにできる）
// - 幾何（geometry.hpp）の座標にすると整数版と同じ厳密な経路で判定する（sgn・外積・偏角ソート）
//
// 互換：math/integer.hpp の Rational は Fraction<long long> の別名。

#include <cassert>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <istream>
#include <limits>
#include <ostream>
#include <string>
#include <type_traits>
#include <utility>

namespace amentorimaru {

namespace fraction_detail {
template <typename T>
inline constexpr bool signed_int_v = (std::is_integral_v<T> && std::is_signed_v<T>) || std::is_same_v<T, __int128>;
template <typename T>
using wide_t = std::conditional_t<(sizeof(T) <= 8), __int128, T>;
using u128 = unsigned __int128;
// |x| を符号なしで（最小値でもあふれない）
template <typename W>
constexpr unsigned __int128 uabs(W x) {
  return x < 0 ? static_cast<unsigned __int128>(0) - static_cast<unsigned __int128>(x) : static_cast<unsigned __int128>(x);
}
constexpr unsigned __int128 ugcd(unsigned __int128 a, unsigned __int128 b) {
  while (b) {
    a %= b;
    std::swap(a, b);
  }
  return a;
}
// 128 bit を超えたら assert（NDEBUG では折り返す。符号なしなので未定義動作にはならない）
constexpr u128 mul_u(u128 a, u128 b) {
  u128 r = 0;
  [[maybe_unused]] const bool over = __builtin_mul_overflow(a, b, &r);
  assert(!over);
  return r;
}
constexpr u128 add_u(u128 a, u128 b) {
  u128 r = 0;
  [[maybe_unused]] const bool over = __builtin_add_overflow(a, b, &r);
  assert(!over);
  return r;
}
// (−1)^na·ma + (−1)^nb·mb を符号と絶対値で返す
constexpr std::pair<bool, u128> add_signed(bool na, u128 ma, bool nb, u128 mb) {
  if (na == nb) return {na, add_u(ma, mb)};
  if (ma >= mb) return {na, ma - mb};
  return {nb, mb - ma};
}
// 推論の既定：128 bit の整数は __int128、それ以外は long long
template <typename U>
using deduce_t = std::conditional_t<(sizeof(U) > 8), __int128, long long>;
}  // namespace fraction_detail

/// 有理数（分母が正の既約分数）。T は int・long long・__int128
template <typename T = long long>
struct Fraction {
  static_assert(fraction_detail::signed_int_v<T>, "Fraction<T>: T は符号付き整数");
  using value_type = T;
  using W = fraction_detail::wide_t<T>;
  using u128 = fraction_detail::u128;
  /// 分子と分母（den > 0、既約）
  T num = 0, den = 1;

  /// 0 を作る
  constexpr Fraction() = default;
  /// 整数 n を作る（暗黙変換）。O(1)
  constexpr Fraction(T n) : num(n), den(1) {}  // NOLINT（整数からの暗黙変換）
  /// n / d（d != 0）を約分して作る。O(log)
  constexpr Fraction(T n, T d) {
    assert(d != 0);
    *this = make(static_cast<W>(n), static_cast<W>(d));
  }
  // num・den を直接書き換えた後に既約・分母正へ戻す
  /// num・den を直接書き換えた後に既約に戻す。O(log)
  constexpr void normalize() { *this = make(static_cast<W>(num), static_cast<W>(den)); }

  // 既約でないかもしれない n / d（d != 0）から作る。結果が T に収まることを assert
  static constexpr Fraction make(W n, W d) {
    assert(d != 0);
    return from_parts((n < 0) != (d < 0), fraction_detail::uabs(n), fraction_detail::uabs(d));
  }
  // (−1)^neg · n / d（d != 0、既約でなくてよい）。約分してから符号を戻し、T に収まることを assert
  static constexpr Fraction from_parts(bool neg, u128 n, u128 d) {
    assert(d != 0);
    if (n == 0) return Fraction();
    const u128 g = fraction_detail::ugcd(n, d);
    return raw(fit(neg, n / g), fit(false, d / g));
  }
  // 既約・分母正を呼び出し側が保証するとき
  static constexpr Fraction raw(T n, T d) {
    Fraction r;
    r.num = n, r.den = d;
    return r;
  }

  /// 逆数を返す（0 は不可。分子が T の最小値なら表せないので assert）。O(1)
  constexpr Fraction inv() const {
    assert(num != 0);
    return raw(fit(num < 0, static_cast<u128>(den)), fit(false, fraction_detail::uabs(num)));
  }
  /// 符号 −1 / 0 / 1 を返す。O(1)
  constexpr int sign() const { return num < 0 ? -1 : num > 0 ? 1 : 0; }
  /// ⌊x⌋ を返す。O(1)
  constexpr T floor() const {
    T q = num / den;
    return (num % den != 0 && num < 0) ? q - 1 : q;
  }
  /// ⌈x⌉ を返す。O(1)
  constexpr T ceil() const {
    T q = num / den;
    return (num % den != 0 && num > 0) ? q + 1 : q;
  }
  // 最も近い整数（ちょうど半分は大きい側）。⌊x + 1/2⌋ を商と余りで求め、途中であふれない
  /// 最も近い整数（半分は大きい側）を返す。O(1)
  constexpr T round_half_up() const {
    T r = num % den;
    if (r < 0) r += den;  // 0 ≤ r < den
    const T q = floor();
    return r >= den - r ? q + 1 : q;  // 2r ≥ den を 2r を作らずに判定
  }
  /// 浮動小数点型 F に変換する。O(1)
  template <typename F>
  constexpr F to() const {
    return static_cast<F>(num) / static_cast<F>(den);
  }
  explicit constexpr operator double() const { return to<double>(); }
  explicit constexpr operator long double() const { return to<long double>(); }

  constexpr Fraction operator+() const { return *this; }
  constexpr Fraction operator-() const { return raw(fit(num > 0, fraction_detail::uabs(num)), den); }

  /// 四則 + − * /（整数と混在可。約分後の結果が T に収まらなければ assert、NDEBUG では収まることが前提）。O(log)
  friend constexpr Fraction operator+(const Fraction& a, const Fraction& b) { return add(a, b, false); }
  friend constexpr Fraction operator-(const Fraction& a, const Fraction& b) { return add(a, b, true); }
  friend constexpr Fraction operator*(const Fraction& a, const Fraction& b) {
    if (a.num == 0 || b.num == 0) return Fraction();
    // 交差して約分してから掛ける：(a/g1)(c/g2) / ((b/g2)(d/g1))
    return mul_parts((a.num < 0) != (b.num < 0), fraction_detail::uabs(a.num), static_cast<u128>(a.den),
                     fraction_detail::uabs(b.num), static_cast<u128>(b.den));
  }
  // 逆数を T に格納せずに掛ける（a / T の最小値 なども約分後に表せれば扱える）
  friend constexpr Fraction operator/(const Fraction& a, const Fraction& b) {
    assert(b.num != 0);
    if (a.num == 0) return Fraction();
    return mul_parts((a.num < 0) != (b.num < 0), fraction_detail::uabs(a.num), static_cast<u128>(a.den),
                     static_cast<u128>(b.den), fraction_detail::uabs(b.num));
  }

  constexpr Fraction& operator+=(const Fraction& b) { return *this = *this + b; }
  constexpr Fraction& operator-=(const Fraction& b) { return *this = *this - b; }
  constexpr Fraction& operator*=(const Fraction& b) { return *this = *this * b; }
  constexpr Fraction& operator/=(const Fraction& b) { return *this = *this / b; }
  constexpr Fraction& operator++() {
    const auto [neg, m] = fraction_detail::add_signed(num < 0, fraction_detail::uabs(num), false, static_cast<u128>(den));
    num = fit(neg, m);
    return *this;
  }
  constexpr Fraction& operator--() {
    const auto [neg, m] = fraction_detail::add_signed(num < 0, fraction_detail::uabs(num), true, static_cast<u128>(den));
    num = fit(neg, m);
    return *this;
  }
  constexpr Fraction operator++(int) {
    Fraction r = *this;
    ++*this;
    return r;
  }
  constexpr Fraction operator--(int) {
    Fraction r = *this;
    --*this;
    return r;
  }

  /// 比較 == != < <= > >=（丸めない）。O(1)（__int128 は O(log)）
  friend constexpr bool operator==(const Fraction& a, const Fraction& b) { return a.num == b.num && a.den == b.den; }
  friend constexpr bool operator!=(const Fraction& a, const Fraction& b) { return !(a == b); }
  friend constexpr bool operator<(const Fraction& a, const Fraction& b) { return compare(a, b) < 0; }
  friend constexpr bool operator>(const Fraction& a, const Fraction& b) { return compare(a, b) > 0; }
  friend constexpr bool operator<=(const Fraction& a, const Fraction& b) { return compare(a, b) <= 0; }
  friend constexpr bool operator>=(const Fraction& a, const Fraction& b) { return compare(a, b) >= 0; }

  /// 絶対値を返す（分子が T の最小値なら表せないので assert）。O(1)
  friend constexpr Fraction abs(const Fraction& a) { return raw(fit(false, fraction_detail::uabs(a.num)), a.den); }
  /// x^e を返す（e < 0 は逆数のべき。e = LLONG_MIN も可）。O(log |e|)
  friend constexpr Fraction pow(Fraction a, long long e) {
    // 指数は符号なしで持つ（e = LLONG_MIN の符号反転を避ける）
    unsigned long long u = e < 0 ? 0ULL - static_cast<unsigned long long>(e) : static_cast<unsigned long long>(e);
    if (e < 0) a = a.inv();
    Fraction r(1);
    for (; u; u >>= 1) {
      if (u & 1) r *= a;
      if (u > 1) a *= a;
    }
    return r;
  }
  /// (a.num + b.num) / (a.den + b.den) を返す。O(log)
  friend constexpr Fraction mediant(const Fraction& a, const Fraction& b) {
    const auto [neg, n] = fraction_detail::add_signed(a.num < 0, fraction_detail::uabs(a.num), b.num < 0, fraction_detail::uabs(b.num));
    return from_parts(neg, n, fraction_detail::add_u(static_cast<u128>(a.den), static_cast<u128>(b.den)));
  }

  // -1 / 0 / 1
  /// a と b を比べて −1 / 0 / 1 を返す。O(1)（__int128 は O(log)）
  friend constexpr int compare(const Fraction& a, const Fraction& b) {
    if constexpr (sizeof(T) <= 8) {
      const W l = static_cast<W>(a.num) * b.den, r = static_cast<W>(b.num) * a.den;
      return l < r ? -1 : l > r ? 1 : 0;
    } else {
      return compare_cf(a.num, a.den, b.num, b.den);
    }
  }

  /// "n/d" の文字列を返す（omit_one なら den = 1 で "n"）
  friend std::string to_string(const Fraction& a, bool omit_one = false) {
    std::string s = int_to_string(a.num);
    if (!omit_one || a.den != 1) s += '/' + int_to_string(a.den);
    return s;
  }
  /// "n/d" 形式で書く
  friend std::ostream& operator<<(std::ostream& os, const Fraction& a) { return os << to_string(a); }
  /// "n" か "n/d" の 1 語を読む
  friend std::istream& operator>>(std::istream& is, Fraction& a) {
    std::string s;
    if (!(is >> s)) return is;
    const std::size_t p = s.find('/');
    T n = parse(s.substr(0, p)), d = p == std::string::npos ? T(1) : parse(s.substr(p + 1));
    a = Fraction(n, d);
    return is;
  }

 private:
  // (−1)^neg · m を T に格納する。収まらなければ assert（m = |T の最小値| は neg のときだけ可）
  static constexpr T fit(bool neg, u128 m) {
    [[maybe_unused]] constexpr u128 mx = static_cast<u128>(std::numeric_limits<T>::max());
    assert(m <= mx + (neg ? 1 : 0));
    if (!neg) return static_cast<T>(m);
    if (m == 0) return T(0);
    return static_cast<T>(-static_cast<T>(m - 1) - 1);  // m = mx + 1 でも符号反転であふれない
  }
  // (−1)^neg · (an/ad)·(bn/bd)。an, bn > 0、ad, bd > 0。交差約分後に掛ける
  static constexpr Fraction mul_parts(bool neg, u128 an, u128 ad, u128 bn, u128 bd) {
    const u128 g1 = fraction_detail::ugcd(an, bd), g2 = fraction_detail::ugcd(bn, ad);
    const u128 n = fraction_detail::mul_u(an / g1, bn / g2), d = fraction_detail::mul_u(ad / g2, bd / g1);
    return raw(fit(neg, n), fit(false, d));
  }
  static constexpr Fraction add(const Fraction& a, const Fraction& b, bool minus) {
    // g = gcd(b, d)、n = a(d/g) ± c(b/g)、分母 (b/g) d。n と g の gcd でさらに約分する
    const u128 ad = static_cast<u128>(a.den), bdn = static_cast<u128>(b.den);
    const u128 g = fraction_detail::ugcd(ad, bdn);
    const u128 x = ad / g, y = bdn / g;
    const auto [neg, n] = fraction_detail::add_signed(a.num < 0, fraction_detail::mul_u(fraction_detail::uabs(a.num), y),
                                                       (b.num < 0) != minus, fraction_detail::mul_u(fraction_detail::uabs(b.num), x));
    if (n == 0) return Fraction();
    const u128 g2 = fraction_detail::ugcd(n, g);
    return raw(fit(neg, n / g2), fit(false, fraction_detail::mul_u(x, bdn / g2)));
  }
  // a/b と c/d（b, d > 0）を連分数で比べる（積を作らない）
  static constexpr int compare_cf(T a, T b, T c, T d) {
    int flip = 1;
    while (true) {
      T qa = a / b, ra = a % b, qc = c / d, rc = c % d;
      if (ra < 0) qa--, ra += b;
      if (rc < 0) qc--, rc += d;
      if (qa != qc) return qa < qc ? -flip : flip;
      if (ra == 0 || rc == 0) {
        if (ra == 0 && rc == 0) return 0;
        return ra == 0 ? -flip : flip;
      }
      // ra/b と rc/d の比較は b/ra と d/rc の比較の逆
      a = b, b = ra, c = d, d = rc, flip = -flip;
    }
  }
  static std::string int_to_string(T x) {
    if (x == 0) return "0";
    unsigned __int128 u = fraction_detail::uabs(x);
    std::string s;
    while (u) s += static_cast<char>('0' + static_cast<int>(u % 10)), u /= 10;
    if (x < 0) s += '-';
    return std::string(s.rbegin(), s.rend());
  }
  static T parse(const std::string& s) {
    std::size_t i = 0;
    bool neg = false;
    if (i < s.size() && (s[i] == '-' || s[i] == '+')) neg = s[i] == '-', i++;
    assert(i < s.size());
    u128 v = 0;  // 絶対値を符号なしで蓄積する（最小値も読める）
    for (; i < s.size(); i++) {
      assert('0' <= s[i] && s[i] <= '9');
      v = fraction_detail::add_u(fraction_detail::mul_u(v, 10), static_cast<u128>(s[i] - '0'));
    }
    return fit(neg, v);
  }
};

// 推論ガイド（制約は付けない：付けると暗黙のガイド Fraction(T) -> Fraction<T> の方が特殊化されて選ばれる。
// Fraction(f)（f が Fraction）はコピー推論の候補が優先される）
template <typename U>
Fraction(U) -> Fraction<fraction_detail::deduce_t<U>>;
template <typename U>
Fraction(U, U) -> Fraction<fraction_detail::deduce_t<U>>;  // 暗黙のガイド Fraction(T, T) と同順位にして、こちらを優先させる
template <typename U, typename V>
Fraction(U, V) -> Fraction<fraction_detail::deduce_t<std::conditional_t<(sizeof(U) > sizeof(V)), U, V>>>;

}  // namespace amentorimaru

template <typename T>
struct std::hash<amentorimaru::Fraction<T>> {
  std::size_t operator()(const amentorimaru::Fraction<T>& a) const noexcept {
    auto mix = [](std::uint64_t x) {
      x += 0x9e3779b97f4a7c15ULL;
      x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
      x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
      return x ^ (x >> 31);
    };
    const auto n = static_cast<unsigned __int128>(a.num), d = static_cast<unsigned __int128>(a.den);
    std::uint64_t h = mix(static_cast<std::uint64_t>(n) ^ mix(static_cast<std::uint64_t>(n >> 64)));
    h = mix(h ^ static_cast<std::uint64_t>(d) ^ mix(static_cast<std::uint64_t>(d >> 64)));
    return static_cast<std::size_t>(h);
  }
};
// END cpp/include/math/fraction.hpp
