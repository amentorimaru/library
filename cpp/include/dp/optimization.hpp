#pragma once
// BEGIN https://github.com/amentorimaru/library/blob/main/cpp/include/dp/optimization.hpp

// OPT-01 単調 Convex Hull Trick / OPT-02 動的 Convex Hull Trick / OPT-03 Li Chao Tree / OPT-04 線分追加 Li Chao Tree
// OPT-05 Slope Trick / OPT-06 分割統治 DP 最適化 / OPT-07 Knuth 最適化 / OPT-08 Monotone Minima / OPT-09 SMAWK
// OPT-10 Aliens Trick / OPT-11 凸 min-plus 畳み込み / OPT-12 LARSCH 法
// 直線 ax + b の最小値を扱う（最大値は符号を反転して使う）。T は整数型を想定し、比較は __int128 で行う。
//
// - MonotoneCHT<T> h  add(a, b) は傾き a が単調非増加の順。query(x) は任意の x で O(log n)、
//   query_monotone(x) は x が単調非減少の順で償却 O(1)。空なら assert
// - DynamicCHT<T> h  任意順の add(a, b)、query(x)。std::multiset で償却 O(log n)。空なら assert
// - LiChaoTree<T> t(lo, hi)  x は整数 [lo, hi)。add_line(a, b)、add_segment(l, r, a, b)（x ∈ [l, r) だけ有効）、
//   query(x) はその点の最小値（直線が無ければ std::numeric_limits<T>::max()）。
//   節点は必要な分だけ作る。直線 O(log U)、線分 O(log² U)、質問 O(log U)
// - SlopeTrick<T> f  凸区分線形関数（初期 0）。add_const(c)、add_x_minus_a(a)（max(0, x - a)）、
//   add_a_minus_x(a)（max(0, a - x)）、add_abs(a)、prefix_min()（f(x) ← min_{y<=x} f(y)）、suffix_min()、
//   sliding_min(a, b)（f(x) ← min_{x-b<=y<=x-a} f(y)、a <= b）、shift(a)（f(x) ← f(x - a)）、
//   min() と argmin()（{L, R}、無限側は ±max）。get(x) は O(n)。各更新 O(log n)、平行移動 O(1)
// - divide_and_conquer_dp(prev, cost)  next[i] = min_{0<=j<i} prev[j] + cost(j, i)（i = 1..n、next[0] = max）。
//   最適な j が i について単調なとき O(n log n) 回の評価。prev[j] が max の j は使わない
// - knuth_dp(n, cost)  dp[l][r] = min_{l<m<r} dp[l][m] + dp[m][r] + cost(l, r)、dp[i][i+1] = 0。
//   cost が四辺形不等式と区間包含単調性を満たすとき O(n²)。dp[0][n] を返す（n <= 1 なら 0）
// - monotone_minima(n, m, f)  各行 i の最小値を取る列（同値は最も左）。最小列が行について単調非減少のとき
//   O(n + m log n) 回の f(i, j) 評価
// - smawk(n, m, f)  全単調（totally monotone）な行列の各行の最小列（同値は最も左）。O(n + m) 回の評価
// - aliens(k, solve, lo, hi)  回数 c ごとの最適値 g(c) が離散凸（整数）のとき g(k)。
//   solve(λ) は min_x (費用 + λ × 回数) とその最小値を取る解の「最小の回数」を {値, 回数} で返す。
//   λ を [lo, hi] で二分探索し、O(log(hi - lo + 1)) 回 solve を呼ぶ。範囲内で回数 <= k となる λ が必要
// - min_plus_convex(a, b)  a, b が凸のとき c[k] = min_{i+j=k} a[i] + b[j]。O(n + m)
// - larsch(n, f)  dp[0] = 0、dp[j] = min_{i<j} dp[i] + f(i, j)（0 <= i < j < n）。f が Monge のとき
//   O(n log n) 回の f 評価（簡易版 LARSCH）
// 型の既定: MonotoneCHT・DynamicCHT・LiChaoTree・SlopeTrick の T を省略すると long long。knuth_dp・larsch の T を省略すると cost の戻り値型から推論（整数は 64 bit に広げる）。

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <deque>
#include <functional>
#include <limits>
#include <queue>
#include <set>
#include <type_traits>
#include <utility>
#include <vector>

#include "../base/types.hpp"

namespace amentorimaru {

namespace opt_detail {
inline std::size_t z(int x) { return static_cast<std::size_t>(x); }
template <typename T>
T floor_div(T a, T b) {
  return a / b - ((a % b != 0) && ((a < 0) != (b < 0)));
}
}  // namespace opt_detail

/// 傾きが単調な順に直線を加える Convex Hull Trick（最小値）
template <typename T = long long>
struct MonotoneCHT {
  std::deque<std::pair<T, T>> ls;  // (a, b)、a は狭義減少
  // l2 が l1, l3 の下に一度も出ないなら不要
  static bool bad(const std::pair<T, T>& l1, const std::pair<T, T>& l2, const std::pair<T, T>& l3) {
    // 交点 x12 >= x23 なら l2 は不要
    using W = __int128;
    return W(l2.second - l1.second) * W(l2.first - l3.first) >= W(l3.second - l2.second) * W(l1.first - l2.first);
  }
  /// 直線 ax + b を加える（a は単調非増加の順）。償却 O(1)
  void add(T a, T b) {
    assert(ls.empty() || a <= ls.back().first);
    if (!ls.empty() && ls.back().first == a) {
      if (ls.back().second <= b) return;
      ls.pop_back();
    }
    std::pair<T, T> l{a, b};
    while (ls.size() >= 2 && bad(ls[ls.size() - 2], ls.back(), l)) ls.pop_back();
    ls.push_back(l);
  }
  static T eval(const std::pair<T, T>& l, T x) { return l.first * x + l.second; }
  /// x での最小値を返す。O(log n)
  T query(T x) const {
    assert(!ls.empty());
    std::size_t lo = 0, hi = ls.size() - 1;
    while (lo < hi) {
      std::size_t m = (lo + hi) / 2;
      if (eval(ls[m], x) <= eval(ls[m + 1], x)) hi = m;
      else lo = m + 1;
    }
    return eval(ls[lo], x);
  }
  /// x が単調非減少の順で最小値を返す。償却 O(1)
  T query_monotone(T x) {
    assert(!ls.empty());
    while (ls.size() >= 2 && eval(ls[0], x) >= eval(ls[1], x)) ls.pop_front();
    return eval(ls[0], x);
  }
  /// 空か。O(1)
  bool empty() const { return ls.empty(); }
};

/// 任意の順に直線を加える Convex Hull Trick（最小値）
template <typename T = long long>
struct DynamicCHT {
  // 最大値版（KACTL LineContainer）を符号反転で使う
  struct Line {
    mutable T k, m, p;
    bool operator<(const Line& o) const { return k < o.k; }
    bool operator<(T x) const { return p < x; }
  };
  std::multiset<Line, std::less<>> s;
  static constexpr T INF = std::numeric_limits<T>::max();
  bool isect(typename std::multiset<Line, std::less<>>::iterator x, typename std::multiset<Line, std::less<>>::iterator y) {
    if (y == s.end()) return x->p = INF, false;
    if (x->k == y->k) x->p = x->m > y->m ? INF : -INF;
    else x->p = opt_detail::floor_div<T>(y->m - x->m, x->k - y->k);
    return x->p >= y->p;
  }
  /// 直線 ax + b を加える。償却 O(log n)
  void add(T a, T b) {
    T k = -a, m = -b;
    auto z = s.insert({k, m, 0}), y = z++, x = y;
    while (isect(y, z)) z = s.erase(z);
    if (x != s.begin() && isect(--x, y)) isect(x, y = s.erase(y));
    while ((y = x) != s.begin() && (--x)->p >= y->p) isect(x, s.erase(y));
  }
  /// x での最小値を返す。O(log n)
  T query(T x) const {
    assert(!s.empty());
    auto l = *s.lower_bound(x);
    return -(l.k * x + l.m);
  }
  /// 空か。O(1)
  bool empty() const { return s.empty(); }
};

/// 整数 x ∈ [lo, hi) の直線・線分の最小値（Li Chao Tree）
template <typename T = long long>
struct LiChaoTree {
  struct Node {
    T a, b;
    int l = -1, r = -1;
    bool has = false;
  };
  long long lo, hi;
  std::vector<Node> t;
  /// 範囲 [lo, hi) で作る
  LiChaoTree(long long lo_, long long hi_) : lo(lo_), hi(hi_) {
    assert(lo < hi);
    t.push_back({});
  }
  static T eval(T a, T b, long long x) { return a * static_cast<T>(x) + b; }
  int child(int v, bool right) {
    int c = right ? t[opt_detail::z(v)].r : t[opt_detail::z(v)].l;
    if (c >= 0) return c;
    c = static_cast<int>(t.size());
    t.push_back({});
    if (right) t[opt_detail::z(v)].r = c;
    else t[opt_detail::z(v)].l = c;
    return c;
  }
  void insert(int v, long long l, long long r, T a, T b) {
    while (true) {
      Node& nd = t[opt_detail::z(v)];
      if (!nd.has) {
        nd.a = a, nd.b = b, nd.has = true;
        return;
      }
      long long m = l + (r - l) / 2;
      bool lef = eval(a, b, l) < eval(nd.a, nd.b, l), mid = eval(a, b, m) < eval(nd.a, nd.b, m);
      if (mid) std::swap(nd.a, a), std::swap(nd.b, b);
      if (r - l == 1) return;
      if (lef != mid) {
        v = child(v, false), r = m;
      } else {
        v = child(v, true), l = m;
      }
    }
  }
  /// 直線 ax + b を加える。O(log U)
  void add_line(T a, T b) { insert(0, lo, hi, a, b); }
  /// x ∈ [l, r) だけで有効な線分を加える。O(log² U)
  void add_segment(long long l, long long r, T a, T b) {
    l = std::max(l, lo), r = std::min(r, hi);
    if (l >= r) return;
    auto rec = [&](auto&& self, int v, long long nl, long long nr) -> void {
      if (r <= nl || nr <= l) return;
      if (l <= nl && nr <= r) {
        insert(v, nl, nr, a, b);
        return;
      }
      long long m = nl + (nr - nl) / 2;
      if (l < m) self(self, child(v, false), nl, m);
      if (m < r) self(self, child(v, true), m, nr);
    };
    rec(rec, 0, lo, hi);
  }
  /// x での最小値を返す（無ければ max）。O(log U)
  T query(long long x) const {
    assert(lo <= x && x < hi);
    T res = std::numeric_limits<T>::max();
    int v = 0;
    long long l = lo, r = hi;
    while (v >= 0) {
      const Node& nd = t[opt_detail::z(v)];
      if (nd.has) res = std::min(res, eval(nd.a, nd.b, x));
      long long m = l + (r - l) / 2;
      if (x < m) v = nd.l, r = m;
      else v = nd.r, l = m;
    }
    return res;
  }
};

/// 凸区分線形関数（Slope Trick、初期 0）
template <typename T = long long>
struct SlopeTrick {
  static constexpr T INF = std::numeric_limits<T>::max() / 4;
  T min_f = T(), add_l = T(), add_r = T();
  std::priority_queue<T> L;
  std::priority_queue<T, std::vector<T>, std::greater<T>> R;
  T top_l() const { return L.empty() ? -INF : L.top() + add_l; }
  T top_r() const { return R.empty() ? INF : R.top() + add_r; }
  void push_l(T a) { L.push(a - add_l); }
  void push_r(T a) { R.push(a - add_r); }
  T pop_l() {
    T x = top_l();
    if (!L.empty()) L.pop();
    return x;
  }
  T pop_r() {
    T x = top_r();
    if (!R.empty()) R.pop();
    return x;
  }
  /// 最小値を返す。O(1)
  T min() const { return min_f; }
  /// 最小値を取る区間 {L, R} を返す。O(1)
  std::pair<T, T> argmin() const { return {top_l(), top_r()}; }
  /// 定数 c を加える。O(1)
  void add_const(T c) { min_f += c; }
  /// max(0, x − a) を加える。O(log n)
  void add_x_minus_a(T a) {
    min_f += std::max(T(), top_l() - a);
    push_l(a);
    push_r(pop_l());
  }
  /// max(0, a − x) を加える。O(log n)
  void add_a_minus_x(T a) {
    min_f += std::max(T(), a - top_r());
    push_r(a);
    push_l(pop_r());
  }
  /// |x − a| を加える。O(log n)
  void add_abs(T a) {
    add_x_minus_a(a);
    add_a_minus_x(a);
  }
  /// f(x) ← min_{y <= x} f(y)。O(1)
  void prefix_min() { R = decltype(R)(); }
  /// f(x) ← min_{y >= x} f(y)。O(1)
  void suffix_min() { L = decltype(L)(); }
  /// f(x) ← min_{x−b <= y <= x−a} f(y)（a <= b）。O(1)
  void sliding_min(T a, T b) {
    assert(a <= b);
    add_l += a, add_r += b;
  }
  /// f(x) ← f(x − a)。O(1)
  void shift(T a) { sliding_min(a, a); }
  /// f(x) を返す。O(n)
  T get(T x) const {
    T res = min_f;
    auto l = L;
    while (!l.empty()) res += std::max(T(), l.top() + add_l - x), l.pop();
    auto r = R;
    while (!r.empty()) res += std::max(T(), x - (r.top() + add_r)), r.pop();
    return res;
  }
};

/// next[i] = min_{j<i} prev[j] + cost(j, i) を分割統治で返す（最適 j が単調）。O(n log n) 回の評価
template <typename T, typename F>
std::vector<T> divide_and_conquer_dp(const std::vector<T>& prev, F cost) {
  const int n = static_cast<int>(prev.size()) - 1;
  const T INF = std::numeric_limits<T>::max();
  std::vector<T> nx(prev.size(), INF);
  auto rec = [&](auto&& self, int l, int r, int optl, int optr) -> void {
    if (l > r) return;
    int m = (l + r) / 2, best = optl;
    T bv = INF;
    for (int j = optl; j <= std::min(optr, m - 1); j++) {
      if (prev[opt_detail::z(j)] == INF) continue;
      T v = prev[opt_detail::z(j)] + cost(j, m);
      if (v < bv) bv = v, best = j;
    }
    nx[opt_detail::z(m)] = bv;
    self(self, l, m - 1, optl, best);
    self(self, m + 1, r, best, optr);
  };
  if (n >= 1) rec(rec, 1, n, 0, n - 1);
  return nx;
}

/// 区間 DP を Knuth 最適化で解き dp[0][n] を返す。O(n²)
template <typename T0 = void, typename F>
auto knuth_dp(int n, F cost) {
  using T = std::conditional_t<std::is_void_v<T0>, default_sum_t<std::decay_t<std::invoke_result_t<F&, int, int>>>, T0>;
  if (n <= 1) return T();
  auto z = opt_detail::z;
  std::vector<std::vector<T>> dp(z(n) + 1, std::vector<T>(z(n) + 1, T()));
  std::vector<std::vector<int>> opt(z(n) + 1, std::vector<int>(z(n) + 1, 0));
  for (int i = 0; i < n; i++) opt[z(i)][z(i + 1)] = i + 1;
  for (int len = 2; len <= n; len++)
    for (int l = 0; l + len <= n; l++) {
      const int r = l + len;
      int a = std::max(l + 1, opt[z(l)][z(r - 1)]), b = std::min(r - 1, opt[z(l + 1)][z(r)]);
      T best = std::numeric_limits<T>::max();
      int arg = a;
      for (int m = a; m <= b; m++) {
        T s = dp[z(l)][z(m)] + dp[z(m)][z(r)];
        if (s < best) best = s, arg = m;
      }
      dp[z(l)][z(r)] = best + cost(l, r);
      opt[z(l)][z(r)] = arg;
    }
  return dp[0][z(n)];
}

/// 各行の最小値の列を返す（最小列が単調）。O(n + m log n) 回の評価
template <typename F>
std::vector<int> monotone_minima(int n, int m, F f) {
  std::vector<int> res(opt_detail::z(n), 0);
  auto rec = [&](auto&& self, int l, int r, int jl, int jr) -> void {
    if (l >= r) return;
    int i = (l + r) / 2, best = jl;
    auto bv = f(i, jl);
    for (int j = jl + 1; j <= jr; j++) {
      auto v = f(i, j);
      if (v < bv) bv = v, best = j;
    }
    res[opt_detail::z(i)] = best;
    self(self, l, i, jl, best);
    self(self, i + 1, r, best, jr);
  };
  if (m > 0) rec(rec, 0, n, 0, m - 1);
  return res;
}

/// 全単調な行列の各行の最小列を返す（SMAWK）。O(n + m) 回の評価
template <typename F>
std::vector<int> smawk(int n, int m, F f) {
  std::vector<int> ans(opt_detail::z(n), 0);
  if (n == 0 || m == 0) return ans;
  auto rec = [&](auto&& self, const std::vector<int>& rows, const std::vector<int>& cols) -> void {
    if (rows.empty()) return;
    // reduce: 列を行数以下に
    std::vector<int> st;
    for (int c : cols) {
      while (!st.empty()) {
        int r = rows[st.size() - 1];
        if (f(r, c) < f(r, st.back())) st.pop_back();
        else break;
      }
      if (st.size() < rows.size()) st.push_back(c);
    }
    std::vector<int> odd;
    for (std::size_t i = 1; i < rows.size(); i += 2) odd.push_back(rows[i]);
    self(self, odd, st);
    // 偶数行を補間
    std::size_t k = 0;
    for (std::size_t i = 0; i < rows.size(); i += 2) {
      int last = i + 1 < rows.size() ? ans[opt_detail::z(rows[i + 1])] : st.back();
      int best = st[k];
      auto bv = f(rows[i], best);
      while (st[k] != last) {
        k++;
        auto v = f(rows[i], st[k]);
        if (v < bv) bv = v, best = st[k];
      }
      ans[opt_detail::z(rows[i])] = best;
    }
  };
  std::vector<int> rows(opt_detail::z(n)), cols(opt_detail::z(m));
  for (int i = 0; i < n; i++) rows[opt_detail::z(i)] = i;
  for (int j = 0; j < m; j++) cols[opt_detail::z(j)] = j;
  rec(rec, rows, cols);
  return ans;
}

/// 回数ちょうど k の最適値を Alien DP で返す（g が離散凸）。O(log(hi − lo)) 回の solve
template <typename T, typename S>
T aliens(long long k, S solve, T lo, T hi) {
  // 回数 <= k となる最小の λ
  while (lo < hi) {
    T mid = lo + (hi - lo) / 2;
    if (static_cast<long long>(solve(mid).second) <= k) hi = mid;
    else lo = mid + 1;
  }
  auto res = solve(lo);
  assert(static_cast<long long>(res.second) <= k);
  return res.first - lo * static_cast<T>(k);
}

/// 凸列どうしの (min, +) 畳み込みを返す。O(n + m)
template <typename T>
std::vector<T> min_plus_convex(const std::vector<T>& a, const std::vector<T>& b) {
  if (a.empty() || b.empty()) return {};
  const std::size_t n = a.size(), m = b.size();
  std::vector<T> c(n + m - 1);
  std::size_t i = 0, j = 0;
  c[0] = a[0] + b[0];
  for (std::size_t k = 1; k < n + m - 1; k++) {
    if (j == m - 1 || (i < n - 1 && a[i + 1] - a[i] < b[j + 1] - b[j])) i++;
    else j++;
    c[k] = a[i] + b[j];
  }
  return c;
}

/// dp[j] = min_{i<j} dp[i] + f(i, j)（f は Monge）の表を返す。O(n log n) 回の評価
template <typename T0 = void, typename F>
auto larsch(int n, F f) {
  using T = std::conditional_t<std::is_void_v<T0>, default_sum_t<std::decay_t<std::invoke_result_t<F&, int, int>>>, T0>;
  const T INF = std::numeric_limits<T>::max();
  std::vector<T> x(opt_detail::z(n), INF);
  std::vector<int> amin(opt_detail::z(n), 0);
  if (n == 0) return x;
  x[0] = T();
  auto check = [&](int i, int k) {
    T t = x[opt_detail::z(k)] + f(k, i);
    if (t < x[opt_detail::z(i)]) x[opt_detail::z(i)] = t, amin[opt_detail::z(i)] = k;
  };
  auto rec = [&](auto&& self, int i, int k) -> void {
    if (k - i == 1) return;
    int j = (i + k) / 2;
    for (int t = amin[opt_detail::z(i)]; t <= amin[opt_detail::z(k)]; t++) check(j, t);
    self(self, i, j);
    for (int t = i + 1; t <= j; t++) check(k, t);
    self(self, j, k);
  };
  if (n >= 2) {
    check(n - 1, 0);
    rec(rec, 0, n - 1);
  }
  return x;
}

}  // namespace amentorimaru

// END cpp/include/dp/optimization.hpp
