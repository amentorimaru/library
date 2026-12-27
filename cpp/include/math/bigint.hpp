#pragma once
// BEGIN https://github.com/amentorimaru/library/blob/main/cpp/include/math/bigint.hpp

// INT-14 BigInt（符号付き多倍長整数）
//
// - 整数型（int・long long・unsigned long long・__int128・unsigned __int128 など。bool は除く）から暗黙変換、
//   explicit BigInt(std::string)。文字列は省略可能な符号 + 1 桁以上の数字、
//   先頭ゼロ可。不正な文字列は assert。出力では余分なゼロと正符号を消す。-0 は 0。
// - 比較、単項 +/-、+ - * / % と複合代入。除算は非零の除数で商を 0 方向へ丸め、余りは被除数の符号
//   （-7 / 3 = -2、-7 % 3 = -1）。自己代入（a += a など）可。
// - divmod(a, b)  商と余り {q, r}（/ と % と同じ規則）を 1 回の除算で返す
// - to_string()、std::ostream <<、std::istream >>（空白区切りの 1 語）、is_zero()、sign()、abs()
// 絶対値を 10^9 進で下位から格納。n, m をブロック数として、変換・比較・加減算は O(n + m)、
// 乗算は筆算 O(nm)、両方が 64 ブロック以上なら Karatsuba O(n^1.59)（切替点は実測）。除算は Knuth の算法 D で O(m (n - m + 1))。

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <istream>
#include <ostream>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

namespace amentorimaru {

namespace bigint_detail {
template <typename I>
inline constexpr bool int_v = (std::is_integral_v<I> && !std::is_same_v<I, bool>) || std::is_same_v<I, __int128> ||
                              std::is_same_v<I, unsigned __int128>;
template <typename I>
inline constexpr bool signed_v = std::is_same_v<I, __int128> || (std::is_integral_v<I> && std::is_signed_v<I>);
}  // namespace bigint_detail

/// 符号付き多倍長整数（10^9 進）
struct BigInt {
  using u32 = std::uint32_t;
  using u64 = std::uint64_t;
  using i64 = std::int64_t;
  static constexpr u32 BASE = 1000000000u;
  static constexpr int DIGITS = 9;
#ifndef AMENTORIMARU_BIGINT_KARATSUBA
#define AMENTORIMARU_BIGINT_KARATSUBA 64
#endif
  static constexpr std::size_t KARATSUBA_THRESHOLD = AMENTORIMARU_BIGINT_KARATSUBA;  // 両方のブロック数がこれ以上なら Karatsuba

 private:
  bool neg = false;
  std::vector<u32> d;  // 絶対値。末尾（上位）に 0 を持たない。0 は空

  using Mag = std::vector<u32>;

  static void trim(Mag& a) {
    while (!a.empty() && a.back() == 0) a.pop_back();
  }

  static int cmp_mag(const Mag& a, const Mag& b) {
    if (a.size() != b.size()) return a.size() < b.size() ? -1 : 1;
    for (std::size_t i = a.size(); i-- > 0;) {
      if (a[i] != b[i]) return a[i] < b[i] ? -1 : 1;
    }
    return 0;
  }

  static Mag add_mag(const Mag& a, const Mag& b) {
    const Mag& x = a.size() >= b.size() ? a : b;
    const Mag& y = a.size() >= b.size() ? b : a;
    Mag r(x.size() + 1);
    u32 carry = 0;
    for (std::size_t i = 0; i < x.size(); i++) {
      u32 s = x[i] + (i < y.size() ? y[i] : 0) + carry;
      carry = s >= BASE;
      r[i] = carry ? s - BASE : s;
    }
    r[x.size()] = carry;
    trim(r);
    return r;
  }

  // a >= b が前提
  static Mag sub_mag(const Mag& a, const Mag& b) {
    Mag r(a.size());
    u32 borrow = 0;
    for (std::size_t i = 0; i < a.size(); i++) {
      u32 t = (i < b.size() ? b[i] : 0) + borrow;
      if (a[i] >= t) {
        r[i] = a[i] - t;
        borrow = 0;
      } else {
        r[i] = a[i] + BASE - t;
        borrow = 1;
      }
    }
    assert(borrow == 0);
    trim(r);
    return r;
  }

  static Mag mul_school(const Mag& x, const Mag& y) {
    if (x.empty() || y.empty()) return {};
    const Mag& a = x.size() <= y.size() ? x : y;  // 外側は短い方（桁上げ処理の回数を減らす）
    const Mag& b = x.size() <= y.size() ? y : x;
    std::vector<u64> acc(a.size() + b.size() + 1, 0);
    auto normalize = [&]() {
      u64 carry = 0;
      for (auto& e : acc) {
        e += carry;
        carry = e / BASE;
        e %= BASE;
      }
    };
    // 各位置は 1 行あたり積を 1 個受け取る。(10^9-1)^2 * 16 + 桁上げ < 2^64
    for (std::size_t i = 0; i < a.size(); i++) {
      const u64 ai = a[i];
      u64* row = acc.data() + i;
      for (std::size_t j = 0; j < b.size(); j++) row[j] += ai * b[j];
      if (i % 16 == 15) normalize();
    }
    normalize();
    Mag r(acc.size());
    for (std::size_t i = 0; i < acc.size(); i++) r[i] = static_cast<u32>(acc[i]);
    trim(r);
    return r;
  }

  static Mag shifted(const Mag& a, std::size_t k) {
    if (a.empty()) return {};
    Mag r(k, 0);
    r.insert(r.end(), a.begin(), a.end());
    return r;
  }

  static Mag slice(const Mag& a, std::size_t l, std::size_t r) {
    l = std::min(l, a.size());
    r = std::min(r, a.size());
    Mag s(a.begin() + static_cast<std::ptrdiff_t>(l), a.begin() + static_cast<std::ptrdiff_t>(r));
    trim(s);
    return s;
  }

  static Mag mul_mag(const Mag& a, const Mag& b) {
    if (std::min(a.size(), b.size()) < KARATSUBA_THRESHOLD) return mul_school(a, b);
    // 長さが偏る場合は短い側の長さで区切って足し合わせる
    if (a.size() * 2 < b.size() || b.size() * 2 < a.size()) {
      const Mag& s = a.size() < b.size() ? a : b;
      const Mag& l = a.size() < b.size() ? b : a;
      Mag r;
      for (std::size_t i = 0; i < l.size(); i += s.size()) {
        r = add_mag(r, shifted(mul_mag(s, slice(l, i, i + s.size())), i));
      }
      return r;
    }
    const std::size_t m = std::max(a.size(), b.size()) / 2;
    Mag a0 = slice(a, 0, m), a1 = slice(a, m, a.size());
    Mag b0 = slice(b, 0, m), b1 = slice(b, m, b.size());
    Mag z0 = mul_mag(a0, b0), z2 = mul_mag(a1, b1);
    Mag z1 = sub_mag(sub_mag(mul_mag(add_mag(a0, a1), add_mag(b0, b1)), z0), z2);
    return add_mag(add_mag(z0, shifted(z1, m)), shifted(z2, 2 * m));
  }

  static Mag mul_small(const Mag& a, u32 k) {
    Mag r(a.size() + 1);
    u64 carry = 0;
    for (std::size_t i = 0; i < a.size(); i++) {
      u64 t = static_cast<u64>(a[i]) * k + carry;
      r[i] = static_cast<u32>(t % BASE);
      carry = t / BASE;
    }
    r[a.size()] = static_cast<u32>(carry);
    trim(r);
    return r;
  }

  static Mag div_small(const Mag& a, u32 k, u32& rem) {
    Mag q(a.size());
    u64 r = 0;
    for (std::size_t i = a.size(); i-- > 0;) {
      u64 cur = r * BASE + a[i];
      q[i] = static_cast<u32>(cur / k);
      r = cur % k;
    }
    rem = static_cast<u32>(r);
    trim(q);
    return q;
  }

  // Knuth の算法 D。b は非零
  static void divmod_mag(const Mag& a, const Mag& b, Mag& q, Mag& r) {
    assert(!b.empty());
    if (cmp_mag(a, b) < 0) {
      q.clear();
      r = a;
      return;
    }
    if (b.size() == 1) {
      u32 rem;
      q = div_small(a, b[0], rem);
      r.clear();
      if (rem) r.push_back(rem);
      return;
    }
    const u32 norm = BASE / (b.back() + 1);
    Mag v = mul_small(b, norm);
    Mag un = mul_small(a, norm);
    const std::size_t n = v.size();
    std::vector<i64> u(un.begin(), un.end());
    u.resize(std::max(u.size(), a.size() + 1) + 1, 0);
    const std::size_t m = u.size() - n - 1;
    q.assign(m + 1, 0);
    const i64 B = BASE;
    const i64 vtop = v[n - 1], vsec = v[n - 2];
    for (std::size_t j = m + 1; j-- > 0;) {
      i64 num = u[j + n] * B + u[j + n - 1];
      i64 qhat = num / vtop, rhat = num % vtop;
      while (qhat >= B || qhat * vsec > rhat * B + u[j + n - 2]) {
        --qhat;
        rhat += vtop;
        if (rhat >= B) break;
      }
      i64 borrow = 0, carry = 0;
      for (std::size_t i = 0; i < n; i++) {
        i64 p = qhat * v[i] + carry;
        carry = p / B;
        i64 t = u[i + j] - p % B - borrow;
        borrow = t < 0;
        u[i + j] = borrow ? t + B : t;
      }
      i64 top = u[j + n] - carry - borrow;
      if (top < 0) {  // 引きすぎたので 1 回足し戻す
        --qhat;
        i64 c = 0;
        for (std::size_t i = 0; i < n; i++) {
          i64 s = u[i + j] + v[i] + c;
          c = s >= B;
          u[i + j] = c ? s - B : s;
        }
        top += c;
      }
      u[j + n] = top;
      q[j] = static_cast<u32>(qhat);
    }
    trim(q);
    Mag rn(n);
    for (std::size_t i = 0; i < n; i++) rn[i] = static_cast<u32>(u[i]);
    trim(rn);
    u32 rem;
    r = div_small(rn, norm, rem);
    assert(rem == 0);
  }

  static BigInt make(bool negative, Mag mag) {
    BigInt x;
    x.d = std::move(mag);
    trim(x.d);
    x.neg = negative && !x.d.empty();
    return x;
  }

  static BigInt add_signed(const BigInt& a, const BigInt& b, bool negate_b) {
    const bool bneg = negate_b ? !b.neg : b.neg;
    if (a.neg == bneg) return make(a.neg, add_mag(a.d, b.d));
    int c = cmp_mag(a.d, b.d);
    if (c == 0) return BigInt();
    if (c > 0) return make(a.neg, sub_mag(a.d, b.d));
    return make(bneg, sub_mag(b.d, a.d));
  }

 public:
  BigInt() = default;
  /// 整数型（128 bit まで、bool は除く）から作る（暗黙変換。long long を経由しない）。O(1)
  template <typename I, std::enable_if_t<bigint_detail::int_v<I>, int> = 0>
  BigInt(I v) {  // NOLINT: 暗黙変換を許す
    using U = unsigned __int128;
    U m = static_cast<U>(v);
    if constexpr (bigint_detail::signed_v<I>) {
      neg = v < 0;
      if (neg) m = U(0) - m;  // 符号拡張した 2 の補数から絶対値（最小値でもあふれない）
    }
    while (m) {
      d.push_back(static_cast<u32>(m % BASE));
      m /= BASE;
    }
  }
  /// 十進文字列（符号可、先頭ゼロ可）から作る。O(桁数)
  explicit BigInt(const std::string& s) {
    std::size_t p = 0;
    bool negative = false;
    if (p < s.size() && (s[p] == '+' || s[p] == '-')) negative = s[p++] == '-';
    assert(p < s.size());
    for (std::size_t i = p; i < s.size(); i++) assert('0' <= s[i] && s[i] <= '9');
    for (std::size_t end = s.size(); end > p;) {
      std::size_t begin = end >= p + DIGITS ? end - DIGITS : p;
      u32 x = 0;
      for (std::size_t i = begin; i < end; i++) x = x * 10 + static_cast<u32>(s[i] - '0');
      d.push_back(x);
      end = begin;
    }
    trim(d);
    neg = negative && !d.empty();
  }
  /// 十進文字列から作る。O(桁数)
  explicit BigInt(const char* s) : BigInt(std::string(s)) {}

  /// 0 か。O(1)
  bool is_zero() const { return d.empty(); }
  /// 符号 −1 / 0 / 1 を返す。O(1)
  int sign() const { return d.empty() ? 0 : (neg ? -1 : 1); }
  /// 絶対値を返す。O(n)
  BigInt abs() const { return make(false, d); }

  /// 十進文字列を返す。O(n)
  std::string to_string() const {
    if (d.empty()) return "0";
    std::string s = neg ? "-" : "";
    s += std::to_string(d.back());
    for (std::size_t i = d.size() - 1; i-- > 0;) {
      std::string t = std::to_string(d[i]);
      s.append(static_cast<std::size_t>(DIGITS) - t.size(), '0');
      s += t;
    }
    return s;
  }

  friend std::ostream& operator<<(std::ostream& os, const BigInt& x) { return os << x.to_string(); }
  friend std::istream& operator>>(std::istream& is, BigInt& x) {
    std::string s;
    if (is >> s) x = BigInt(s);
    return is;
  }

  /// a と b を比べて −1 / 0 / 1 を返す。O(n)
  friend int compare(const BigInt& a, const BigInt& b) {
    if (a.neg != b.neg) return a.neg ? -1 : 1;
    int c = cmp_mag(a.d, b.d);
    return a.neg ? -c : c;
  }
  friend bool operator==(const BigInt& a, const BigInt& b) { return a.neg == b.neg && a.d == b.d; }
  friend bool operator!=(const BigInt& a, const BigInt& b) { return !(a == b); }
  friend bool operator<(const BigInt& a, const BigInt& b) { return compare(a, b) < 0; }
  friend bool operator>(const BigInt& a, const BigInt& b) { return compare(a, b) > 0; }
  friend bool operator<=(const BigInt& a, const BigInt& b) { return compare(a, b) <= 0; }
  friend bool operator>=(const BigInt& a, const BigInt& b) { return compare(a, b) >= 0; }

  BigInt operator+() const { return *this; }
  BigInt operator-() const { return make(!neg, d); }

  /// 四則 + − * / %（商は 0 方向へ丸め、余りは被除数の符号）。加減 O(n + m)、乗算 O(nm)（大きいと Karatsuba O(n^1.59)）、除算 O(m(n − m + 1))
  friend BigInt operator+(const BigInt& a, const BigInt& b) { return add_signed(a, b, false); }
  friend BigInt operator-(const BigInt& a, const BigInt& b) { return add_signed(a, b, true); }
  friend BigInt operator*(const BigInt& a, const BigInt& b) { return make(a.neg != b.neg, mul_mag(a.d, b.d)); }
  friend BigInt operator/(const BigInt& a, const BigInt& b) {
    assert(!b.is_zero());
    Mag q, r;
    divmod_mag(a.d, b.d, q, r);
    return make(a.neg != b.neg, std::move(q));
  }
  friend BigInt operator%(const BigInt& a, const BigInt& b) {
    assert(!b.is_zero());
    Mag q, r;
    divmod_mag(a.d, b.d, q, r);
    return make(a.neg, std::move(r));
  }
  /// 商と余り {a / b, a % b}（0 方向へ丸め、余りは被除数の符号）を 1 回の除算で返す。O(m(n − m + 1))
  friend std::pair<BigInt, BigInt> divmod(const BigInt& a, const BigInt& b) {
    assert(!b.is_zero());
    Mag q, r;
    divmod_mag(a.d, b.d, q, r);
    return {make(a.neg != b.neg, std::move(q)), make(a.neg, std::move(r))};
  }

  BigInt& operator+=(const BigInt& b) { return *this = *this + b; }
  BigInt& operator-=(const BigInt& b) { return *this = *this - b; }
  BigInt& operator*=(const BigInt& b) { return *this = *this * b; }
  BigInt& operator/=(const BigInt& b) { return *this = *this / b; }
  BigInt& operator%=(const BigInt& b) { return *this = *this % b; }
};

}  // namespace amentorimaru
// END cpp/include/math/bigint.hpp
