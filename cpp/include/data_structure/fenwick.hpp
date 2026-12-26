#pragma once
// BEGIN https://github.com/amentorimaru/library/blob/main/cpp/include/data_structure/fenwick.hpp

// SEG-01 Fenwick Tree / SEG-02 Fenwick Tree 上の二分探索 / SEG-03 区間加算・区間和 BIT
// 添字は 0 始まり、区間は半開区間。
//
// - Fenwick<T> f(n) / f(v)  add(i, x) は a[i] += x、sum(r) は a[0] + … + a[r-1]、sum(l, r) は [l, r) の和。
//   構築 O(n)、各操作 O(log n)。T を省略すると long long。Fenwick f(v) は v の要素型から集計型を推論（整数は 64 bit）
//   lower_bound(k)  a が非負のとき、a[0] + … + a[i] >= k となる最小の i（無ければ n、k <= 0 なら 0）。O(log n)
// - RangeAddFenwick<T = long long> f(n)  add(l, r, x) は [l, r) に x、sum(l, r) は区間和、get(i) は a[i]。各 O(log n)

#include <cassert>
#include <cstddef>
#include <vector>

#include "../base/types.hpp"

namespace amentorimaru {

template <typename T = long long>
struct Fenwick {
  int n = 0;
  std::vector<T> t;  // 1 始まり

  explicit Fenwick(int n_ = 0) : n(n_), t(static_cast<std::size_t>(n_) + 1, T()) { assert(0 <= n); }
  template <typename U>
  explicit Fenwick(const std::vector<U>& v) : n(static_cast<int>(v.size())), t(v.size() + 1, T()) {
    for (std::size_t i = 1; i <= v.size(); i++) {
      t[i] += static_cast<T>(v[i - 1]);
      std::size_t j = i + (i & (~i + 1));
      if (j <= v.size()) t[j] += t[i];
    }
  }
  int size() const { return n; }
  void add(int i, T x) {
    assert(0 <= i && i < n);
    for (std::size_t k = static_cast<std::size_t>(i) + 1; k <= static_cast<std::size_t>(n); k += k & (~k + 1)) t[k] += x;
  }
  T sum(int r) const {
    assert(0 <= r && r <= n);
    T s = T();
    for (std::size_t k = static_cast<std::size_t>(r); k > 0; k &= k - 1) s += t[k];
    return s;
  }
  T sum(int l, int r) const {
    assert(l <= r);
    return sum(r) - sum(l);
  }
  int lower_bound(T k) const {
    if (!(T() < k)) return 0;
    std::size_t pos = 0, step = 1;
    while (step * 2 <= static_cast<std::size_t>(n)) step *= 2;
    for (; step; step >>= 1) {
      if (pos + step <= static_cast<std::size_t>(n) && t[pos + step] < k) {
        pos += step;
        k -= t[pos];
      }
    }
    return static_cast<int>(pos);  // pos 個目まででは足りないので添字 pos で初めて届く
  }
};

template <typename T = long long>
struct RangeAddFenwick {
  Fenwick<T> b0, b1;  // sum(r) = b0.sum(r) + b1.sum(r) * r
  explicit RangeAddFenwick(int n = 0) : b0(n), b1(n) {}
  int size() const { return b0.size(); }
  void add(int l, int r, T x) {
    assert(0 <= l && l <= r && r <= size());
    if (l < size()) b0.add(l, -x * static_cast<T>(l)), b1.add(l, x);
    if (r < size()) b0.add(r, x * static_cast<T>(r)), b1.add(r, -x);
  }
  T sum(int r) const { return b0.sum(r) + b1.sum(r) * static_cast<T>(r); }
  T sum(int l, int r) const { return sum(r) - sum(l); }
  T get(int i) const { return sum(i, i + 1); }
};

// 列から作るとき型を省略すると集計型を推論する（整数は 64 bit。vector<int> → Fenwick<long long>）
template <typename U>
Fenwick(const std::vector<U>&) -> Fenwick<default_sum_t<U>>;

}  // namespace amentorimaru
// END cpp/include/data_structure/fenwick.hpp
