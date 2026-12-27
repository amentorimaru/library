#pragma once
// BEGIN https://github.com/amentorimaru/library/blob/main/cpp/include/bit/bitops.hpp

// BIT-13 ビット操作の関数（マクロの括弧忘れや 1 << i の int あふれを避ける）
//
// 整数型（int・long long・unsigned・__int128 など。bool は除く）をそのまま渡せる。符号付きは 2 の補数のビット列として扱う。
// ビット位置 i は 0 ≤ i < 型のビット幅（assert）。1 << i のような int のあふれは起きない（常に x の型で計算する）。
//
// - test_bit(x, i)  i ビット目が立っているか。set_bit / reset_bit / flip_bit / put_bit(x, i, v) は変えた値を返す
// - one_bit<T = long long>(i)  i ビット目だけ立った値（1LL << i の代わり）。low_mask<T = long long>(n)  下位 n ビット（0 ≤ n ≤ 幅。幅なら全ビット）
// - get_bits(x, l, r)  [l, r) ビットを取り出して下に詰めた値。set_bits(x, l, r, v)  [l, r) を v の下位ビットで置き換える
// - bit_count(x)（立っている数）、parity(x)（その偶奇）、lowest_bit(x) / highest_bit(x)（最下位・最上位の位置、0 なら −1）
// - lowest_bit_value(x)（x & −x）、bit_length(x)（最上位の位置 + 1、0 なら 0）、is_pow2(x)
// - floor_log2(x) / ceil_log2(x)（x ≥ 1）、floor_pow2(x)（x 以下の最大の 2 冪、0 なら 0）、ceil_pow2(x)（x 以上の最小の 2 冪）
// - is_subset(a, b)  a ⊆ b（a のビットがすべて b にある）。next_combination(x)  立つ数が同じで次に大きい値（Gosper）
// - reverse_bits(x, n)  下位 n ビットを反転した並びに。bit_positions(x)  立っている位置の昇順の列。to_binary(x, n)  下位 n ビットの文字列（上位が左）
// いずれも O(1)（bit_positions・to_binary は O(幅)）。標準の std::popcount などとは名前を変えている（using namespace std と併用できる）。

#include <cassert>
#include <string>
#include <type_traits>
#include <vector>

namespace amentorimaru {
namespace bitops_detail {
template <typename T>
inline constexpr bool int_v = (std::is_integral_v<T> && !std::is_same_v<T, bool>) || std::is_same_v<T, __int128> ||
                              std::is_same_v<T, unsigned __int128>;
template <typename T>
inline constexpr int width_v = static_cast<int>(sizeof(T) * 8);
// 同じ幅の符号なし型
template <typename T>
using u_t = std::conditional_t<
    (sizeof(T) > 8), unsigned __int128,
    std::conditional_t<(sizeof(T) > 4), unsigned long long, std::conditional_t<(sizeof(T) > 2), unsigned, std::conditional_t<(sizeof(T) > 1), unsigned short, unsigned char>>>>;
template <typename T>
constexpr u_t<T> to_u(T x) {
  static_assert(int_v<T>, "bitops: 整数型を渡す（bool は不可）");
  return static_cast<u_t<T>>(x);
}
template <typename U>
constexpr int ctz_u(U x) {  // x != 0
  if constexpr (sizeof(U) > 8) {
    const auto lo = static_cast<unsigned long long>(x);
    return lo ? __builtin_ctzll(lo) : 64 + __builtin_ctzll(static_cast<unsigned long long>(x >> 64));
  } else {
    return __builtin_ctzll(static_cast<unsigned long long>(x));
  }
}
template <typename U>
constexpr int top_u(U x) {  // x != 0
  if constexpr (sizeof(U) > 8) {
    const auto hi = static_cast<unsigned long long>(x >> 64);
    return hi ? 127 - __builtin_clzll(hi) : 63 - __builtin_clzll(static_cast<unsigned long long>(x));
  } else {
    return 63 - __builtin_clzll(static_cast<unsigned long long>(x));
  }
}
template <typename U>
constexpr int pop_u(U x) {
  if constexpr (sizeof(U) > 8) {
    return __builtin_popcountll(static_cast<unsigned long long>(x)) + __builtin_popcountll(static_cast<unsigned long long>(x >> 64));
  } else {
    return __builtin_popcountll(static_cast<unsigned long long>(x));
  }
}
template <typename T>
constexpr void check_pos([[maybe_unused]] int i) {
  assert(0 <= i && i < width_v<T>);
}
}  // namespace bitops_detail

/// x の i ビット目が立っているか。O(1)
template <typename T>
constexpr bool test_bit(T x, int i) {
  bitops_detail::check_pos<T>(i);
  return (bitops_detail::to_u(x) >> i & 1) != 0;
}
/// i ビット目だけが立った T の値を返す。O(1)
template <typename T = long long>
constexpr T one_bit(int i) {
  bitops_detail::check_pos<T>(i);
  return static_cast<T>(bitops_detail::u_t<T>(1) << i);
}
/// x の i ビット目を立てた値を返す。O(1)
template <typename T>
constexpr T set_bit(T x, int i) {
  return static_cast<T>(bitops_detail::to_u(x) | bitops_detail::to_u(one_bit<T>(i)));
}
/// x の i ビット目を下ろした値を返す。O(1)
template <typename T>
constexpr T reset_bit(T x, int i) {
  return static_cast<T>(bitops_detail::to_u(x) & ~bitops_detail::to_u(one_bit<T>(i)));
}
/// x の i ビット目を反転した値を返す。O(1)
template <typename T>
constexpr T flip_bit(T x, int i) {
  return static_cast<T>(bitops_detail::to_u(x) ^ bitops_detail::to_u(one_bit<T>(i)));
}
/// x の i ビット目を v にした値を返す。O(1)
template <typename T>
constexpr T put_bit(T x, int i, bool v) {
  return v ? set_bit(x, i) : reset_bit(x, i);
}
/// 下位 n ビットがすべて立った値を返す（0 ≤ n ≤ 幅）。O(1)
template <typename T = long long>
constexpr T low_mask(int n) {
  using U = bitops_detail::u_t<T>;
  assert(0 <= n && n <= bitops_detail::width_v<T>);
  return static_cast<T>(n == bitops_detail::width_v<T> ? ~U(0) : static_cast<U>((U(1) << n) - 1));
}
/// x の [l, r) ビットを取り出して下に詰めた値を返す。O(1)
template <typename T>
constexpr T get_bits(T x, int l, int r) {
  assert(0 <= l && l <= r && r <= bitops_detail::width_v<T>);
  if (l == r) return T(0);
  return static_cast<T>(static_cast<decltype(bitops_detail::to_u(x))>(bitops_detail::to_u(x) >> l) & bitops_detail::to_u(low_mask<T>(r - l)));
}
/// x の [l, r) ビットを v の下位 r − l ビットで置き換えた値を返す。O(1)
template <typename T, typename V>
constexpr T set_bits(T x, int l, int r, V v) {
  assert(0 <= l && l <= r && r <= bitops_detail::width_v<T>);
  if (l == r) return x;
  using U = bitops_detail::u_t<T>;
  const U m = static_cast<U>(bitops_detail::to_u(low_mask<T>(r - l)) << l);
  return static_cast<T>((bitops_detail::to_u(x) & ~m) | ((static_cast<U>(bitops_detail::to_u(v)) << l) & m));
}
/// 立っているビットの数を返す。O(1)
template <typename T>
constexpr int bit_count(T x) {
  return bitops_detail::pop_u(bitops_detail::to_u(x));
}
/// 立っているビットの数の偶奇（0 か 1）を返す。O(1)
template <typename T>
constexpr int parity(T x) {
  return bit_count(x) & 1;
}
/// 最下位の立っているビットの位置を返す（0 なら −1）。O(1)
template <typename T>
constexpr int lowest_bit(T x) {
  const auto u = bitops_detail::to_u(x);
  return u ? bitops_detail::ctz_u(u) : -1;
}
/// 最上位の立っているビットの位置を返す（0 なら −1）。O(1)
template <typename T>
constexpr int highest_bit(T x) {
  const auto u = bitops_detail::to_u(x);
  return u ? bitops_detail::top_u(u) : -1;
}
/// 最下位の立っているビットだけを残した値（x & −x）を返す。O(1)
template <typename T>
constexpr T lowest_bit_value(T x) {
  const auto u = bitops_detail::to_u(x);
  return static_cast<T>(u & static_cast<decltype(u)>(~u + 1));
}
/// 2 進の桁数（最上位の位置 + 1、0 なら 0）を返す。O(1)
template <typename T>
constexpr int bit_length(T x) {
  return highest_bit(x) + 1;
}
/// x が 2 の冪（1, 2, 4, …）か。負数は false。O(1)
template <typename T>
constexpr bool is_pow2(T x) {
  if constexpr (std::is_signed_v<T> || std::is_same_v<T, __int128>)
    if (x <= 0) return false;
  return x != 0 && bit_count(x) == 1;
}
/// ⌊log2 x⌋ を返す（x ≥ 1）。O(1)
template <typename T>
constexpr int floor_log2(T x) {
  assert(x > 0);
  return highest_bit(x);
}
/// ⌈log2 x⌉ を返す（x ≥ 1）。O(1)
template <typename T>
constexpr int ceil_log2(T x) {
  assert(x > 0);
  return x == 1 ? 0 : highest_bit(static_cast<T>(bitops_detail::to_u(x) - 1)) + 1;
}
/// x 以下の最大の 2 冪を返す（x ≤ 0 なら 0）。O(1)
template <typename T>
constexpr T floor_pow2(T x) {
  if constexpr (std::is_signed_v<T> || std::is_same_v<T, __int128>)
    if (x <= 0) return T(0);
  return x == 0 ? T(0) : one_bit<T>(highest_bit(x));
}
/// x 以上の最小の 2 冪を返す（x ≤ 1 なら 1。結果が型に収まること）。O(1)
template <typename T>
constexpr T ceil_pow2(T x) {
  if (x <= T(1)) return T(1);
  return one_bit<T>(ceil_log2(x));
}
/// a ⊆ b（a の立っているビットがすべて b にも立っている）か。O(1)
template <typename A, typename B>
constexpr bool is_subset(A a, B b) {
  return (bitops_detail::to_u(a) & ~static_cast<decltype(bitops_detail::to_u(a))>(bitops_detail::to_u(b))) == 0;
}
/// 立っているビットの数が同じで x より大きい最小の値を返す（Gosper。x > 0、結果が型に収まること）。O(1)
template <typename T>
constexpr T next_combination(T x) {
  using U = bitops_detail::u_t<T>;
  const U u = bitops_detail::to_u(x);
  assert(u != 0);
  const U c = static_cast<U>(u & static_cast<U>(~u + 1)), r = static_cast<U>(u + c);
  return static_cast<T>(static_cast<U>(static_cast<U>(static_cast<U>(r ^ u) >> 2) / c) | r);
}
/// x の下位 n ビットの並びを反転した値を返す（上位ビットは 0）。O(n)
template <typename T>
constexpr T reverse_bits(T x, int n) {
  assert(0 <= n && n <= bitops_detail::width_v<T>);
  using U = bitops_detail::u_t<T>;
  const U u = bitops_detail::to_u(x);
  U r = 0;
  for (int i = 0; i < n; i++) r = static_cast<U>(r | static_cast<U>(static_cast<U>((u >> i) & 1) << (n - 1 - i)));
  return static_cast<T>(r);
}
/// 立っているビットの位置を昇順に返す。O(popcount)
template <typename T>
std::vector<int> bit_positions(T x) {
  std::vector<int> res;
  for (auto u = bitops_detail::to_u(x); u; u = static_cast<decltype(u)>(u & (u - 1))) res.push_back(bitops_detail::ctz_u(u));
  return res;
}
/// 下位 n ビットを上位が左の 0/1 文字列にする（n を省略すると型の幅）。O(n)
template <typename T>
std::string to_binary(T x, int n = bitops_detail::width_v<T>) {
  assert(0 <= n && n <= bitops_detail::width_v<T>);
  std::string s(static_cast<std::size_t>(n), '0');
  for (int i = 0; i < n; i++)
    if (test_bit(x, i)) s[static_cast<std::size_t>(n - 1 - i)] = '1';
  return s;
}

}  // namespace amentorimaru
// END cpp/include/bit/bitops.hpp
