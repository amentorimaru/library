#pragma once
// BEGIN https://github.com/amentorimaru/library/blob/main/cpp/include/bit/enumerate.hpp

// BIT-01〜12 ビットと列挙
// f は列挙した値ごとに呼ばれる。vector を渡すものは呼び出しの間だけ有効な参照（必要ならコピーする）。
//
// - for_each_bit(mask, f)           立っているビットの位置 i を昇順に。O(popcount + 1)
// - for_each_submask(mask, f)       mask の部分集合を降順に、最後に 0 も。O(2^popcount)
// - for_each_k_subset(n, k, f)      n ビット中ちょうど k ビット立つマスクを昇順に（Gosper）。0 <= k <= n <= 63
// - for_each_supermask(mask, n, f)  n ビットで mask を含むマスクを昇順に。O(2^(n - popcount))
// - gray_code(n)                    隣同士が 1 ビット違う 2^n 個のマスク列（0 から始まる）。i 番目は i ^ (i >> 1)
// - for_each_product(sizes, f)      0 <= idx[j] < sizes[j] の全タプルを辞書順に。sizes が空なら空タプルを 1 回
// - for_each_combination(n, k, f)   {0..n-1} から k 個の昇順添字列を辞書順に
// - for_each_multicombination(n, k, f)  [0, n) の非減少な長さ k の列を辞書順に（n = 0 は k = 0 のときだけ 1 回）
// - for_each_partition(n, f)        和が n の正整数の非増加列を辞書順の降順に（n = 0 は空列を 1 回）
// - for_each_set_partition(n, f)    label[i] は i の組番号。初出順に 0, 1, ... と振る（制限成長列）。Bell 数件
// - for_each_perfect_matching(n, f) 偶数 n 人のペア分け。各組は (小, 大)、組は小さい方の昇順。(n-1)!! 件
// - permutation_rank(p) / permutation_unrank(n, r)  辞書順の番号（0 始まり）と復元。n <= 20。O(n log n)

#include <cassert>
#include <cstddef>
#include <algorithm>
#include <cstdint>
#include <utility>
#include <vector>

namespace amentorimaru {

/// 立っているビットの位置を昇順に f へ渡す。O(popcount)
template <typename F>
void for_each_bit(std::uint64_t mask, F f) {
  while (mask) {
    f(__builtin_ctzll(mask));
    mask &= mask - 1;
  }
}

/// mask の部分集合を降順に（最後に 0）f へ渡す。O(2^popcount)
template <typename F>
void for_each_submask(std::uint64_t mask, F f) {
  for (std::uint64_t s = mask;; s = (s - 1) & mask) {
    f(s);
    if (s == 0) break;
  }
}

/// n ビット中 k ビット立つマスクを昇順に f へ渡す。O(C(n, k))
template <typename F>
void for_each_k_subset(int n, int k, F f) {
  assert(0 <= k && k <= n && n <= 63);
  if (k == 0) {
    f(std::uint64_t{0});
    return;
  }
  const std::uint64_t lim = std::uint64_t{1} << n;
  for (std::uint64_t s = (std::uint64_t{1} << k) - 1; s < lim;) {
    f(s);
    std::uint64_t c = s & (~s + 1), r = s + c;
    s = (((r ^ s) >> 2) / c) | r;
  }
}

/// n ビットで mask を含むマスクを昇順に f へ渡す。O(2^(n − popcount))
template <typename F>
void for_each_supermask(std::uint64_t mask, int n, F f) {
  assert(0 <= n && n <= 63 && mask < (std::uint64_t{1} << n));
  const std::uint64_t lim = std::uint64_t{1} << n;
  for (std::uint64_t s = mask; s < lim; s = (s + 1) | mask) f(s);
}

/// n ビットのグレイコード列を返す。O(2^n)
inline std::vector<std::uint64_t> gray_code(int n) {
  assert(0 <= n && n <= 30);
  std::vector<std::uint64_t> g(std::size_t{1} << n);
  for (std::size_t i = 0; i < g.size(); i++) g[i] = i ^ (i >> 1);
  return g;
}

/// 0 <= idx[j] < sizes[j] の全タプルを辞書順に f へ渡す。O(Π sizes)
template <typename F>
void for_each_product(const std::vector<int>& sizes, F f) {
  for (int s : sizes)
    if (s <= 0) return;
  std::vector<int> idx(sizes.size(), 0);
  while (true) {
    f(static_cast<const std::vector<int>&>(idx));
    std::size_t j = idx.size();
    while (j > 0 && ++idx[j - 1] == sizes[j - 1]) idx[--j] = 0;
    if (j == 0) return;
  }
}

/// {0..n−1} から k 個の昇順添字列を辞書順に f へ渡す。O(C(n, k) k)
template <typename F>
void for_each_combination(int n, int k, F f) {
  if (k < 0 || k > n) return;
  std::vector<int> c(static_cast<std::size_t>(k));
  for (int i = 0; i < k; i++) c[static_cast<std::size_t>(i)] = i;
  while (true) {
    f(static_cast<const std::vector<int>&>(c));
    int i = k - 1;
    while (i >= 0 && c[static_cast<std::size_t>(i)] == n - k + i) --i;
    if (i < 0) return;
    ++c[static_cast<std::size_t>(i)];
    for (int j = i + 1; j < k; j++) c[static_cast<std::size_t>(j)] = c[static_cast<std::size_t>(j - 1)] + 1;
  }
}

/// [0, n) の非減少な長さ k の列を辞書順に f へ渡す。O(件数 × k)
template <typename F>
void for_each_multicombination(int n, int k, F f) {
  if (k < 0 || (n <= 0 && k > 0)) return;
  std::vector<int> c(static_cast<std::size_t>(k), 0);
  while (true) {
    f(static_cast<const std::vector<int>&>(c));
    int i = k - 1;
    while (i >= 0 && c[static_cast<std::size_t>(i)] == n - 1) --i;
    if (i < 0) return;
    int v = ++c[static_cast<std::size_t>(i)];
    for (int j = i + 1; j < k; j++) c[static_cast<std::size_t>(j)] = v;
  }
}

/// n の分割（非増加列）を f へ渡す。O(件数 × n)
template <typename F>
void for_each_partition(int n, F f) {
  assert(n >= 0);
  std::vector<int> a;
  // rest を最大 mx 以下の部分に分ける
  auto rec = [&](auto&& self, int rest, int mx) -> void {
    if (rest == 0) {
      f(static_cast<const std::vector<int>&>(a));
      return;
    }
    for (int x = std::min(rest, mx); x >= 1; x--) {
      a.push_back(x);
      self(self, rest - x, x);
      a.pop_back();
    }
  };
  rec(rec, n, n);
}

/// {0..n−1} の集合分割を組番号の列で f へ渡す。O(Bell 数 × n)
template <typename F>
void for_each_set_partition(int n, F f) {
  assert(n >= 0);
  std::vector<int> label(static_cast<std::size_t>(n), 0);
  auto rec = [&](auto&& self, int i, int groups) -> void {
    if (i == n) {
      f(static_cast<const std::vector<int>&>(label));
      return;
    }
    for (int g = 0; g <= groups; g++) {
      label[static_cast<std::size_t>(i)] = g;
      self(self, i + 1, groups + (g == groups));
    }
  };
  rec(rec, 0, 0);
}

/// 偶数 n 人のペア分けを f へ渡す。O((n−1)!! × n)
template <typename F>
void for_each_perfect_matching(int n, F f) {
  assert(n >= 0 && n % 2 == 0 && n <= 62);
  std::vector<std::pair<int, int>> pairs;
  auto rec = [&](auto&& self, std::uint64_t used) -> void {
    if (pairs.size() * 2 == static_cast<std::size_t>(n)) {
      f(static_cast<const std::vector<std::pair<int, int>>&>(pairs));
      return;
    }
    int a = __builtin_ctzll(~used);
    for (int b = a + 1; b < n; b++) {
      if (used >> b & 1) continue;
      pairs.emplace_back(a, b);
      self(self, used | (std::uint64_t{1} << a) | (std::uint64_t{1} << b));
      pairs.pop_back();
    }
  };
  rec(rec, 0);
}

namespace detail {
struct SmallFenwick {
  std::vector<int> t;
  explicit SmallFenwick(int n) : t(static_cast<std::size_t>(n) + 1, 0) {}
  void add(int i, int x) {
    for (++i; i < static_cast<int>(t.size()); i += i & -i) t[static_cast<std::size_t>(i)] += x;
  }
  int sum(int i) const {  // [0, i)
    int s = 0;
    for (; i > 0; i -= i & -i) s += t[static_cast<std::size_t>(i)];
    return s;
  }
};
}  // namespace detail

/// 順列の辞書順の番号を返す（n <= 20）。O(n log n)
inline std::uint64_t permutation_rank(const std::vector<int>& p) {
  const int n = static_cast<int>(p.size());
  assert(n <= 20);
  detail::SmallFenwick fw(n);
  for (int i = 0; i < n; i++) fw.add(i, 1);
  std::uint64_t r = 0;
  for (int i = 0; i < n; i++) {
    int v = p[static_cast<std::size_t>(i)];
    assert(0 <= v && v < n && fw.sum(v + 1) - fw.sum(v) == 1);
    r = r * static_cast<std::uint64_t>(n - i) + static_cast<std::uint64_t>(fw.sum(v));
    fw.add(v, -1);
  }
  return r;
}

/// 番号 r の長さ n の順列を返す。O(n log n)
inline std::vector<int> permutation_unrank(int n, std::uint64_t r) {
  assert(0 <= n && n <= 20);
  std::vector<std::uint64_t> fact(static_cast<std::size_t>(n) + 1, 1);
  for (int i = 1; i <= n; i++) fact[static_cast<std::size_t>(i)] = fact[static_cast<std::size_t>(i - 1)] * static_cast<std::uint64_t>(i);
  assert(r < fact[static_cast<std::size_t>(n)]);
  detail::SmallFenwick fw(n);
  for (int i = 0; i < n; i++) fw.add(i, 1);
  std::vector<int> p(static_cast<std::size_t>(n));
  int lg = 1;
  while ((1 << lg) <= n) lg++;
  for (int i = 0; i < n; i++) {
    std::uint64_t f = fact[static_cast<std::size_t>(n - 1 - i)];
    int k = static_cast<int>(r / f);  // 残りのうち k 番目（0 始まり）
    r %= f;
    // 残っている値で累積 k+1 個目を Fenwick 上の二分探索で探す
    int pos = 0, rem = k + 1;
    for (int b = lg; b >= 0; b--) {
      int np = pos + (1 << b);
      if (np <= n && fw.t[static_cast<std::size_t>(np)] < rem) pos = np, rem -= fw.t[static_cast<std::size_t>(np)];
    }
    p[static_cast<std::size_t>(i)] = pos;
    fw.add(pos, -1);
  }
  return p;
}

}  // namespace amentorimaru
// END cpp/include/bit/enumerate.hpp
