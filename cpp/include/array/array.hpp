#pragma once
// BEGIN https://github.com/amentorimaru/library/blob/main/cpp/include/array/array.hpp

// ARR-01 座標圧縮と逆変換 / ARR-02 sort・unique / ARR-03 argsort / ARR-05 逆順列 / ARR-08 転倒数
// ARR-09 ランレングス圧縮と復元 / ARR-10 頻度表 / ARR-11 mex / ARR-04 添字による並べ替え
// ARR-06 順列の合成と累乗 / ARR-07 順列のサイクル分解 / ARR-12 隣接差分 / ARR-13 区間の併合
// ARR-14 自分以外の総積 / ARR-15 安定な順位付け
//
// - Compress<T> c(v)  異なる値を昇順に持つ。c.index(x) は x の順位（x は v に含まれること）、
//   c.lower(x) は x 未満の値の種類数、c[i] は順位 i の元値、c.size()、c.compress(w) は w の各要素の順位列。
//   構築 O(n log n)、検索 O(log n)、逆引き O(1)。例 [100,-5,100,42] → [2,0,2,1]、逆引き表 [-5,42,100]
// - sort_unique(v)  v を昇順の異なる値に置き換える。O(n log n)
// - argsort(v, comp = less)  comp で並べたときの添字列。同値は添字の昇順（安定）。O(n log n)
// - inverse_permutation(p)  q[p[i]] = i。p は 0..n-1 の順列（assert）。O(n)
// - inversion_count(v)  i < j かつ v[i] > v[j] の組数。O(n log n)
// - run_length(v)  連続する同じ値を (値, 長さ) にまとめる。run_length_decode(r) で戻す。O(入力長 + 出力長)
//   C には vector や string を渡せる。run_length_decode<std::string>(r) で文字列に戻す
// - frequency(v)  整数値ごとの個数を HashMap<T, long long> で返す。期待 O(n)
//   frequency_dense(v, U)  値が [0, U) の場合の個数表 vector<long long>。O(n + U)
// - mex(v)  v に含まれない最小の非負整数。負の値は無視する。O(n)
// - permute(a, p)  b[i] = a[p[i]]。argsort の結果で複数の列を同じ順にする。O(|p|)
// - compose(p, q)  r[i] = p[q[i]]（先に q、次に p を引く）。permutation_power(p, k) は p を k 回合成した
//   r[i] = p[p[...p[i]]]。k >= 0。O(n)（サイクル分解による）
// - cycles(p)  順列のサイクル分解。各サイクルは最小の添字から p を辿る順、サイクルは先頭の昇順。O(n)
// - adjacent_diff(a)  d[i] = a[i+1] - a[i]（長さ n-1、空なら空）。O(n)
// - merge_intervals(iv)  半開区間 [l, r) の和集合を、互いに離れた（接しない）区間の昇順で返す。
//   l >= r の区間は無視する。O(n log n)
// - exclusive_products(a, op, e)  res[i] = a[0] op … op a[i-1] op a[i+1] op … op a[n-1]（op は結合的、e は単位元）。
//   順序を保つので非可換でもよい。O(n)
// - stable_rank(a, comp = less)  comp の順で、同点は添字順にした 0 始まりの重複しない順位。O(n log n)
// 型の既定: Compress の T を省略すると long long（列から作るときは要素型を推論）。

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <functional>
#include <numeric>
#include <utility>
#include <vector>

#include "../data_structure/hash_table.hpp"

namespace amentorimaru {

/// v を昇順に並べて重複を除く。O(n log n)
template <typename T>
void sort_unique(std::vector<T>& v) {
  std::sort(v.begin(), v.end());
  v.erase(std::unique(v.begin(), v.end()), v.end());
}

/// 座標圧縮（異なる値を昇順に持ち、値と順位を相互変換する）
template <typename T = long long>
struct Compress {
  std::vector<T> xs;

  Compress() = default;
  /// 列 v から作る。O(n log n)
  explicit Compress(std::vector<T> v) : xs(std::move(v)) { sort_unique(xs); }

  /// 値の種類数を返す。O(1)
  int size() const { return static_cast<int>(xs.size()); }
  /// x 未満の値の種類数を返す。O(log n)
  int lower(const T& x) const { return static_cast<int>(std::lower_bound(xs.begin(), xs.end(), x) - xs.begin()); }
  /// x（v に含まれること）の順位を返す。O(log n)
  int index(const T& x) const {
    int i = lower(x);
    assert(i < size() && !(x < xs[static_cast<std::size_t>(i)]));
    return i;
  }
  /// 順位 i の元の値を返す。O(1)
  const T& operator[](int i) const {
    assert(0 <= i && i < size());
    return xs[static_cast<std::size_t>(i)];
  }
  /// w の各要素を順位に置き換えた列を返す。O(|w| log n)
  std::vector<int> compress(const std::vector<T>& w) const {
    std::vector<int> r(w.size());
    for (std::size_t i = 0; i < w.size(); i++) r[i] = index(w[i]);
    return r;
  }
};

/// comp で安定に並べたときの添字列を返す。O(n log n)
template <typename T, typename Comp = std::less<T>>
std::vector<int> argsort(const std::vector<T>& v, Comp comp = Comp()) {
  std::vector<int> id(v.size());
  std::iota(id.begin(), id.end(), 0);
  std::stable_sort(id.begin(), id.end(), [&](int a, int b) {
    return comp(v[static_cast<std::size_t>(a)], v[static_cast<std::size_t>(b)]);
  });
  return id;
}

/// 逆順列 q（q[p[i]] = i）を返す。O(n)
inline std::vector<int> inverse_permutation(const std::vector<int>& p) {
  const int n = static_cast<int>(p.size());
  std::vector<int> q(p.size(), -1);
  for (int i = 0; i < n; i++) {
    assert(0 <= p[static_cast<std::size_t>(i)] && p[static_cast<std::size_t>(i)] < n);
    assert(q[static_cast<std::size_t>(p[static_cast<std::size_t>(i)])] == -1);
    q[static_cast<std::size_t>(p[static_cast<std::size_t>(i)])] = i;
  }
  return q;
}

/// 転倒数（i < j かつ v[i] > v[j] の組数）を返す。O(n log n)
template <typename T>
long long inversion_count(const std::vector<T>& v) {
  Compress<T> c(v);
  const std::size_t m = static_cast<std::size_t>(c.size());
  std::vector<int> bit(m + 1, 0);
  long long res = 0;
  for (std::size_t i = 0; i < v.size(); i++) {
    std::size_t r = static_cast<std::size_t>(c.index(v[i])) + 1;
    // これまでの要素のうち v[i] 以下の個数
    int le = 0;
    for (std::size_t k = r; k > 0; k &= k - 1) le += bit[k];
    res += static_cast<long long>(i) - le;
    for (std::size_t k = r; k <= m; k += k & (~k + 1)) bit[k]++;
  }
  return res;
}

/// 連続する同じ値を (値, 長さ) にまとめる。O(n)
template <typename C>
std::vector<std::pair<typename C::value_type, long long>> run_length(const C& v) {
  std::vector<std::pair<typename C::value_type, long long>> r;
  for (const auto& x : v) {
    if (!r.empty() && r.back().first == x) {
      r.back().second++;
    } else {
      r.emplace_back(x, 1);
    }
  }
  return r;
}

/// run_length の結果を元の列に戻す（C = std::string で文字列）。O(出力長)
template <typename C = void, typename T>
auto run_length_decode(const std::vector<std::pair<T, long long>>& r) {
  using Out = std::conditional_t<std::is_void<C>::value, std::vector<T>, C>;
  Out out;
  for (const auto& [x, len] : r) {
    assert(len >= 0);
    out.insert(out.end(), static_cast<std::size_t>(len), x);
  }
  return out;
}

/// 値ごとの個数を HashMap で返す。期待 O(n)
template <typename T>
HashMap<T, long long> frequency(const std::vector<T>& v) {
  HashMap<T, long long> m;
  m.reserve(v.size());
  for (const T& x : v) ++m[x];
  return m;
}

/// 値が [0, U) のときの個数表を返す。O(n + U)
template <typename T>
std::vector<long long> frequency_dense(const std::vector<T>& v, std::size_t U) {
  std::vector<long long> cnt(U, 0);
  for (const T& x : v) {
    assert(0 <= x && static_cast<std::size_t>(x) < U);
    cnt[static_cast<std::size_t>(x)]++;
  }
  return cnt;
}

/// 含まれない最小の非負整数を返す（負は無視）。O(n)
template <typename T>
T mex(const std::vector<T>& v) {
  std::vector<char> seen(v.size() + 1, 0);
  for (const T& x : v) {
    if (0 <= x && static_cast<std::size_t>(x) <= v.size()) seen[static_cast<std::size_t>(x)] = 1;
  }
  std::size_t m = 0;
  while (seen[m]) m++;
  return static_cast<T>(m);
}

/// b[i] = a[p[i]] の列を返す。O(|p|)
template <typename T>
std::vector<T> permute(const std::vector<T>& a, const std::vector<int>& p) {
  std::vector<T> b;
  b.reserve(p.size());
  for (int i : p) {
    assert(0 <= i && static_cast<std::size_t>(i) < a.size());
    b.push_back(a[static_cast<std::size_t>(i)]);
  }
  return b;
}

/// 順列の合成 r[i] = p[q[i]] を返す。O(n)
inline std::vector<int> compose(const std::vector<int>& p, const std::vector<int>& q) {
  assert(p.size() == q.size());
  std::vector<int> r(q.size());
  for (std::size_t i = 0; i < q.size(); i++) {
    assert(0 <= q[i] && static_cast<std::size_t>(q[i]) < p.size());
    r[i] = p[static_cast<std::size_t>(q[i])];
  }
  return r;
}

/// 順列をサイクル分解する。O(n)
inline std::vector<std::vector<int>> cycles(const std::vector<int>& p) {
  inverse_permutation(p);  // 順列であることの検査
  std::vector<char> seen(p.size(), 0);
  std::vector<std::vector<int>> res;
  for (std::size_t s = 0; s < p.size(); s++) {
    if (seen[s]) continue;
    res.emplace_back();
    for (std::size_t v = s; !seen[v]; v = static_cast<std::size_t>(p[v])) {
      seen[v] = 1;
      res.back().push_back(static_cast<int>(v));
    }
  }
  return res;
}

/// 順列 p を k 回合成した順列を返す。O(n)
inline std::vector<int> permutation_power(const std::vector<int>& p, long long k) {
  assert(k >= 0);
  std::vector<int> r(p.size());
  for (auto& c : cycles(p)) {
    const std::size_t len = c.size();
    const std::size_t shift = static_cast<std::size_t>(k % static_cast<long long>(len));
    for (std::size_t i = 0; i < len; i++) r[static_cast<std::size_t>(c[i])] = c[(i + shift) % len];
  }
  return r;
}

/// 隣接差分 d[i] = a[i+1] − a[i] を返す。O(n)
template <typename T>
std::vector<T> adjacent_diff(const std::vector<T>& a) {
  std::vector<T> d;
  for (std::size_t i = 1; i < a.size(); i++) d.push_back(a[i] - a[i - 1]);
  return d;
}

/// 半開区間の和集合を、離れた区間の昇順で返す。O(n log n)
template <typename T>
std::vector<std::pair<T, T>> merge_intervals(std::vector<std::pair<T, T>> iv) {
  iv.erase(std::remove_if(iv.begin(), iv.end(), [](const auto& x) { return !(x.first < x.second); }), iv.end());
  std::sort(iv.begin(), iv.end());
  std::vector<std::pair<T, T>> res;
  for (auto& x : iv) {
    if (!res.empty() && !(res.back().second < x.first)) {
      if (res.back().second < x.second) res.back().second = x.second;
    } else {
      res.push_back(x);
    }
  }
  return res;
}

/// 各 i について a[i] 以外の総積（順序を保つ）を返す。O(n)
template <typename T, typename Op>
std::vector<T> exclusive_products(const std::vector<T>& a, Op op, const T& e) {
  const std::size_t n = a.size();
  std::vector<T> suf(n + 1, e), res(n, e);
  for (std::size_t i = n; i-- > 0;) suf[i] = op(a[i], suf[i + 1]);
  T pre = e;
  for (std::size_t i = 0; i < n; i++) {
    res[i] = op(pre, suf[i + 1]);
    pre = op(pre, a[i]);
  }
  return res;
}

/// 同点を添字順にした 0 始まりの順位を返す。O(n log n)
template <typename T, typename Comp = std::less<T>>
std::vector<int> stable_rank(const std::vector<T>& a, Comp comp = Comp()) {
  return inverse_permutation(argsort(a, comp));
}

}  // namespace amentorimaru
// END cpp/include/array/array.hpp
