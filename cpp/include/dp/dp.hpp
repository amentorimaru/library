#pragma once
// BEGIN https://github.com/amentorimaru/library/blob/main/cpp/include/dp/dp.hpp

// DP-01 LIS と復元 / DP-02 最長共通部分列と復元 / DP-03 編集距離 / DP-04 部分和 bitset
// DP-05 重さ基準のナップサック / DP-06 価値基準のナップサック / DP-08 巡回セールスマン / DP-09 桁 DP
// DP-13 最大長方形
//
// - lis(a, strict = true)  最長の狭義増加（strict = false なら非減少）部分列の添字列。O(n log n)
//   例 [3,1,2,2,4] → 狭義は長さ 3、非減少は長さ 4
// - lcs(a, b)  最長共通部分列（vector なら vector、string なら string）。O(nm)、空間 O(nm)
// - edit_distance(a, b)  挿入・削除・置換をそれぞれ 1 回とした最小回数。O(nm)、空間 O(m)
// - subset_sums(a, S)  a の部分和として作れる 0..S の各値か（char の 0/1）。a は非負。O(n S / 64)
// - knapsack_by_weight(w, v, W)  0-1 ナップサック。重さの和 <= W での価値の最大。O(n W)、空間 O(W)
// - knapsack_by_value(w, v, W)  価値 v は非負整数。dp[価値] = 最小の重さで解く。O(n Σv)、空間 O(Σv)
// - tsp(dist)  0 から出て全頂点を 1 回ずつ訪れて 0 に戻る最小費用（辺が無ければ infinity<T>()）。
//   n = 1 なら 0。到達できなければ infinity<T>()。O(n² 2^n)、空間 O(n 2^n)
// - digit_dp<Count>(upper, states, init, next, accept, base = 10)
//   長さ |upper| の数字列（先頭ゼロを含む。0..upper の各数に対応）のうち、init から各桁 d で
//   s = next(s, d) と遷移し（-1 は棄却）、最後に accept(s) が真になるものの個数。O(桁数 × 状態数 × 基数)
// - largest_rectangle(h)  ヒストグラム h の最大長方形の面積。O(n)
//   largest_rectangle(H, W, ok)  ok(r, c) が真のマスだけからなる軸平行長方形の最大面積。O(HW)
// 型の既定: digit_dp の Count を省略すると long long。

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <string>
#include <type_traits>
#include <vector>

#include "../base/base.hpp"

namespace amentorimaru {

/// 最長増加部分列の添字列を返す（strict = false で非減少）。O(n log n)
template <typename T>
std::vector<int> lis(const std::vector<T>& a, bool strict = true) {
  const std::size_t n = a.size();
  std::vector<int> tail_idx, prev(n, -1);  // tail_idx[k] は長さ k+1 の増加列の末尾で最小のものの添字
  for (std::size_t i = 0; i < n; i++) {
    auto cmp = [&](int j, const T& x) { return strict ? a[static_cast<std::size_t>(j)] < x : !(x < a[static_cast<std::size_t>(j)]); };
    std::size_t k = static_cast<std::size_t>(std::lower_bound(tail_idx.begin(), tail_idx.end(), a[i], cmp) - tail_idx.begin());
    if (k > 0) prev[i] = tail_idx[k - 1];
    if (k == tail_idx.size()) {
      tail_idx.push_back(static_cast<int>(i));
    } else {
      tail_idx[k] = static_cast<int>(i);
    }
  }
  std::vector<int> res;
  for (int i = tail_idx.empty() ? -1 : tail_idx.back(); i >= 0; i = prev[static_cast<std::size_t>(i)]) res.push_back(i);
  std::reverse(res.begin(), res.end());
  return res;
}

/// 最長共通部分列を返す（vector か string）。O(nm)
template <typename C>
C lcs(const C& a, const C& b) {
  const std::size_t n = a.size(), m = b.size();
  std::vector<std::vector<int>> dp(n + 1, std::vector<int>(m + 1, 0));
  for (std::size_t i = 0; i < n; i++)
    for (std::size_t j = 0; j < m; j++)
      dp[i + 1][j + 1] = a[i] == b[j] ? dp[i][j] + 1 : std::max(dp[i][j + 1], dp[i + 1][j]);
  C res;
  for (std::size_t i = n, j = m; i > 0 && j > 0;) {
    if (a[i - 1] == b[j - 1]) {
      res.push_back(a[i - 1]);
      --i, --j;
    } else if (dp[i - 1][j] >= dp[i][j - 1]) {
      --i;
    } else {
      --j;
    }
  }
  std::reverse(res.begin(), res.end());
  return res;
}

/// 編集距離を返す。O(nm)
template <typename C>
int edit_distance(const C& a, const C& b) {
  const std::size_t m = b.size();
  std::vector<int> dp(m + 1);
  for (std::size_t j = 0; j <= m; j++) dp[j] = static_cast<int>(j);
  for (std::size_t i = 1; i <= a.size(); i++) {
    int diag = dp[0];
    dp[0] = static_cast<int>(i);
    for (std::size_t j = 1; j <= m; j++) {
      int up = dp[j];
      dp[j] = std::min({dp[j] + 1, dp[j - 1] + 1, diag + (a[i - 1] == b[j - 1] ? 0 : 1)});
      diag = up;
    }
  }
  return dp[m];
}

/// 部分和として作れる 0..S の各値かを返す（a は非負）。O(nS / 64)
template <typename T>
std::vector<char> subset_sums(const std::vector<T>& a, int S) {
  assert(S >= 0);
  const std::size_t words = static_cast<std::size_t>(S) / 64 + 1;
  std::vector<std::uint64_t> bs(words, 0);
  bs[0] = 1;
  for (const T& x : a) {
    assert(x >= 0);
    if (x > S) continue;
    const std::size_t sh = static_cast<std::size_t>(x), ws = sh / 64, bsft = sh % 64;
    for (std::size_t i = words; i-- > ws;) {  // bs |= bs << x（上位から）
      std::uint64_t v = bs[i - ws] << bsft;
      if (bsft && i - ws >= 1) v |= bs[i - ws - 1] >> (64 - bsft);
      bs[i] |= v;
    }
  }
  std::vector<char> res(static_cast<std::size_t>(S) + 1);
  for (std::size_t s = 0; s < res.size(); s++) res[s] = static_cast<char>(bs[s / 64] >> (s % 64) & 1);
  return res;
}

/// 0-1 ナップサックの重さ cap 以下での価値の最大を返す。O(n cap)
template <typename W, typename V>
V knapsack_by_weight(const std::vector<W>& w, const std::vector<V>& v, W cap) {
  assert(w.size() == v.size() && cap >= 0);
  std::vector<V> dp(static_cast<std::size_t>(cap) + 1, V(0));
  for (std::size_t i = 0; i < w.size(); i++) {
    assert(w[i] >= 0);
    if (w[i] > cap) continue;
    for (std::size_t c = static_cast<std::size_t>(cap) + 1; c-- > static_cast<std::size_t>(w[i]);)
      dp[c] = std::max(dp[c], dp[c - static_cast<std::size_t>(w[i])] + v[i]);
  }
  return dp.back();
}

/// 価値で DP する 0-1 ナップサック（価値は非負整数）。O(n Σv)
template <typename W, typename V>
V knapsack_by_value(const std::vector<W>& w, const std::vector<V>& v, W cap) {
  assert(w.size() == v.size());
  std::size_t total = 0;
  for (V x : v) {
    assert(x >= 0);
    total += static_cast<std::size_t>(x);
  }
  const W INF = infinity<W>();
  std::vector<W> dp(total + 1, INF);  // dp[価値] = 最小の重さ
  dp[0] = 0;
  for (std::size_t i = 0; i < w.size(); i++) {
    const std::size_t vi = static_cast<std::size_t>(v[i]);
    for (std::size_t s = total + 1; s-- > vi;)
      if (dp[s - vi] != INF) dp[s] = std::min(dp[s], dp[s - vi] + w[i]);
  }
  for (std::size_t s = total + 1; s-- > 0;)
    if (dp[s] <= cap) return static_cast<V>(s);
  return V(0);
}

/// 巡回セールスマン（0 から全頂点を回って戻る最小費用）を返す。O(n² 2^n)
template <typename T>
T tsp(const std::vector<std::vector<T>>& dist) {
  const int n = static_cast<int>(dist.size());
  assert(1 <= n && n <= 25);
  const T INF = infinity<T>();
  if (n == 1) return T(0);
  const std::size_t full = std::size_t{1} << n;
  std::vector<std::vector<T>> dp(full, std::vector<T>(static_cast<std::size_t>(n), INF));
  dp[1][0] = 0;
  for (std::size_t s = 1; s < full; s += 2) {  // 頂点 0 を含む集合のみ
    for (int v = 0; v < n; v++) {
      T cur = dp[s][static_cast<std::size_t>(v)];
      if (cur == INF) continue;
      for (int u = 0; u < n; u++) {
        if (s >> u & 1) continue;
        T c = dist[static_cast<std::size_t>(v)][static_cast<std::size_t>(u)];
        if (c == INF) continue;
        chmin(dp[s | (std::size_t{1} << u)][static_cast<std::size_t>(u)], cur + c);
      }
    }
  }
  T best = INF;
  for (int v = 1; v < n; v++) {
    T a = dp[full - 1][static_cast<std::size_t>(v)], c = dist[static_cast<std::size_t>(v)][0];
    if (a != INF && c != INF) chmin(best, a + c);
  }
  return best;
}

/// upper 以下の数字列のうち状態遷移で accept になる個数を返す（桁 DP）。O(桁数 × 状態数 × 基数)
template <typename Count = long long, typename Next, typename Accept>
Count digit_dp(const std::string& upper, int states, int init, Next next, Accept accept, int base = 10) {
  assert(0 <= init && init < states && 2 <= base && base <= 36);
  auto digit = [&](char ch) {
    int d = '0' <= ch && ch <= '9' ? ch - '0' : 'a' <= ch && ch <= 'z' ? ch - 'a' + 10 : ch - 'A' + 10;
    assert(0 <= d && d < base);
    return d;
  };
  const std::size_t S = static_cast<std::size_t>(states);
  std::vector<Count> free_(S, Count(0)), nfree(S);  // free_ は既に upper 未満が確定した列
  int tight = init;                                  // upper と一致し続けている列の状態（-1 は棄却済み）
  for (char ch : upper) {
    const int lim = digit(ch);
    std::fill(nfree.begin(), nfree.end(), Count(0));
    for (std::size_t s = 0; s < S; s++) {
      if (free_[s] == Count(0)) continue;
      for (int d = 0; d < base; d++) {
        int t = next(static_cast<int>(s), d);
        if (t >= 0) nfree[static_cast<std::size_t>(t)] += free_[s];
      }
    }
    if (tight >= 0) {
      for (int d = 0; d < lim; d++) {
        int t = next(tight, d);
        if (t >= 0) nfree[static_cast<std::size_t>(t)] += Count(1);
      }
      tight = next(tight, lim);
    }
    std::swap(free_, nfree);
  }
  Count res(0);
  for (std::size_t s = 0; s < S; s++)
    if (accept(static_cast<int>(s))) res += free_[s];
  if (tight >= 0 && accept(tight)) res += Count(1);
  return res;
}

/// ヒストグラムの最大長方形の面積を返す。O(n)
template <typename T>
long long largest_rectangle(const std::vector<T>& h) {
  std::vector<std::size_t> st;
  long long best = 0;
  for (std::size_t i = 0; i <= h.size(); i++) {
    long long cur = i < h.size() ? static_cast<long long>(h[i]) : 0;
    while (!st.empty() && static_cast<long long>(h[st.back()]) >= cur) {
      long long height = static_cast<long long>(h[st.back()]);
      st.pop_back();
      long long left = st.empty() ? 0 : static_cast<long long>(st.back()) + 1;
      best = std::max(best, height * (static_cast<long long>(i) - left));
    }
    st.push_back(i);
  }
  return best;
}

/// ok なマスだけからなる最大長方形の面積を返す。O(HW)
template <typename F>
long long largest_rectangle(int H, int W, F ok) {
  std::vector<int> h(static_cast<std::size_t>(W), 0);
  long long best = 0;
  for (int r = 0; r < H; r++) {
    for (int c = 0; c < W; c++) h[static_cast<std::size_t>(c)] = ok(r, c) ? h[static_cast<std::size_t>(c)] + 1 : 0;
    best = std::max(best, largest_rectangle(h));
  }
  return best;
}

}  // namespace amentorimaru
// END cpp/include/dp/dp.hpp
