#pragma once
// BEGIN https://github.com/amentorimaru/library/blob/main/cpp/include/dp/dp_extra.hpp

// DP-07 個数制限付きナップサック / DP-10 区間 DP / DP-11 連結性を管理する輪郭 DP / DP-12 最大部分配列和
// DP-14 二分探索木の最適化
// 区間は半開区間 [l, r)。
//
// - bounded_knapsack(w, v, c, W)  品 i は重さ w[i] >= 1、価値 v[i]、上限 c[i] 個。重さの和 <= W での価値の最大。
//   余りごとのスライド最大値で O(n W)、空間 O(W)
// - interval_dp(n, cost)  dp[l][r] = min_{l<m<r} dp[l][m] + dp[m][r] + cost(l, m, r)、dp[i][i+1] = 0 の表を返す
//   （dp[l][r] は l < r のときだけ意味を持つ）。例 石の併合なら cost は区間和。O(n³)、空間 O(n²)
// - normalize_labels(s)  輪郭の連結成分ラベル列を「0 は空、現れた順に 1, 2, …」へ付け直す（輪郭 DP の状態の正規化）
// - count_connected_subsets<Count>(H, W, ok)  ok(r, c) が真のマスから選ぶ、空でない 4 近傍連結な部分集合の個数。
//   幅 W の輪郭に連結成分ラベルを持たせる。O(HW × 状態数 × W)（W <= 10 程度）
// - max_subarray(a)  空でない連続区間の最大和 {和, l, r}（同値なら最も左で最も短い区間）。O(n)
// - optimal_bst(p)  キー 0..n-1 の検索頻度 p で、Σ p[i] × (深さ + 1) の最小値（n = 0 なら 0）。Knuth 最適化で O(n²)
// 型の既定: interval_dp の T を省略すると cost の戻り値型から推論（整数は 64 bit）。count_connected_subsets の Count を省略すると long long。

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <deque>
#include <limits>
#include <map>
#include <tuple>
#include <type_traits>
#include <vector>

#include "../base/types.hpp"

namespace amentorimaru {

/// 個数制限付きナップサックの価値の最大を返す。O(nW)
template <typename T>
T bounded_knapsack(const std::vector<int>& w, const std::vector<T>& v, const std::vector<long long>& c, int W) {
  assert(w.size() == v.size() && v.size() == c.size() && W >= 0);
  const T NEG = std::numeric_limits<T>::lowest() / 2;
  std::vector<T> dp(static_cast<std::size_t>(W) + 1, NEG), nx(dp.size());
  dp[0] = T();
  for (std::size_t i = 0; i < w.size(); i++) {
    const int wi = w[i];
    assert(wi >= 1);
    const long long ci = c[i];
    for (int r = 0; r < wi && r <= W; r++) {
      // 位置 j = r + k wi について nx[j] = max_{k - ci <= t <= k} dp[r + t wi] - t v + k v
      std::deque<std::pair<long long, T>> dq;  // (t, dp - t v)
      for (long long k = 0; r + k * wi <= W; k++) {
        const std::size_t j = static_cast<std::size_t>(r + k * wi);
        if (dp[j] > NEG) {
          T val = dp[j] - static_cast<T>(k) * v[i];
          while (!dq.empty() && dq.back().second <= val) dq.pop_back();
          dq.push_back({k, val});
        }
        while (!dq.empty() && dq.front().first < k - ci) dq.pop_front();
        nx[j] = dq.empty() ? NEG : dq.front().second + static_cast<T>(k) * v[i];
      }
    }
    std::swap(dp, nx);
  }
  return *std::max_element(dp.begin(), dp.end());
}

// T を省略すると cost の戻り値型から推論（整数は 64 bit に広げる。int を返す cost でも long long で足す）
/// 区間 DP の表 dp[l][r] = min dp[l][m] + dp[m][r] + cost(l, m, r) を返す。O(n³)
template <typename T0 = void, typename F>
auto interval_dp(int n, F cost) {
  using T = std::conditional_t<std::is_void_v<T0>, default_sum_t<std::decay_t<std::invoke_result_t<F&, int, int, int>>>, T0>;
  const T INF = std::numeric_limits<T>::max();
  std::vector<std::vector<T>> dp(static_cast<std::size_t>(n) + 1, std::vector<T>(static_cast<std::size_t>(n) + 1, INF));
  for (int i = 0; i < n; i++) dp[static_cast<std::size_t>(i)][static_cast<std::size_t>(i + 1)] = T();
  for (int len = 2; len <= n; len++)
    for (int l = 0; l + len <= n; l++) {
      const int r = l + len;
      T best = INF;
      for (int m = l + 1; m < r; m++) {
        T s = dp[static_cast<std::size_t>(l)][static_cast<std::size_t>(m)] + dp[static_cast<std::size_t>(m)][static_cast<std::size_t>(r)] + cost(l, m, r);
        if (s < best) best = s;
      }
      dp[static_cast<std::size_t>(l)][static_cast<std::size_t>(r)] = best;
    }
  return dp;
}

/// 輪郭 DP の連結成分ラベルを出現順に付け直す。O(W)
inline std::vector<char> normalize_labels(const std::vector<char>& s) {
  std::vector<char> mp(s.size() + 1, 0), res(s.size());
  char next = 1;
  for (std::size_t i = 0; i < s.size(); i++) {
    if (s[i] == 0) continue;
    std::size_t c = static_cast<std::size_t>(s[i]);
    if (c >= mp.size()) mp.resize(c + 1, 0);
    if (mp[c] == 0) mp[c] = next++;
    res[i] = mp[c];
  }
  return res;
}

/// ok なマスから選ぶ空でない連結な部分集合の個数を返す（輪郭 DP）。O(HW × 状態数 × W)
template <typename Count = long long, typename Ok>
Count count_connected_subsets(int H, int W, Ok ok) {
  // 状態: 直近 W マス（列 j の最新のマス）のラベル
  std::map<std::vector<char>, Count> cur, nxt;
  cur[std::vector<char>(static_cast<std::size_t>(W), 0)] = Count(1);
  Count done = Count();
  for (int r = 0; r < H; r++)
    for (int c = 0; c < W; c++) {
      nxt.clear();
      const std::size_t j = static_cast<std::size_t>(c);
      for (auto& [s, cnt] : cur) {
        // 選ばない: 列 j の上のマスが輪郭から外れる
        {
          std::vector<char> t = s;
          const char up = t[j];
          t[j] = 0;
          bool alive = up == 0 || std::count(t.begin(), t.end(), up) > 0;
          if (alive) {
            nxt[normalize_labels(t)] += cnt;
          } else if (std::all_of(t.begin(), t.end(), [](char x) { return x == 0; })) {
            done += cnt;  // 成分が閉じ、以後は何も選ばない
          }
        }
        // 選ぶ
        if (ok(r, c)) {
          std::vector<char> t = s;
          const char up = t[j], left = c > 0 ? t[j - 1] : 0;
          char lab = static_cast<char>(W + 1);
          if (up) lab = up;
          if (left) {
            if (up && up != left)
              for (auto& x : t)
                if (x == left) x = up;
            if (!up) lab = left;
          }
          t[j] = lab;
          nxt[normalize_labels(t)] += cnt;
        }
      }
      std::swap(cur, nxt);
    }
  for (auto& [s, cnt] : cur) {
    char mx = *std::max_element(s.begin(), s.end());
    if (mx == 1) done += cnt;
  }
  return done;
}

/// 空でない連続区間の最大和 {和, l, r} を返す。O(n)
template <typename T>
std::tuple<T, int, int> max_subarray(const std::vector<T>& a) {
  assert(!a.empty());
  T best = a[0], cur = a[0];
  int bl = 0, br = 1, cl = 0;
  for (int i = 1; i < static_cast<int>(a.size()); i++) {
    const T x = a[static_cast<std::size_t>(i)];
    if (cur <= T()) cur = x, cl = i;  // 非正の接頭は捨てる（同値なら短い方）
    else cur += x;
    if (best < cur) best = cur, bl = cl, br = i + 1;
  }
  return {best, bl, br};
}

/// 最適二分探索木の Σ p[i] (深さ + 1) の最小値を返す。O(n²)
template <typename T>
T optimal_bst(const std::vector<T>& p) {
  const int n = static_cast<int>(p.size());
  if (n == 0) return T();
  auto z = [](int x) { return static_cast<std::size_t>(x); };
  std::vector<T> ps(z(n) + 1, T());
  for (int i = 0; i < n; i++) ps[z(i + 1)] = ps[z(i)] + p[z(i)];
  // dp[l][r]: キー [l, r) の最小費用、opt[l][r]: 根
  std::vector<std::vector<T>> dp(z(n) + 1, std::vector<T>(z(n) + 1, T()));
  std::vector<std::vector<int>> opt(z(n) + 1, std::vector<int>(z(n) + 1, 0));
  for (int i = 0; i < n; i++) dp[z(i)][z(i + 1)] = p[z(i)], opt[z(i)][z(i + 1)] = i;
  for (int len = 2; len <= n; len++)
    for (int l = 0; l + len <= n; l++) {
      const int r = l + len;
      int a = opt[z(l)][z(r - 1)], b = opt[z(l + 1)][z(r)];
      T best = std::numeric_limits<T>::max();
      int arg = a;
      for (int m = a; m <= b; m++) {
        T s = dp[z(l)][z(m)] + dp[z(m + 1)][z(r)];
        if (s < best) best = s, arg = m;
      }
      dp[z(l)][z(r)] = best + ps[z(r)] - ps[z(l)];
      opt[z(l)][z(r)] = arg;
    }
  return dp[0][z(n)];
}

}  // namespace amentorimaru

// END cpp/include/dp/dp_extra.hpp
