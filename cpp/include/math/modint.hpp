#pragma once
// BEGIN https://github.com/amentorimaru/library/blob/main/cpp/include/math/modint.hpp

// MOD-01 固定 modint / MOD-02 任意 modint
//
// - StaticModInt<M = 998244353>  コンパイル時の法 M（1 <= M < 2^31）。StaticModInt<> は modint998244353 と同じ型。
//   modint998244353、modint1000000007 と、NTT 用に登録した法の別名（modint924844033 の形。754974721、167772161、
//   469762049、924844033、1012924417、1004535809、880803841、943718401、120586241、1224736769、2013265921、1000000009）を用意
// - DynamicModInt<ID>  実行時の法。DynamicModInt<ID>::set_mod(m)（1 <= m < 2^31）を先に呼ぶ。modint は ID = -1
// 共通  long long から構築（負も可）、val()、+ - * / と複合代入、単項 -、==、!=、pow(k)（k >= 0）、
//       inv()（val と法が互いに素であること。素数でない法でも可）、mod()、<< と >>。
//       四則は O(1)、除算と inv は O(log mod)

#include <cassert>
#include <cstdint>
#include <istream>
#include <ostream>
#include <tuple>
#include <utility>

namespace amentorimaru {
namespace detail {
// a の逆元（mod m）。gcd(a, m) = 1 が前提
inline long long inv_mod(long long a, long long m) {
  long long b = m, x = 1, y = 0;
  while (b) {
    long long q = a / b;
    std::tie(a, b) = std::make_pair(b, a - q * b);
    std::tie(x, y) = std::make_pair(y, x - q * y);
  }
  assert(a == 1);
  x %= m;
  return x < 0 ? x + m : x;
}
}  // namespace detail

template <typename Derived>
struct ModIntBase {
  using u32 = std::uint32_t;
  using u64 = std::uint64_t;
  u32 v = 0;

  static Derived raw(u32 x) {
    Derived r;
    r.v = x;
    return r;
  }
  u32 val() const { return v; }
  Derived& self() { return static_cast<Derived&>(*this); }
  const Derived& self() const { return static_cast<const Derived&>(*this); }

  Derived& operator+=(const Derived& b) {
    v += b.v;
    if (v >= Derived::mod()) v -= Derived::mod();
    return self();
  }
  Derived& operator-=(const Derived& b) {
    v += Derived::mod() - b.v;
    if (v >= Derived::mod()) v -= Derived::mod();
    return self();
  }
  Derived& operator*=(const Derived& b) {
    v = static_cast<u32>(static_cast<u64>(v) * b.v % Derived::mod());
    return self();
  }
  Derived& operator/=(const Derived& b) { return self() *= b.inv(); }
  Derived operator-() const { return raw(v ? Derived::mod() - v : 0); }
  Derived operator+() const { return self(); }
  Derived& operator++() { return self() += raw(1 % Derived::mod()); }
  Derived& operator--() { return self() -= raw(1 % Derived::mod()); }
  friend Derived operator+(Derived a, const Derived& b) { return a += b; }
  friend Derived operator-(Derived a, const Derived& b) { return a -= b; }
  friend Derived operator*(Derived a, const Derived& b) { return a *= b; }
  friend Derived operator/(Derived a, const Derived& b) { return a /= b; }
  friend bool operator==(const Derived& a, const Derived& b) { return a.v == b.v; }
  friend bool operator!=(const Derived& a, const Derived& b) { return a.v != b.v; }

  Derived pow(u64 k) const {
    Derived r = raw(1 % Derived::mod()), x = self();
    for (; k; k >>= 1, x *= x)
      if (k & 1) r *= x;
    return r;
  }
  Derived inv() const { return raw(static_cast<u32>(detail::inv_mod(v, Derived::mod()))); }

  friend std::ostream& operator<<(std::ostream& os, const Derived& x) { return os << x.v; }
  friend std::istream& operator>>(std::istream& is, Derived& x) {
    long long t;
    is >> t;
    x = Derived(t);
    return is;
  }
};

template <std::uint32_t M = 998244353>
struct StaticModInt : ModIntBase<StaticModInt<M>> {
  static_assert(1 <= M && M < (1u << 31));
  static constexpr std::uint32_t mod() { return M; }
  StaticModInt() = default;
  StaticModInt(long long x) {  // NOLINT
    long long r = x % static_cast<long long>(M);
    this->v = static_cast<std::uint32_t>(r < 0 ? r + M : r);
  }
};

template <int ID>
struct DynamicModInt : ModIntBase<DynamicModInt<ID>> {
  static std::uint32_t& mod_ref() {
    static std::uint32_t m = 998244353;
    return m;
  }
  static std::uint32_t mod() { return mod_ref(); }
  static void set_mod(long long m) {
    assert(1 <= m && m < (1LL << 31));
    mod_ref() = static_cast<std::uint32_t>(m);
  }
  DynamicModInt() = default;
  DynamicModInt(long long x) {  // NOLINT
    long long M = mod(), r = x % M;
    this->v = static_cast<std::uint32_t>(r < 0 ? r + M : r);
  }
};

using modint998244353 = StaticModInt<998244353>;
using modint1000000007 = StaticModInt<1000000007>;
// NTT 用に登録した法（math/ntt_primes.hpp）の別名。別名だけなので NTT 本体は引き込まない
using modint754974721 = StaticModInt<754974721>;
using modint167772161 = StaticModInt<167772161>;
using modint469762049 = StaticModInt<469762049>;
using modint924844033 = StaticModInt<924844033>;
using modint1012924417 = StaticModInt<1012924417>;
using modint1004535809 = StaticModInt<1004535809>;
using modint880803841 = StaticModInt<880803841>;
using modint943718401 = StaticModInt<943718401>;
using modint120586241 = StaticModInt<120586241>;
using modint1224736769 = StaticModInt<1224736769>;
using modint2013265921 = StaticModInt<2013265921>;
using modint1000000009 = StaticModInt<1000000009>;
using modint = DynamicModInt<-1>;

}  // namespace amentorimaru
// END cpp/include/math/modint.hpp
