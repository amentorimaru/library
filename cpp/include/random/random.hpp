#pragma once
// BEGIN https://github.com/amentorimaru/library/blob/main/cpp/include/random/random.hpp

// RNG-02〜07 乱数
// 参考: Nyaan's Library (https://github.com/NyaanNyaan/library, CC0)
//
// 契約
// - rng()              64 bit xorshift。[0, 2^64) の非零値。状態は全関数で共有（スレッド非安全）。
// - rng(l, r)          閉区間 [l, r] の整数。l <= r。
// - randint(l, r)      半開区間 [l, r) の整数。l < r。
//   区間幅は符号なしで計算するため i64 の全域でもオーバーフローしない。
//   剰余を使うので幅 w に対し各値の確率の偏りは w / 2^64 以下（許容する）。
// - randset(l, r, n)   [l, r) から重複なく n 個を昇順で返す。0 <= n <= r - l。期待 O(n log n)。
// - rnd()              [0, 1) の実数。上位 53 bit を使うので 1 には達しない。
// - rnd(l, r)          [l, r) の実数。l < r（有限値）。
// - randshf(v)         Fisher-Yates によるその場シャッフル。O(n)。
// - random_permutation(n)  0..n-1 の一様な順列。O(n)
// - WeightedSampler s(w)   非負の重み列（総和は正）。s() は重みに比例した添字。構築 O(n)、抽選 O(log n)
// - normal(mean, sd)    正規乱数（Box-Muller）。sd >= 0。O(1)
// - get_state() / set_state(x)  乱数器の状態（1 語）の保存と復元。x は非零

#include <algorithm>
#include <cassert>
#include <cmath>
#include <unordered_set>
#include <utility>
#include <vector>

#include "seed.hpp"

namespace amentorimaru {
namespace random {

using i64 = long long;
using u64 = unsigned long long;

inline u64& state() {
  static u64 _x = internal::seed();
  return _x;
}

/// 64 bit の乱数を返す。O(1)
inline u64 rng() {
  u64& _x = state();
  return _x ^= _x << 7, _x ^= _x >> 9;
}

/// 乱数器の状態を返す。O(1)
inline u64 get_state() { return state(); }
/// 乱数器の状態を x（非零）にする。O(1)
inline void set_state(u64 x) {
  assert(x != 0);
  state() = x;
}

namespace detail {
// [0, w) の一様整数。w == 0 は 2^64 を表す。
inline u64 below(u64 w) { return w == 0 ? rng() : rng() % w; }
inline i64 offset(i64 l, u64 d) { return static_cast<i64>(static_cast<u64>(l) + d); }
}  // namespace detail

// [l, r]
/// 閉区間 [l, r] の整数を返す。O(1)
inline i64 rng(i64 l, i64 r) {
  assert(l <= r);
  return detail::offset(l, detail::below(static_cast<u64>(r) - static_cast<u64>(l) + 1));
}

// [l, r)
/// 半開区間 [l, r) の整数を返す。O(1)
inline i64 randint(i64 l, i64 r) {
  assert(l < r);
  return detail::offset(l, detail::below(static_cast<u64>(r) - static_cast<u64>(l)));
}

// choose n numbers from [l, r) without overlapping (sorted)
/// [l, r) から重複なく n 個を昇順で返す。期待 O(n log n)
inline std::vector<i64> randset(i64 l, i64 r, i64 n) {
  assert(l <= r && 0 <= n);
  const u64 w = static_cast<u64>(r) - static_cast<u64>(l);
  assert(static_cast<u64>(n) <= w);
  // Floyd の方法。オフセット空間 [0, w) で選ぶ。
  std::unordered_set<u64> s;
  s.reserve(static_cast<std::size_t>(n) * 2);
  std::vector<i64> ret;
  ret.reserve(static_cast<std::size_t>(n));
  for (u64 j = w - static_cast<u64>(n); j < w; ++j) {
    u64 t = detail::below(j + 1);  // [0, j]
    if (!s.insert(t).second) {
      s.insert(j);
      t = j;
    }
    ret.push_back(detail::offset(l, t));
  }
  std::sort(ret.begin(), ret.end());
  return ret;
}

// [0.0, 1.0)
/// [0, 1) の実数を返す。O(1)
inline double rnd() { return static_cast<double>(rng() >> 11) * 0x1.0p-53; }

// [l, r)
/// [l, r) の実数を返す。O(1)
inline double rnd(double l, double r) {
  assert(l < r);
  double x = l + rnd() * (r - l);
  return x < r ? x : std::nextafter(r, l);  // 丸めで r に達した場合
}

/// v をその場でシャッフルする。O(n)
template <typename T>
void randshf(std::vector<T>& v) {
  const i64 n = static_cast<i64>(v.size());
  for (i64 i = 1; i < n; i++) std::swap(v[i], v[randint(0, i + 1)]);
}

/// 0..n−1 の一様な順列を返す。O(n)
inline std::vector<int> random_permutation(int n) {
  assert(0 <= n);
  std::vector<int> p(static_cast<std::size_t>(n));
  for (int i = 0; i < n; i++) p[static_cast<std::size_t>(i)] = i;
  randshf(p);
  return p;
}

/// 重みに比例して添字を抽選する
struct WeightedSampler {
  std::vector<double> prefix;  // prefix[i] = w[0] + ... + w[i]

  /// 非負の重み列 w から作る。O(n)
  template <typename T>
  explicit WeightedSampler(const std::vector<T>& w) : prefix(w.size()) {
    double sum = 0;
    for (std::size_t i = 0; i < w.size(); i++) {
      assert(w[i] >= 0);
      sum += static_cast<double>(w[i]);
      prefix[i] = sum;
    }
    assert(sum > 0);
  }
  /// 重みに比例した添字を返す。O(log n)
  int operator()() const {
    // prefix[i] > x となる最初の i。prefix[i-1] <= x なので w[i] > 0 になる
    const double x = rnd() * prefix.back();
    std::size_t i = static_cast<std::size_t>(std::upper_bound(prefix.begin(), prefix.end(), x) - prefix.begin());
    if (i == prefix.size()) {  // 丸めで x が総和に達した場合は重みが正の最後の添字
      i = prefix.size() - 1;
      while (i > 0 && prefix[i] == prefix[i - 1]) --i;
    }
    return static_cast<int>(i);
  }
};

/// 正規乱数を返す。O(1)
inline double normal(double mean = 0.0, double sd = 1.0) {
  assert(sd >= 0);
  double u = 1.0 - rnd();  // (0, 1]
  double v = rnd();
  return mean + sd * std::sqrt(-2.0 * std::log(u)) * std::cos(6.283185307179586476925 * v);
}

}  // namespace random
}  // namespace amentorimaru
// END cpp/include/random/random.hpp
