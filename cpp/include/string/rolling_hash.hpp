#pragma once
// BEGIN https://github.com/amentorimaru/library/blob/main/cpp/include/string/rolling_hash.hpp

// STR-12 Rolling Hash / STR-13 二次元 Rolling Hash / STR-12b 末尾の追加・削除と回文判定ができる Rolling Hash
// 法はメルセンヌ素数 2^61 − 1。積は 128 bit で取り、剰余はシフトとマスクで求める（除算なし）。
// 基数は実行ごとの乱数から選んだ原始根（位数 2^61 − 2。最小の原始根 37 より大きい値になる）。
// ハッシュ一致は「おそらく等しい」（衝突確率は比較 1 回あたり約 n / 2^61）。
//
// - RollingHash rh(s)  s は string か整数の vector。rh.get(l, r) は [l, r) のハッシュ、
//   rh.same(l1, r1, l2, r2) は同じ長さの 2 区間のハッシュ一致。lcp(i, j) は s[i..] と s[j..] の最長共通接頭辞長（二分探索）。
//   別の文字列とは同じ基数どうしで比べる（rh.base を共有する RollingHash(s, base) を使う）。構築 O(n)、質問 O(1)
// - RollingHash2D rh(g)  g は vector<string> など。get(r0, c0, r1, c1) は矩形 [r0,r1)×[c0,c1) のハッシュ。
//   同じ形の矩形どうしで比べる。構築 O(HW)、質問 O(1)
// - DynamicRollingHash dh(s)（空でもよい）  push_back(c)、pop_back() で末尾を変えながら get(l, r)・same・lcp と
//   is_palindrome(l, r)（[l, r) が回文か）を O(1)（lcp は O(log n)）で。get は同じ基数の RollingHash と同じ値。
// - rolling_hash_base()  既定の基数（RollingHash・DynamicRollingHash で共有）。is_primitive_root(b) で原始根か判定する

#include <cassert>
#include <chrono>
#include <cstddef>
#include <algorithm>
#include <cstdint>
#include <utility>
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
inline std::uint64_t hash_pow(std::uint64_t a, std::uint64_t e) {
  std::uint64_t r = 1;
  for (; e; e >>= 1, a = hash_mul(a, a))
    if (e & 1) r = hash_mul(r, a);
  return r;
}
inline std::uint64_t splitmix(std::uint64_t& x) {
  std::uint64_t z = (x += 0x9E3779B97F4A7C15ULL);
  z = (z ^ (z >> 30)) * 0xBF58476D1CE4E5B9ULL;
  z = (z ^ (z >> 27)) * 0x94D049BB133111EBULL;
  return z ^ (z >> 31);
}
}  // namespace detail

/// b が法 2^61 − 1 の原始根か（2^61 − 2 = 2·3²·5²·7·11·13·31·41·61·151·331·1321）。O(log)
inline bool is_primitive_root(std::uint64_t b) {
  if (b % detail::HASH_MOD <= 1) return false;
  constexpr std::uint64_t q[] = {2, 3, 5, 7, 11, 13, 31, 41, 61, 151, 331, 1321};
  for (std::uint64_t p : q)
    if (detail::hash_pow(b % detail::HASH_MOD, (detail::HASH_MOD - 1) / p) == 1) return false;
  return true;
}

namespace detail {
// 実行ごとの乱数から、37 より大きい原始根を選ぶ（平均 5 回ほどで見つかる）
inline std::uint64_t random_base(std::uint64_t salt) {
  std::uint64_t x = static_cast<std::uint64_t>(std::chrono::steady_clock::now().time_since_epoch().count()) ^ (salt * 0x9E3779B97F4A7C15ULL);
  while (true) {
    const std::uint64_t b = splitmix(x) % (HASH_MOD - 1000) + 500;
    if (is_primitive_root(b)) return b;
  }
}
}  // namespace detail

/// RollingHash・DynamicRollingHash で共有する既定の基数（実行ごとの乱数の原始根）を返す。O(1)
inline std::uint64_t rolling_hash_base() {
  static const std::uint64_t b = detail::random_base(1);
  return b;
}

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
  static std::uint64_t default_base() { return rolling_hash_base(); }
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

/// 末尾の追加・削除ができ、区間の回文判定もできる Rolling Hash
struct DynamicRollingHash {
  std::uint64_t base;
  // h[i] = s[0..i) の前向きハッシュ（Σ c_k base^(i−1−k)）、g[i] = Σ_{k<i} c_k base^k、pw[i] = base^i
  std::vector<std::uint64_t> h{0}, g{0}, pw{1};

  /// 空の列で作る（別の列と比べるときは base を共有する）。O(1)
  explicit DynamicRollingHash(std::uint64_t base_ = 0) : base(base_ ? base_ : rolling_hash_base()) {}
  /// 文字列か整数列 s で作る。O(n)
  template <typename S, typename = decltype(std::declval<const S&>().size())>
  explicit DynamicRollingHash(const S& s, std::uint64_t base_ = 0) : DynamicRollingHash(base_) {
    reserve(s.size());
    for (const auto& c : s) push_back(c);
  }
  /// 長さ n までの領域を確保する。O(n)
  void reserve(std::size_t n) { h.reserve(n + 1), g.reserve(n + 1), pw.reserve(n + 1); }
  /// 長さを返す。O(1)
  int size() const { return static_cast<int>(h.size()) - 1; }
  /// 末尾に c を加える。償却 O(1)
  template <typename C>
  void push_back(const C& c0) {
    const std::uint64_t c = static_cast<std::uint64_t>(static_cast<long long>(c0) + 1) % detail::HASH_MOD;  // 値 0 も区別する
    const std::size_t n = h.size() - 1;
    if (pw.size() <= n + 1) pw.push_back(detail::hash_mul(pw.back(), base));
    h.push_back(detail::hash_add(detail::hash_mul(h.back(), base), c));
    g.push_back(detail::hash_add(g.back(), detail::hash_mul(c, pw[n])));
  }
  /// 末尾を削除する（空でないこと）。O(1)
  void pop_back() {
    assert(size() > 0);
    h.pop_back(), g.pop_back();
  }
  /// 全体のハッシュを返す。O(1)
  std::uint64_t hash() const { return h.back(); }
  /// [l, r) のハッシュ（同じ基数の RollingHash::get と同じ値）を返す。O(1)
  std::uint64_t get(int l, int r) const {
    assert(0 <= l && l <= r && r <= size());
    return detail::hash_sub(h[static_cast<std::size_t>(r)], detail::hash_mul(h[static_cast<std::size_t>(l)], pw[static_cast<std::size_t>(r - l)]));
  }
  /// 同じ長さの 2 区間のハッシュが一致するか。O(1)
  bool same(int l1, int r1, int l2, int r2) const { return r1 - l1 == r2 - l2 && get(l1, r1) == get(l2, r2); }
  /// [l, r) が回文か（前から読んだハッシュと後ろから読んだハッシュを比べる）。O(1)
  bool is_palindrome(int l, int r) const {
    assert(0 <= l && l <= r && r <= size());
    const std::size_t L = static_cast<std::size_t>(l), R = static_cast<std::size_t>(r);
    return detail::hash_mul(get(l, r), pw[L]) == detail::hash_sub(g[R], g[L]);
  }
  /// 全体が回文か。O(1)
  bool is_palindrome() const { return is_palindrome(0, size()); }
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

}  // namespace amentorimaru
// END cpp/include/string/rolling_hash.hpp
