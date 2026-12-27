// BIT-13 bit/bitops.hpp
#undef NDEBUG
#include <cassert>
#include <climits>
#include <cstdint>
#include <cstdio>
#include <random>
#include <type_traits>
#include <vector>

#include "../../cpp/include/bit/bitops.hpp"

namespace A = amentorimaru;
using ll = long long;
using ull = unsigned long long;
using u128 = unsigned __int128;

// 素朴な参照
template <typename T>
static int ref_pop(T x) {
  int c = 0;
  for (int i = 0; i < static_cast<int>(sizeof(T) * 8); i++) c += A::test_bit(x, i);
  return c;
}

template <typename T>
static void suite(std::mt19937_64& mt) {
  constexpr int W = static_cast<int>(sizeof(T) * 8);
  for (int t = 0; t < 3000; t++) {
    u128 raw = (static_cast<u128>(mt()) << 64) | mt();
    if (t % 5 == 0) raw >>= mt() % 128;
    const T x = static_cast<T>(raw);
    const int i = static_cast<int>(mt() % W);
    // 1 ビットの操作と test_bit の対応
    assert(A::test_bit(x, i) == ((static_cast<u128>(static_cast<A::bitops_detail::u_t<T>>(x)) >> i & 1) != 0));
    assert(A::test_bit(A::set_bit(x, i), i) && !A::test_bit(A::reset_bit(x, i), i));
    assert(A::test_bit(A::flip_bit(x, i), i) != A::test_bit(x, i) && A::flip_bit(A::flip_bit(x, i), i) == x);
    assert(A::put_bit(x, i, true) == A::set_bit(x, i) && A::put_bit(x, i, false) == A::reset_bit(x, i));
    for (int j = 0; j < W; j++)
      if (j != i) assert(A::test_bit(A::set_bit(x, i), j) == A::test_bit(x, j));
    // 個数・位置
    const int pc = ref_pop(x);
    assert(A::bit_count(x) == pc && A::parity(x) == pc % 2);
    int lo = -1, hi = -1;
    for (int j = 0; j < W; j++)
      if (A::test_bit(x, j)) hi = j, lo = lo < 0 ? j : lo;
    assert(A::lowest_bit(x) == lo && A::highest_bit(x) == hi && A::bit_length(x) == hi + 1);
    assert(A::lowest_bit_value(x) == (lo < 0 ? T(0) : A::one_bit<T>(lo)));
    const auto pos = A::bit_positions(x);
    assert(static_cast<int>(pos.size()) == pc && (pc == 0 || (pos.front() == lo && pos.back() == hi)));
    // 区間の取り出しと書き換え
    int l = static_cast<int>(mt() % (W + 1)), r = static_cast<int>(mt() % (W + 1));
    if (l > r) std::swap(l, r);
    const T g = A::get_bits(x, l, r);
    for (int j = 0; j < W; j++) assert(A::test_bit(g, j) == (j < r - l && A::test_bit(x, l + j)));
    const T v = static_cast<T>(mt());
    const T y = A::set_bits(x, l, r, v);
    for (int j = 0; j < W; j++) assert(A::test_bit(y, j) == (l <= j && j < r ? A::test_bit(v, j - l) : A::test_bit(x, j)));
    // 部分集合・反転・文字列
    const T sub = static_cast<T>(static_cast<A::bitops_detail::u_t<T>>(x) & static_cast<A::bitops_detail::u_t<T>>(static_cast<T>(mt())));
    assert(A::is_subset(sub, x) && (A::is_subset(x, sub) == (sub == x)));
    const int n = static_cast<int>(mt() % (W + 1));
    const T rv = A::reverse_bits(x, n);
    for (int j = 0; j < W; j++) assert(A::test_bit(rv, j) == (j < n && A::test_bit(x, n - 1 - j)));
    const std::string s = A::to_binary(x, n);
    for (int j = 0; j < n; j++) assert((s[static_cast<std::size_t>(n - 1 - j)] == '1') == A::test_bit(x, j));
  }
  // マスクと 2 冪
  for (int n = 0; n <= W; n++) {
    const T m = A::low_mask<T>(n);
    assert(A::bit_count(m) == n && (n == 0 || A::highest_bit(m) == n - 1));
  }
  for (int i = 0; i < W; i++) {
    const T p = A::one_bit<T>(i);
    assert(A::bit_count(p) == 1 && A::lowest_bit(p) == i);
    if (i < W - (std::is_signed_v<T> || std::is_same_v<T, __int128> ? 1 : 0)) {
      assert(A::is_pow2(p) && A::floor_log2(p) == i && A::ceil_log2(p) == i && A::floor_pow2(p) == p && A::ceil_pow2(p) == p);
      if (i >= 2) {
        const T q = static_cast<T>(p + 1);
        assert(!A::is_pow2(q) && A::floor_log2(q) == i && A::floor_pow2(q) == p);
        if (i + 1 < W - (std::is_signed_v<T> || std::is_same_v<T, __int128> ? 1 : 0)) assert(A::ceil_log2(q) == i + 1 && A::ceil_pow2(q) == A::one_bit<T>(i + 1));
        assert(A::ceil_log2(static_cast<T>(p - 1)) == i);
      }
    }
  }
  assert(A::floor_pow2(T(0)) == 0 && A::ceil_pow2(T(0)) == 1 && A::ceil_pow2(T(1)) == 1 && !A::is_pow2(T(0)));
  assert(A::lowest_bit(T(0)) == -1 && A::highest_bit(T(0)) == -1 && A::bit_length(T(0)) == 0 && A::bit_positions(T(0)).empty());
}

int main() {
  std::mt19937_64 mt(13);
  suite<int>(mt);
  suite<unsigned>(mt);
  suite<ll>(mt);
  suite<ull>(mt);
  suite<__int128>(mt);
  suite<u128>(mt);
  suite<std::int16_t>(mt);
  // int の 1 << 31 のようなあふれを起こさない
  static_assert(A::one_bit(40) == (1LL << 40) && A::one_bit<int>(31) == INT_MIN && A::one_bit<ull>(63) == (1ULL << 63));
  static_assert(A::low_mask(64) == -1 && A::low_mask<ull>(64) == ~0ULL && A::low_mask(0) == 0 && A::low_mask(3) == 7);
  static_assert(A::test_bit(-1, 31) && A::test_bit(LLONG_MIN, 63) && !A::test_bit(5LL, 1) && A::test_bit(5LL, 2));
  static_assert(A::bit_count(-1) == 32 && A::bit_count(-1LL) == 64 && A::bit_count(static_cast<__int128>(-1)) == 128);
  static_assert(A::highest_bit(-1LL) == 63 && A::lowest_bit(12) == 2 && A::lowest_bit_value(12) == 4);
  static_assert(A::get_bits(0b110110, 1, 4) == 0b011 && A::set_bits(0b110110, 1, 4, 0b101) == 0b111010);
  static_assert(A::is_subset(0b0101, 0b1101) && !A::is_subset(0b0011, 0b1101) && A::is_subset(0, 0));
  static_assert(A::reverse_bits(0b0011, 4) == 0b1100 && A::reverse_bits(1LL, 64) == LLONG_MIN);
  static_assert(A::floor_log2(1) == 0 && A::ceil_log2(5) == 3 && A::ceil_pow2(5LL) == 8 && A::floor_pow2(5) == 4);
  static_assert(!A::is_pow2(-8) && A::is_pow2(1) && A::is_pow2(1ULL << 63));
  static_assert(std::is_same_v<decltype(A::set_bit(1, 3)), int> && std::is_same_v<decltype(A::one_bit(3)), ll>);
  assert(A::to_binary(5, 4) == "0101" && A::to_binary(static_cast<unsigned char>(129)) == "10000001");
  assert((A::bit_positions(0b10110LL) == std::vector<int>{1, 2, 4}));
  // Gosper：立つ数 k の n ビット値を昇順に全部
  for (int n = 0; n <= 10; n++)
    for (int k = 1; k <= n; k++) {
      std::vector<ll> expect;
      for (ll m = 0; m < (1LL << n); m++)
        if (A::bit_count(m) == k) expect.push_back(m);
      std::vector<ll> got;
      for (ll m = A::low_mask(k); m < (1LL << n); m = A::next_combination(m)) got.push_back(m);
      assert(got == expect);
    }
  assert(A::next_combination(0b0111) == 0b1011 && A::next_combination(0b0110) == 0b1001);
  std::puts("bitops ok");
  return 0;
}
