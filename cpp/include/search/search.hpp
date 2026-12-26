#pragma once
// BEGIN https://github.com/amentorimaru/library/blob/main/cpp/include/search/search.hpp

// SEARCH-03 指数探索 / SEARCH-04 整数凸関数の最小化 / SEARCH-05 黄金分割探索
// SEARCH-06 境界の個数を返す二分探索 / SEARCH-07 しゃくとり法 / SEARCH-08 半分全列挙
// SEARCH-09 Floyd の周期検出 / SEARCH-10 ダブリングと区間集約
//
// - exponential_search(lo, pred)  x >= lo で pred が偽…偽真…真と切り替わり、いずれ真になるとき {ng, ok} を返す。
//   ok は真、ng は偽（pred(lo) が真なら ng = lo - 1）で、境界は (ng, ok]。bin_search(ok, ng, pred) で確定する。
//   pred を O(log(距離 + 2)) 回呼ぶ。値があふれる手前で止まる（その場合 ok = 型の最大値）
// - convex_min(l, r, f)  [l, r] の整数で離散凸な f の最小点 {x, f(x)}（最小が複数なら最小の x）。O(log(幅)) 回評価
// - golden_section_min(l, r, f, iter = 100)  単峰（谷型）な実関数の近似最小点。評価 iter + 2 回。
//   値の比較で絞るので最小点の精度は相対 1e-8 程度（f が最小点付近で平らなため）
// - lower_index(v, x) は x 未満の個数、upper_index(v, x) は x 以下の個数（v は昇順）。O(log n)
// - two_pointers(n, can_push, push, pop)  各左端 l について、[l, r) が条件を満たす最大の r を返す。
//   can_push(r) は区間に r を足しても条件を満たすか、push(r)・pop(l) で区間を更新する。
//   条件は部分区間でも成り立つ（単調）こと。can_push・push・pop が O(1) なら O(n)
// - subset_sum(a, target)  和が target になる部分集合のマスク（a の添字のビット）か std::nullopt。
//   n <= 40。O(n 2^(n/2))
// - floyd_cycle(x0, f)  x0, f(x0), f(f(x0)), … の周期に入るまでの長さ mu と周期 lambda。O(mu + lambda) 回遷移
// - Doubling<T, Op> d(next, weight, op, e, K)  状態 v から 1 回で next[v] へ、その重みは weight[v]。
//   d.query(v, k) は k 回（0 <= k <= K）移動した後の状態と、通過した重みを順に op で畳んだ値。
//   構築 O(n log(K + 1))、質問 O(log(k + 1))

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <type_traits>
#include <utility>
#include <vector>

namespace amentorimaru {

/// lo から幅を倍々に広げ、pred が偽から真に変わる境界を挟む {ng, ok} を返す。O(log 距離) 回の評価
template <typename T, typename F>
std::pair<T, T> exponential_search(T lo, F pred) {
  static_assert(std::is_integral<T>::value);
  if (pred(lo)) return {static_cast<T>(lo - 1), lo};
  T ng = lo, step = 1;
  while (true) {
    T cand = ng > std::numeric_limits<T>::max() - step ? std::numeric_limits<T>::max() : static_cast<T>(ng + step);
    if (pred(cand) || cand == std::numeric_limits<T>::max()) return {ng, cand};
    ng = cand;
    if (step <= std::numeric_limits<T>::max() / 2) step = static_cast<T>(step * 2);
  }
}

/// [l, r] で離散凸な f の最小点 {x, f(x)} を返す。O(log 幅) 回の評価
template <typename T, typename F>
auto convex_min(T l, T r, F f) {
  assert(l <= r);
  // f(x + 1) - f(x) >= 0 となる最小の x を探す
  T lo = l, hi = r;
  while (lo < hi) {
    T mid = lo + (hi - lo) / 2;
    if (f(mid + 1) >= f(mid)) {
      hi = mid;
    } else {
      lo = mid + 1;
    }
  }
  return std::make_pair(lo, f(lo));
}

/// 単峰な実関数の近似最小点を返す（黄金分割探索）。iter + 2 回の評価
template <typename F>
double golden_section_min(double l, double r, F f, int iter = 100) {
  const double phi = 0.6180339887498948482;
  double a = r - (r - l) * phi, b = l + (r - l) * phi;
  double fa = f(a), fb = f(b);
  for (int i = 0; i < iter; i++) {
    if (fa < fb) {
      r = b, b = a, fb = fa;
      a = r - (r - l) * phi;
      fa = f(a);
    } else {
      l = a, a = b, fa = fb;
      b = l + (r - l) * phi;
      fb = f(b);
    }
  }
  return (l + r) / 2;
}

/// 昇順の v で x 未満の個数を返す。O(log n)
template <typename T>
int lower_index(const std::vector<T>& v, const T& x) {
  return static_cast<int>(std::lower_bound(v.begin(), v.end(), x) - v.begin());
}
/// 昇順の v で x 以下の個数を返す。O(log n)
template <typename T>
int upper_index(const std::vector<T>& v, const T& x) {
  return static_cast<int>(std::upper_bound(v.begin(), v.end(), x) - v.begin());
}

/// しゃくとり法で各左端 l の最大の右端 r を返す。O(n)
template <typename CanPush, typename Push, typename Pop>
std::vector<int> two_pointers(int n, CanPush can_push, Push push, Pop pop) {
  std::vector<int> res(static_cast<std::size_t>(n));
  int r = 0;
  for (int l = 0; l < n; l++) {
    if (r < l) r = l;
    while (r < n && can_push(r)) push(r++);
    res[static_cast<std::size_t>(l)] = r;
    if (r > l) pop(l);
  }
  return res;
}

/// 和が target になる部分集合のマスクを返す（n <= 40、無ければ nullopt）。O(n 2^(n/2))
inline std::optional<std::uint64_t> subset_sum(const std::vector<long long>& a, long long target) {
  const int n = static_cast<int>(a.size());
  assert(n <= 40);
  const int h = n / 2;
  auto sums = [&](int from, int len) {
    std::vector<std::pair<long long, std::uint64_t>> s = {{0, 0}};
    for (int i = 0; i < len; i++) {
      const std::size_t m = s.size();
      for (std::size_t j = 0; j < m; j++) s.emplace_back(s[j].first + a[static_cast<std::size_t>(from + i)], s[j].second | (std::uint64_t{1} << i));
    }
    std::sort(s.begin(), s.end());
    return s;
  };
  auto L = sums(0, h), R = sums(h, n - h);
  for (auto& [x, m] : L) {
    auto it = std::lower_bound(R.begin(), R.end(), std::make_pair(target - x, std::uint64_t{0}));
    if (it != R.end() && it->first == target - x) return m | (it->second << h);
  }
  return std::nullopt;
}

/// x0 から f を繰り返す列の {周期前の長さ mu, 周期 lambda} を返す。O(mu + lambda) 回の遷移
template <typename T, typename F>
std::pair<long long, long long> floyd_cycle(const T& x0, F f) {
  T slow = f(x0), fast = f(f(x0));
  while (!(slow == fast)) slow = f(slow), fast = f(f(fast));
  long long mu = 0;
  slow = x0;
  while (!(slow == fast)) slow = f(slow), fast = f(fast), mu++;
  long long lambda = 1;
  fast = f(slow);
  while (!(slow == fast)) fast = f(fast), lambda++;
  return {mu, lambda};
}

/// ダブリング（k 回移動した先と通過した重みの積）
template <typename T, typename Op>
struct Doubling {
  int n = 0, LOG = 1;
  std::vector<std::vector<int>> nxt;
  std::vector<std::vector<T>> agg;
  Op op;
  T e;

  /// 遷移 next・重み weight・op・単位元 e・最大回数 K で作る。O(n log K)
  Doubling(const std::vector<int>& next, const std::vector<T>& weight, Op op_, T e_, long long K)
      : n(static_cast<int>(next.size())), op(op_), e(e_) {
    assert(next.size() == weight.size() && K >= 0);
    while ((1LL << LOG) <= K) LOG++;
    nxt.assign(static_cast<std::size_t>(LOG), next);
    agg.assign(static_cast<std::size_t>(LOG), weight);
    for (int v : next) assert(0 <= v && v < n);
    for (std::size_t k = 1; k < nxt.size(); k++) {
      for (std::size_t v = 0; v < next.size(); v++) {
        auto mid = static_cast<std::size_t>(nxt[k - 1][v]);
        nxt[k][v] = nxt[k - 1][mid];
        agg[k][v] = op(agg[k - 1][v], agg[k - 1][mid]);
      }
    }
  }

  /// v から k 回移動した {状態, 重みの積} を返す。O(log k)
  std::pair<int, T> query(int v, long long k) const {
    assert(0 <= v && v < n && 0 <= k && k < (1LL << LOG));
    T acc = e;
    for (std::size_t b = 0; k; b++, k >>= 1) {
      if (k & 1) {
        acc = op(acc, agg[b][static_cast<std::size_t>(v)]);
        v = nxt[b][static_cast<std::size_t>(v)];
      }
    }
    return {v, acc};
  }
};

}  // namespace amentorimaru
// END cpp/include/search/search.hpp
