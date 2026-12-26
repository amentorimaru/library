#pragma once
// BEGIN https://github.com/amentorimaru/library/blob/main/cpp/include/string/rolling_hash.hpp

// STR-12 Rolling Hash / STR-13 二次元 Rolling Hash
// 法 2^61 - 1、基数は実行ごとの乱数。ハッシュ一致は「おそらく等しい」（衝突確率は比較 1 回あたり約 n / 2^61）。
//
// - RollingHash rh(s)  s は string か整数の vector。rh.get(l, r) は [l, r) のハッシュ、
//   rh.same(l1, r1, l2, r2) は同じ長さの 2 区間のハッシュ一致。lcp(i, j) は s[i..] と s[j..] の最長共通接頭辞長（二分探索）。
//   別の文字列とは同じ基数どうしで比べる（rh.base を共有する RollingHash(s, base) を使う）。構築 O(n)、質問 O(1)
// - RollingHash2D rh(g)  g は vector<string> など。get(r0, c0, r1, c1) は矩形 [r0,r1)×[c0,c1) のハッシュ。
//   同じ形の矩形どうしで比べる。構築 O(HW)、質問 O(1)

#include <cassert>
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <vector>

namespace amentorimaru {
namespace detail {
constexpr std::uint64_t HASH_MOD = (1ULL << 61) - 1;
inline std::uint64_t hash_mul(std::uint64_t a, std::uint64_t b) {
  unsigned __int128 t = static_cast<unsigned __int128>(a) * b;
  std::uint64_t r = static_cast<std::uint64_t>(t >> 61) + static_cast<std::uint64_t>(t & HASH_MOD);
  return r >= HASH_MOD ? r - HASH_MOD : r;
}
inline std::uint64_t hash_add(std::uint64_t a, std::uint64_t b) {
  std::uint64_t r = a + b;
  return r >= HASH_MOD ? r - HASH_MOD : r;
}
inline std::uint64_t hash_sub(std::uint64_t a, std::uint64_t b) { return a >= b ? a - b : a + HASH_MOD - b; }
inline std::uint64_t random_base(std::uint64_t salt) {
  std::uint64_t x = static_cast<std::uint64_t>(std::chrono::steady_clock::now().time_since_epoch().count()) ^ (salt * 0x9E3779B97F4A7C15ULL);
  x ^= x >> 31, x *= 0xBF58476D1CE4E5B9ULL, x ^= x >> 29;
  return x % (HASH_MOD - 1000) + 500;
}
}  // namespace detail

/// Rolling Hash（法 2^61 − 1）
struct RollingHash {
  std::uint64_t base;
  std::vector<std::uint64_t> h, pw;

  /// 文字列か整数列 s から作る（別の文字列と比べるときは base を共有する）。O(n)
  template <typename S>
  explicit RollingHash(const S& s, std::uint64_t base_ = 0) : base(base_ ? base_ : default_base()), h(s.size() + 1, 0), pw(s.size() + 1, 1) {
    for (std::size_t i = 0; i < s.size(); i++) {
      std::uint64_t c = static_cast<std::uint64_t>(static_cast<long long>(s[i]) + 1) % detail::HASH_MOD;  // 値 0 も区別する
      h[i + 1] = detail::hash_add(detail::hash_mul(h[i], base), c);
      pw[i + 1] = detail::hash_mul(pw[i], base);
    }
  }
  static std::uint64_t default_base() {
    static const std::uint64_t b = detail::random_base(1);
    return b;
  }
  /// 長さを返す。O(1)
  int size() const { return static_cast<int>(h.size()) - 1; }
  /// [l, r) のハッシュを返す。O(1)
  std::uint64_t get(int l, int r) const {
    assert(0 <= l && l <= r && r <= size());
    return detail::hash_sub(h[static_cast<std::size_t>(r)], detail::hash_mul(h[static_cast<std::size_t>(l)], pw[static_cast<std::size_t>(r - l)]));
  }
  /// 同じ長さの 2 区間のハッシュが一致するか。O(1)
  bool same(int l1, int r1, int l2, int r2) const { return r1 - l1 == r2 - l2 && get(l1, r1) == get(l2, r2); }
  /// s[i..] と s[j..] の最長共通接頭辞長を返す。O(log n)
  int lcp(int i, int j) const {
    int lo = 0, hi = std::min(size() - i, size() - j) + 1;
    while (hi - lo > 1) {
      int mid = (lo + hi) / 2;
      (get(i, i + mid) == get(j, j + mid) ? lo : hi) = mid;
    }
    return lo;
  }
};

/// 二次元 Rolling Hash
struct RollingHash2D {
  int H = 0, W = 0;
  std::uint64_t br, bc;
  std::vector<std::vector<std::uint64_t>> h;
  std::vector<std::uint64_t> pr, pc;

  /// 盤面 g から作る。O(HW)
  template <typename G>
  explicit RollingHash2D(const G& g, std::uint64_t br_ = 0, std::uint64_t bc_ = 0)
      : H(static_cast<int>(g.size())), W(g.empty() ? 0 : static_cast<int>(g[0].size())),
        br(br_ ? br_ : row_base()), bc(bc_ ? bc_ : col_base()) {
    const std::size_t Hs = static_cast<std::size_t>(H), Ws = static_cast<std::size_t>(W);
    h.assign(Hs + 1, std::vector<std::uint64_t>(Ws + 1, 0));
    pr.assign(Hs + 1, 1), pc.assign(Ws + 1, 1);
    for (std::size_t i = 0; i < Hs; i++) pr[i + 1] = detail::hash_mul(pr[i], br);
    for (std::size_t j = 0; j < Ws; j++) pc[j + 1] = detail::hash_mul(pc[j], bc);
    for (std::size_t i = 0; i < Hs; i++) {
      assert(g[i].size() == Ws);
      for (std::size_t j = 0; j < Ws; j++) {
        std::uint64_t c = static_cast<std::uint64_t>(static_cast<long long>(g[i][j]) + 1) % detail::HASH_MOD;
        // h[i+1][j+1] = h[i][j+1]·br + h[i+1][j]·bc - h[i][j]·br·bc + c
        std::uint64_t v = detail::hash_add(detail::hash_mul(h[i][j + 1], br), detail::hash_mul(h[i + 1][j], bc));
        v = detail::hash_sub(v, detail::hash_mul(detail::hash_mul(h[i][j], br), bc));
        h[i + 1][j + 1] = detail::hash_add(v, c);
      }
    }
  }
  static std::uint64_t row_base() {
    static const std::uint64_t b = detail::random_base(2);
    return b;
  }
  static std::uint64_t col_base() {
    static const std::uint64_t b = detail::random_base(3);
    return b;
  }
  /// 矩形 [r0, r1) × [c0, c1) のハッシュを返す。O(1)
  std::uint64_t get(int r0, int c0, int r1, int c1) const {
    assert(0 <= r0 && r0 <= r1 && r1 <= H && 0 <= c0 && c0 <= c1 && c1 <= W);
    auto R0 = static_cast<std::size_t>(r0), R1 = static_cast<std::size_t>(r1), C0 = static_cast<std::size_t>(c0), C1 = static_cast<std::size_t>(c1);
    std::uint64_t a = h[R1][C1];
    std::uint64_t b = detail::hash_mul(h[R0][C1], pr[R1 - R0]);
    std::uint64_t c = detail::hash_mul(h[R1][C0], pc[C1 - C0]);
    std::uint64_t d = detail::hash_mul(detail::hash_mul(h[R0][C0], pr[R1 - R0]), pc[C1 - C0]);
    return detail::hash_add(detail::hash_sub(detail::hash_sub(a, b), c), d);
  }
};

}  // namespace amentorimaru
// END cpp/include/string/rolling_hash.hpp
