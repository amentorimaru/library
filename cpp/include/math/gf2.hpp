#pragma once
// BEGIN https://github.com/amentorimaru/library/blob/main/cpp/include/math/gf2.hpp

// MAT-08 GF(2) 行列 / MAT-09 xor 線形基底
//
// - BitMatrix a(n, m)  GF(2) 上の n×m 行列（各行は 64 ビット語の列）。get(i, j)、set(i, j, v)、flip(i, j)、
//   rank()、solve(b)（a x = b。解なしなら std::nullopt、あれば {特殊解, 核の基底}。各ベクトルは 0/1 の std::vector<int>）。
//   掃き出しは O(n m ⌈m / 64⌉)
// - XorBasis<B = 64> b  B ビットの整数。insert(x)（独立なら真）、contains(x)（部分集合の xor で作れるか）、
//   max_xor(x = 0)（x ^ 作れる値 の最大）、min_xor(x)、size()（ランク）、
//   kth(k)（作れる値（0 を含む）の小さい方から k 番目、0 始まり。無ければ std::nullopt）、count()（作れる値の個数 2^rank）。
//   insert は O(B)、kth は O(B)（最初の呼び出しで簡約、O(B²)）

#include <cassert>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <utility>
#include <vector>

namespace amentorimaru {

/// GF(2) 上の n × m 行列（各行は 64 bit 語の列）
struct BitMatrix {
  std::size_t n = 0, m = 0, w = 0;
  std::vector<std::vector<std::uint64_t>> a;
  /// n × m の零行列を作る。O(nm / 64)
  BitMatrix(std::size_t n_, std::size_t m_) : n(n_), m(m_), w((m_ + 64) / 64), a(n_, std::vector<std::uint64_t>((m_ + 64) / 64, 0)) {}
  /// (i, j) の値を返す。O(1)
  bool get(std::size_t i, std::size_t j) const { return (a[i][j >> 6] >> (j & 63)) & 1; }
  /// (i, j) を v にする。O(1)
  void set(std::size_t i, std::size_t j, bool v) {
    if (v) a[i][j >> 6] |= std::uint64_t(1) << (j & 63);
    else a[i][j >> 6] &= ~(std::uint64_t(1) << (j & 63));
  }
  /// (i, j) を反転する。O(1)
  void flip(std::size_t i, std::size_t j) { a[i][j >> 6] ^= std::uint64_t(1) << (j & 63); }
  // 列 [0, cols) で簡約。主成分の列を返す
  static std::vector<std::size_t> eliminate(std::vector<std::vector<std::uint64_t>>& rows, std::size_t cols) {
    std::vector<std::size_t> piv;
    std::size_t r = 0;
    for (std::size_t c = 0; c < cols && r < rows.size(); c++) {
      std::size_t p = r;
      while (p < rows.size() && !((rows[p][c >> 6] >> (c & 63)) & 1)) p++;
      if (p == rows.size()) continue;
      std::swap(rows[p], rows[r]);
      for (std::size_t i = 0; i < rows.size(); i++)
        if (i != r && ((rows[i][c >> 6] >> (c & 63)) & 1))
          for (std::size_t k = c >> 6; k < rows[i].size(); k++) rows[i][k] ^= rows[r][k];
      piv.push_back(c);
      r++;
    }
    return piv;
  }
  /// 階数を返す。O(nm ⌈m / 64⌉)
  std::size_t rank() const {
    auto b = a;
    return eliminate(b, m).size();
  }
  /// a x = b を解き {特殊解, 核の基底} を返す（解なしは nullopt）。O(nm ⌈m / 64⌉)
  std::optional<std::pair<std::vector<int>, std::vector<std::vector<int>>>> solve(const std::vector<int>& b) const {
    assert(b.size() == n);
    auto rows = a;
    for (std::size_t i = 0; i < n; i++)
      if (b[i] & 1) rows[i][m >> 6] |= std::uint64_t(1) << (m & 63);
    auto piv = eliminate(rows, m + 1);
    if (!piv.empty() && piv.back() == m) return std::nullopt;
    auto bit = [&](std::size_t r, std::size_t c) { return static_cast<int>((rows[r][c >> 6] >> (c & 63)) & 1); };
    std::vector<int> x(m, 0);
    std::vector<char> is_piv(m, 0);
    for (std::size_t r = 0; r < piv.size(); r++) x[piv[r]] = bit(r, m), is_piv[piv[r]] = 1;
    std::vector<std::vector<int>> basis;
    for (std::size_t f = 0; f < m; f++) {
      if (is_piv[f]) continue;
      std::vector<int> v(m, 0);
      v[f] = 1;
      for (std::size_t r = 0; r < piv.size(); r++) v[piv[r]] = bit(r, f);
      basis.push_back(v);
    }
    return std::make_pair(x, basis);
  }
};

/// B bit 整数の xor 線形基底
template <int B = 64>
struct XorBasis {
  using U = std::uint64_t;
  U b[B] = {};  // b[i] は最上位ビット i の基底（無ければ 0）
  int r = 0;
  bool reduced = true;
  /// x を加え、独立なら true。O(B)
  bool insert(U x) {
    for (int i = B - 1; i >= 0; i--) {
      if (!((x >> i) & 1)) continue;
      if (!b[i]) {
        b[i] = x;
        r++;
        reduced = false;
        return true;
      }
      x ^= b[i];
    }
    return false;
  }
  /// x を部分集合の xor で作れるか。O(B)
  bool contains(U x) const {
    for (int i = B - 1; i >= 0; i--)
      if ((x >> i) & 1) {
        if (!b[i]) return false;
        x ^= b[i];
      }
    return true;
  }
  /// x ^（作れる値）の最大を返す。O(B)
  U max_xor(U x = 0) const {
    for (int i = B - 1; i >= 0; i--)
      if ((x ^ b[i]) > x) x ^= b[i];
    return x;
  }
  /// x ^（作れる値）の最小を返す。O(B)
  U min_xor(U x) const {
    for (int i = B - 1; i >= 0; i--)
      if ((x >> i) & 1) x ^= b[i];
    return x;
  }
  /// 基底の大きさ（ランク）を返す。O(1)
  int size() const { return r; }
  /// 作れる値の個数 2^rank を返す。O(1)
  U count() const { return r >= 64 ? 0 : U(1) << r; }  // r = 64 なら 2^64（0 で表す）
  void reduce() {
    for (int i = 0; i < B; i++) {
      if (!b[i]) continue;
      for (int j = i + 1; j < B; j++)
        if ((b[j] >> i) & 1) b[j] ^= b[i];
    }
    reduced = true;
  }
  /// 作れる値（0 を含む）の小さい方から k 番目（0 始まり）を返す（無ければ nullopt）。O(B)（初回 O(B²)）
  std::optional<U> kth(U k) {
    if (r < 64 && k >= (U(1) << r)) return std::nullopt;
    if (!reduced) reduce();
    U x = 0;
    int t = 0;
    for (int i = 0; i < B; i++) {
      if (!b[i]) continue;
      if ((k >> t) & 1) x ^= b[i];
      t++;
    }
    return x;
  }
};

}  // namespace amentorimaru

// END cpp/include/math/gf2.hpp
