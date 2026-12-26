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
//   T が 64 bit 以下なら中間は __int128 で計算し、結果が T に収まらなければ assert で止める。
//   __int128 のときも先に約分してから掛ける（a/b + c/d は g = gcd(b, d) で割ってから）が、
//   約分後の積が 128 bit を超えるかは検査しない。O(log)
// - 比較 == != < <= > >=  丸めずに比較する。64 bit 以下は 128 bit の交差乗算、__int128 は連分数で O(log)
// - inv()（0 は不可）、abs(x)、floor() / ceil() / round_half_up()（T を返す）、
//   pow(x, e)（e < 0 は逆数のべき）、sign()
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
    if (d < 0) n = -n, d = -d;
    const unsigned __int128 g = fraction_detail::ugcd(fraction_detail::uabs(n), static_cast<unsigned __int128>(d));
    if (g > 1) n /= static_cast<W>(g), d /= static_cast<W>(g);
    return raw(narrow(n), narrow(d));
  }
  // 既約・分母正を呼び出し側が保証するとき
  static constexpr Fraction raw(T n, T d) {
    Fraction r;
    r.num = n, r.den = d;
    return r;
  }

  /// 逆数を返す（0 は不可）。O(1)
  constexpr Fraction inv() const {
    assert(num != 0);
    return num < 0 ? raw(-den, -num) : raw(den, num);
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
  // 最も近い整数（ちょうど半分は大きい側）。⌊x + 1/2⌋
  /// 最も近い整数（半分は大きい側）を返す。O(1)
  constexpr T round_half_up() const { return (*this + raw(1, 2)).floor(); }
  /// 浮動小数点型 F に変換する。O(1)
  template <typename F>
  constexpr F to() const {
    return static_cast<F>(num) / static_cast<F>(den);
  }
  explicit constexpr operator double() const { return to<double>(); }
  explicit constexpr operator long double() const { return to<long double>(); }

  constexpr Fraction operator+() const { return *this; }
  constexpr Fraction operator-() const { return raw(-num, den); }

  /// 四則 + − * /（整数と混在可、結果が T に収まらなければ assert）。O(log)
  friend constexpr Fraction operator+(const Fraction& a, const Fraction& b) { return add(a, b, false); }
  friend constexpr Fraction operator-(const Fraction& a, const Fraction& b) { return add(a, b, true); }
  friend constexpr Fraction operator*(const Fraction& a, const Fraction& b) {
    if (a.num == 0 || b.num == 0) return Fraction();
    // 交差して約分してから掛ける：(a/g1)(c/g2) / ((b/g2)(d/g1))
    const W g1 = gcd_w(a.num, b.den), g2 = gcd_w(b.num, a.den);
    const W n = static_cast<W>(a.num / g1) * static_cast<W>(b.num / g2);
    const W d = static_cast<W>(a.den / g2) * static_cast<W>(b.den / g1);
    return raw(narrow(n), narrow(d));
  }
  friend constexpr Fraction operator/(const Fraction& a, const Fraction& b) { return a * b.inv(); }

  constexpr Fraction& operator+=(const Fraction& b) { return *this = *this + b; }
  constexpr Fraction& operator-=(const Fraction& b) { return *this = *this - b; }
  constexpr Fraction& operator*=(const Fraction& b) { return *this = *this * b; }
  constexpr Fraction& operator/=(const Fraction& b) { return *this = *this / b; }
  constexpr Fraction& operator++() {
    num = narrow(static_cast<W>(num) + static_cast<W>(den));
    return *this;
  }
  constexpr Fraction& operator--() {
    num = narrow(static_cast<W>(num) - static_cast<W>(den));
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

  /// 絶対値を返す。O(1)
  friend constexpr Fraction abs(const Fraction& a) { return a.num < 0 ? -a : a; }
  /// x^e を返す（e < 0 は逆数のべき）。O(log e)
  friend constexpr Fraction pow(Fraction a, long long e) {
    if (e < 0) a = a.inv(), e = -e;  // e = LLONG_MIN は不可
    Fraction r(1);
    for (; e; e >>= 1) {
      if (e & 1) r *= a;
      if (e > 1) a *= a;
    }
    return r;
  }
  /// (a.num + b.num) / (a.den + b.den) を返す。O(log)
  friend constexpr Fraction mediant(const Fraction& a, const Fraction& b) {
    return make(static_cast<W>(a.num) + static_cast<W>(b.num), static_cast<W>(a.den) + static_cast<W>(b.den));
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
  static constexpr T narrow(W x) {
    if constexpr (sizeof(T) < sizeof(W)) assert(std::numeric_limits<T>::min() <= x && x <= std::numeric_limits<T>::max());
    return static_cast<T>(x);
  }
  static constexpr W gcd_w(T a, T b) {  // 少なくとも一方は非零。結果は T に収まる（b > 0 で呼ぶ）
    return static_cast<W>(fraction_detail::ugcd(fraction_detail::uabs(a), fraction_detail::uabs(b)));
  }
  static constexpr Fraction add(const Fraction& a, const Fraction& b, bool minus) {
    // g = gcd(b, d)、n = a(d/g) ± c(b/g)、分母 (b/g) d。n と g の gcd でさらに約分する
    const W g = gcd_w(a.den, b.den);
    const W bd = a.den / g, dd = b.den / g;
    W n = static_cast<W>(a.num) * dd;
    const W m = static_cast<W>(b.num) * bd;
    n = minus ? n - m : n + m;
    if (n == 0) return Fraction();
    const W g2 = static_cast<W>(fraction_detail::ugcd(fraction_detail::uabs(n), static_cast<unsigned __int128>(g)));
    return raw(narrow(n / g2), narrow(bd * (b.den / g2)));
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
    W v = 0;
    for (; i < s.size(); i++) {
      assert('0' <= s[i] && s[i] <= '9');
      v = v * 10 + (s[i] - '0');
    }
    return narrow(neg ? -v : v);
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
