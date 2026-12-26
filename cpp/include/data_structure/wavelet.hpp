#pragma once
// BEGIN https://github.com/amentorimaru/library/blob/main/cpp/include/data_structure/wavelet.hpp

// MULTI-07 静的区間頻度 / MULTI-08 区間の異なる値の個数 / MULTI-09 簡潔ビットベクトル / MULTI-10 Wavelet Matrix
// MULTI-11 重み付き Wavelet Matrix / MULTI-12 動的 Wavelet Matrix
// 添字は 0 始まり、区間は半開区間。
//
// - RangeFrequency<T> f(v)  count(l, r, x) は [l, r) 中の x の個数。構築 O(n log n)、質問 O(log n)
// - distinct_count(v, queries {l, r})  各区間の異なる値の個数（オフライン、右端順に BIT）。O((n + q) log n + q log q)
// - BitVector b(n)  set(i)、build() の後 access(i)、rank1(r)・rank0(r)（[0, r) の個数）O(1)、
//   select1(k)・select0(k)（k 番目、0 始まり、無ければ -1）O(log n)
// - WaveletMatrix<T> wm(v)  値は座標圧縮して持つ。access(i)、kth_smallest(l, r, k)・kth_largest(l, r, k)（k は 0 始まり）、
//   range_freq(l, r, lo, hi) は値が [lo, hi) の個数、prev_value(l, r, hi) は hi 未満の最大値、
//   next_value(l, r, lo) は lo 以上の最小値（無ければ std::nullopt）。構築 O(n log n)、各 O(log σ)
// - WeightedWaveletMatrix<T, W> wm(v, w)  sum(l, r, lo, hi) は値が [lo, hi) の要素の重み和、count も同様。
//   キー型 T は v の要素型、重みの集計型 W は型省略時 default_sum_t<w の要素型>（vector<int> の重みなら long long）。
//   明示した W でも任意の要素型の重み列を受け、W に変換してから累積する。
//   kth_smallest_sum(l, r, k) は小さい方から k 個の重み和。同じキーの要素は元の位置が前のものから取る
//   （例 キー [1,1]、重み [9,2]、k = 1 なら 9）。各 O(log σ)
// - DynamicWaveletMatrix<B> wm  値は [0, 2^B) の非負整数。insert(i, x)、erase(i)、set(i, x)、access(i)、size()、
//   kth_smallest(l, r, k)、range_freq(l, r, lo, hi)、rank(r, x)（[0, r) の x の個数）。各 O(B log n)
// 型の既定: RangeFrequency・WaveletMatrix・WeightedWaveletMatrix<T, W> の型を省略すると long long（列から作るときは要素型を推論）。

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <utility>
#include <vector>

#include "../base/types.hpp"

namespace amentorimaru {

/// 静的な列の区間内の値の個数
template <typename T = long long>
struct RangeFrequency {
  std::vector<std::pair<T, int>> a;  // (値, 位置) の整列
  /// 列 v から作る。O(n log n)
  explicit RangeFrequency(const std::vector<T>& v) {
    for (std::size_t i = 0; i < v.size(); i++) a.push_back({v[i], static_cast<int>(i)});
    std::sort(a.begin(), a.end());
  }
  /// [l, r) 中の x の個数を返す。O(log n)
  int count(int l, int r, const T& x) const {
    if (l >= r) return 0;
    auto lo = std::lower_bound(a.begin(), a.end(), std::pair<T, int>(x, l));
    auto hi = std::lower_bound(a.begin(), a.end(), std::pair<T, int>(x, r));
    return static_cast<int>(hi - lo);
  }
};

/// 各区間 [l, r) の異なる値の個数を返す（オフライン）。O((n + q) log n)
template <typename T>
std::vector<int> distinct_count(const std::vector<T>& v, const std::vector<std::pair<int, int>>& queries) {
  const std::size_t n = v.size();
  std::vector<T> vals(v);
  std::sort(vals.begin(), vals.end());
  vals.erase(std::unique(vals.begin(), vals.end()), vals.end());
  std::vector<int> last(vals.size(), -1), bit(n + 1, 0), ans(queries.size(), 0);
  auto add = [&](std::size_t i, int x) {
    for (i++; i <= n; i += i & (~i + 1)) bit[i] += x;
  };
  auto pre = [&](std::size_t r) {
    int s = 0;
    for (; r > 0; r &= r - 1) s += bit[r];
    return s;
  };
  std::vector<int> ord(queries.size());
  for (std::size_t i = 0; i < ord.size(); i++) ord[i] = static_cast<int>(i);
  std::sort(ord.begin(), ord.end(), [&](int a, int b) { return queries[static_cast<std::size_t>(a)].second < queries[static_cast<std::size_t>(b)].second; });
  std::size_t r = 0;
  for (int qi : ord) {
    auto [ql, qr] = queries[static_cast<std::size_t>(qi)];
    while (r < static_cast<std::size_t>(qr)) {
      std::size_t c = static_cast<std::size_t>(std::lower_bound(vals.begin(), vals.end(), v[r]) - vals.begin());
      if (last[c] >= 0) add(static_cast<std::size_t>(last[c]), -1);
      last[c] = static_cast<int>(r);
      add(r, 1);
      r++;
    }
    if (ql < qr) ans[static_cast<std::size_t>(qi)] = pre(static_cast<std::size_t>(qr)) - pre(static_cast<std::size_t>(ql));
  }
  return ans;
}

/// rank・select つきの簡潔ビットベクトル
struct BitVector {
  int n = 0;
  std::vector<std::uint64_t> b;
  std::vector<int> r;  // ブロック先頭までの 1 の個数
  /// 長さ n の全 0 で作る。O(n / 64)
  explicit BitVector(int n_ = 0) : n(n_), b(static_cast<std::size_t>(n_ / 64 + 1), 0), r(static_cast<std::size_t>(n_ / 64 + 2), 0) {}
  /// ビット i を 1 にする（build 前）。O(1)
  void set(int i) { b[static_cast<std::size_t>(i >> 6)] |= std::uint64_t(1) << (i & 63); }
  /// rank 用の表を作る。O(n / 64)
  void build() {
    for (std::size_t i = 0; i < b.size(); i++) r[i + 1] = r[i] + __builtin_popcountll(b[i]);
  }
  /// ビット i を返す。O(1)
  bool access(int i) const { return (b[static_cast<std::size_t>(i >> 6)] >> (i & 63)) & 1; }
  /// [0, k) の 1 の個数を返す。O(1)
  int rank1(int k) const {
    std::size_t w = static_cast<std::size_t>(k >> 6);
    int s = k & 63;
    return r[w] + (s ? __builtin_popcountll(b[w] & ((std::uint64_t(1) << s) - 1)) : 0);
  }
  /// [0, k) の 0 の個数を返す。O(1)
  int rank0(int k) const { return k - rank1(k); }
  /// 1 の総数を返す。O(1)
  int ones() const { return rank1(n); }
  template <bool One>
  int select(int k) const {
    int total = One ? ones() : n - ones();
    if (k < 0 || k >= total) return -1;
    int lo = 0, hi = n;  // rank(hi) > k
    while (hi - lo > 1) {
      int mid = (lo + hi) / 2;
      ((One ? rank1(mid) : rank0(mid)) > k ? hi : lo) = mid;
    }
    return lo;
  }
  /// k 番目（0 始まり）の 1 の位置を返す（無ければ −1）。O(log n)
  int select1(int k) const { return select<true>(k); }
  /// k 番目（0 始まり）の 0 の位置を返す（無ければ −1）。O(log n)
  int select0(int k) const { return select<false>(k); }
};

/// 静的な列の区間 k 番目・値の範囲の個数（Wavelet Matrix）
template <typename T = long long>
struct WaveletMatrix {
  int n = 0, lg = 0;
  std::vector<T> vals;
  std::vector<BitVector> bv;
  std::vector<int> zeros;
  /// 列 v から作る。O(n log n)
  explicit WaveletMatrix(const std::vector<T>& v) : n(static_cast<int>(v.size())), vals(v) {
    std::sort(vals.begin(), vals.end());
    vals.erase(std::unique(vals.begin(), vals.end()), vals.end());
    while ((1 << lg) < static_cast<int>(vals.size())) lg++;
    std::vector<int> cur(v.size()), nxt(v.size());
    for (std::size_t i = 0; i < v.size(); i++) cur[i] = id(v[i]);
    bv.assign(static_cast<std::size_t>(lg), BitVector(n));
    zeros.assign(static_cast<std::size_t>(lg), 0);
    for (int h = lg - 1; h >= 0; h--) {
      auto& b = bv[static_cast<std::size_t>(h)];
      for (int i = 0; i < n; i++)
        if ((cur[static_cast<std::size_t>(i)] >> h) & 1) b.set(i);
      b.build();
      zeros[static_cast<std::size_t>(h)] = b.rank0(n);
      int p0 = 0, p1 = zeros[static_cast<std::size_t>(h)];
      for (int i = 0; i < n; i++) nxt[static_cast<std::size_t>(b.access(i) ? p1++ : p0++)] = cur[static_cast<std::size_t>(i)];
      std::swap(cur, nxt);
    }
  }
  int id(const T& x) const { return static_cast<int>(std::lower_bound(vals.begin(), vals.end(), x) - vals.begin()); }
  /// a[i] を返す。O(log σ)
  T access(int i) const {
    int c = 0;
    for (int h = lg - 1; h >= 0; h--) {
      const auto& b = bv[static_cast<std::size_t>(h)];
      if (b.access(i)) c |= 1 << h, i = zeros[static_cast<std::size_t>(h)] + b.rank1(i);
      else i = b.rank0(i);
    }
    return vals[static_cast<std::size_t>(c)];
  }
  /// [l, r) で小さい方から k 番目（0 始まり）を返す。O(log σ)
  T kth_smallest(int l, int r, int k) const {
    assert(0 <= k && k < r - l);
    int c = 0;
    for (int h = lg - 1; h >= 0; h--) {
      const auto& b = bv[static_cast<std::size_t>(h)];
      int l0 = b.rank0(l), r0 = b.rank0(r);
      if (k < r0 - l0) l = l0, r = r0;
      else k -= r0 - l0, c |= 1 << h, l = zeros[static_cast<std::size_t>(h)] + (l - l0), r = zeros[static_cast<std::size_t>(h)] + (r - r0);
    }
    return vals[static_cast<std::size_t>(c)];
  }
  /// [l, r) で大きい方から k 番目（0 始まり）を返す。O(log σ)
  T kth_largest(int l, int r, int k) const { return kth_smallest(l, r, r - l - 1 - k); }
  // 圧縮値が c 未満の個数
  int count_less_id(int l, int r, int c) const {
    if (c >= (1 << lg)) return r - l;
    int res = 0;
    for (int h = lg - 1; h >= 0; h--) {
      const auto& b = bv[static_cast<std::size_t>(h)];
      int l0 = b.rank0(l), r0 = b.rank0(r);
      if ((c >> h) & 1) res += r0 - l0, l = zeros[static_cast<std::size_t>(h)] + (l - l0), r = zeros[static_cast<std::size_t>(h)] + (r - r0);
      else l = l0, r = r0;
    }
    return res;
  }
  /// [l, r) で値が [lo, hi) の個数を返す。O(log σ)
  int range_freq(int l, int r, const T& lo, const T& hi) const {
    if (l >= r || !(lo < hi)) return 0;
    return count_less_id(l, r, id(hi)) - count_less_id(l, r, id(lo));
  }
  /// [l, r) で hi 未満の最大値を返す（無ければ nullopt）。O(log σ)
  std::optional<T> prev_value(int l, int r, const T& hi) const {
    int c = l < r ? count_less_id(l, r, id(hi)) : 0;
    if (c == 0) return std::nullopt;
    return kth_smallest(l, r, c - 1);
  }
  /// [l, r) で lo 以上の最小値を返す（無ければ nullopt）。O(log σ)
  std::optional<T> next_value(int l, int r, const T& lo) const {
    int c = l < r ? count_less_id(l, r, id(lo)) : 0;
    if (c == r - l) return std::nullopt;
    return kth_smallest(l, r, c);
  }
};

/// 重み付き Wavelet Matrix（値の範囲の重み和・小さい方から k 個の重み和）
template <typename T = long long, typename W = long long>
struct WeightedWaveletMatrix {
  int n = 0, lg = 0;
  std::vector<T> vals;
  std::vector<BitVector> bv;
  std::vector<int> zeros;
  std::vector<std::vector<W>> ps;  // 各段の並びでの重みの累積和
  // 重み列の要素型 U は W と異なってよい（読み込み時に W へ変換してから累積する）
  /// キー列 v と重み列 w から作る。O(n log n)
  template <typename U>
  WeightedWaveletMatrix(const std::vector<T>& v, const std::vector<U>& w) : n(static_cast<int>(v.size())), vals(v) {
    assert(v.size() == w.size());
    std::sort(vals.begin(), vals.end());
    vals.erase(std::unique(vals.begin(), vals.end()), vals.end());
    while ((1 << lg) < static_cast<int>(vals.size())) lg++;
    std::vector<int> cur(v.size()), nxt(v.size());
    std::vector<W> cw(w.size()), nw(w.size());
    for (std::size_t i = 0; i < w.size(); i++) cw[i] = static_cast<W>(w[i]);
    const std::vector<W> w0 = cw;
    for (std::size_t i = 0; i < v.size(); i++) cur[i] = id(v[i]);
    bv.assign(static_cast<std::size_t>(lg), BitVector(n));
    zeros.assign(static_cast<std::size_t>(lg), 0);
    ps.assign(static_cast<std::size_t>(lg) + 1, std::vector<W>(v.size() + 1, W()));
    for (int h = lg - 1; h >= 0; h--) {
      auto& b = bv[static_cast<std::size_t>(h)];
      for (int i = 0; i < n; i++)
        if ((cur[static_cast<std::size_t>(i)] >> h) & 1) b.set(i);
      b.build();
      zeros[static_cast<std::size_t>(h)] = b.rank0(n);
      int p0 = 0, p1 = zeros[static_cast<std::size_t>(h)];
      for (int i = 0; i < n; i++) {
        std::size_t to = static_cast<std::size_t>(b.access(i) ? p1++ : p0++);
        nxt[to] = cur[static_cast<std::size_t>(i)];
        nw[to] = cw[static_cast<std::size_t>(i)];
      }
      std::swap(cur, nxt);
      std::swap(cw, nw);
      // ps[h] は段 h を通過した後（次の段の入力）の並び
      for (std::size_t i = 0; i < v.size(); i++) ps[static_cast<std::size_t>(h)][i + 1] = ps[static_cast<std::size_t>(h)][i] + cw[i];
    }
    // ps[lg] は元の並び
    for (std::size_t i = 0; i < v.size(); i++) ps[static_cast<std::size_t>(lg)][i + 1] = ps[static_cast<std::size_t>(lg)][i] + w0[i];
  }
  int id(const T& x) const { return static_cast<int>(std::lower_bound(vals.begin(), vals.end(), x) - vals.begin()); }
  const std::vector<W>& level(int h) const { return ps[static_cast<std::size_t>(h)]; }
  // 圧縮値が c 未満の {個数, 重み和}
  std::pair<int, W> less_id(int l, int r, int c) const {
    if (c >= (1 << lg)) return {r - l, level(lg)[static_cast<std::size_t>(r)] - level(lg)[static_cast<std::size_t>(l)]};
    int cnt = 0;
    W s = W();
    for (int h = lg - 1; h >= 0; h--) {
      const auto& b = bv[static_cast<std::size_t>(h)];
      int l0 = b.rank0(l), r0 = b.rank0(r);
      if ((c >> h) & 1) {
        cnt += r0 - l0;
        s += level(h)[static_cast<std::size_t>(r0)] - level(h)[static_cast<std::size_t>(l0)];
        l = zeros[static_cast<std::size_t>(h)] + (l - l0), r = zeros[static_cast<std::size_t>(h)] + (r - r0);
      } else {
        l = l0, r = r0;
      }
    }
    return {cnt, s};
  }
  /// [l, r) で値が [lo, hi) の要素の重み和を返す。O(log σ)
  W sum(int l, int r, const T& lo, const T& hi) const {
    if (l >= r || !(lo < hi)) return W();
    return less_id(l, r, id(hi)).second - less_id(l, r, id(lo)).second;
  }
  /// [l, r) で値が [lo, hi) の個数を返す。O(log σ)
  int count(int l, int r, const T& lo, const T& hi) const {
    if (l >= r || !(lo < hi)) return 0;
    return less_id(l, r, id(hi)).first - less_id(l, r, id(lo)).first;
  }
  /// [l, r) で小さい方から k 個の重み和を返す（同値は前の位置から）。O(log σ)
  W kth_smallest_sum(int l, int r, int k) const {
    assert(0 <= k && k <= r - l);
    if (lg == 0) return k == 0 ? W() : ps[0][static_cast<std::size_t>(l + k)] - ps[0][static_cast<std::size_t>(l)];
    W s = W();
    for (int h = lg - 1; h >= 0 && k > 0; h--) {
      const auto& b = bv[static_cast<std::size_t>(h)];
      int l0 = b.rank0(l), r0 = b.rank0(r);
      if (k < r0 - l0) {
        l = l0, r = r0;
      } else {
        k -= r0 - l0;
        s += level(h)[static_cast<std::size_t>(r0)] - level(h)[static_cast<std::size_t>(l0)];
        l = zeros[static_cast<std::size_t>(h)] + (l - l0), r = zeros[static_cast<std::size_t>(h)] + (r - r0);
      }
    }
    // 残り k 個は同じ値の要素で、段 0 通過後の並びで [l, l + k) にある
    if (k > 0) s += level(0)[static_cast<std::size_t>(l + k)] - level(0)[static_cast<std::size_t>(l)];
    return s;
  }
};

// 型を省略するとキー型は列の要素型のまま、重みの集計型は default_sum_t（int の重み → long long）
template <typename T, typename U>
WeightedWaveletMatrix(const std::vector<T>&, const std::vector<U>&) -> WeightedWaveletMatrix<T, default_sum_t<U>>;

namespace wavelet_detail {
// 位置で並ぶ 0/1 の列（treap）。insert、erase、rank1、access が O(log n)
struct DynamicBits {
  struct Node {
    int l = -1, r = -1, sz = 1, ones = 0;
    std::uint32_t pr = 0;
    bool bit = false;
  };
  std::vector<Node> t;
  std::vector<int> freed;
  int root = -1;
  std::uint32_t seed = 2463534242u;
  std::uint32_t rnd() {
    seed ^= seed << 13;
    seed ^= seed >> 17;
    seed ^= seed << 5;
    return seed;
  }
  int sz(int v) const { return v < 0 ? 0 : t[static_cast<std::size_t>(v)].sz; }
  int on(int v) const { return v < 0 ? 0 : t[static_cast<std::size_t>(v)].ones; }
  void pull(int v) {
    Node& x = t[static_cast<std::size_t>(v)];
    x.sz = 1 + sz(x.l) + sz(x.r);
    x.ones = (x.bit ? 1 : 0) + on(x.l) + on(x.r);
  }
  int merge(int a, int b) {
    if (a < 0) return b;
    if (b < 0) return a;
    if (t[static_cast<std::size_t>(a)].pr > t[static_cast<std::size_t>(b)].pr) {
      t[static_cast<std::size_t>(a)].r = merge(t[static_cast<std::size_t>(a)].r, b);
      pull(a);
      return a;
    }
    t[static_cast<std::size_t>(b)].l = merge(a, t[static_cast<std::size_t>(b)].l);
    pull(b);
    return b;
  }
  std::pair<int, int> split(int v, int k) {  // 先頭 k 個
    if (v < 0) return {-1, -1};
    if (sz(t[static_cast<std::size_t>(v)].l) >= k) {
      auto [a, b] = split(t[static_cast<std::size_t>(v)].l, k);
      t[static_cast<std::size_t>(v)].l = b;
      pull(v);
      return {a, v};
    }
    auto [a, b] = split(t[static_cast<std::size_t>(v)].r, k - sz(t[static_cast<std::size_t>(v)].l) - 1);
    t[static_cast<std::size_t>(v)].r = a;
    pull(v);
    return {v, b};
  }
  int size() const { return sz(root); }
  void insert(int i, bool b) {
    int v;
    if (!freed.empty()) v = freed.back(), freed.pop_back(), t[static_cast<std::size_t>(v)] = Node();
    else v = static_cast<int>(t.size()), t.push_back(Node());
    t[static_cast<std::size_t>(v)].pr = rnd();
    t[static_cast<std::size_t>(v)].bit = b;
    pull(v);
    auto [x, y] = split(root, i);
    root = merge(merge(x, v), y);
  }
  void erase(int i) {
    auto [x, y] = split(root, i);
    auto [m, w] = split(y, 1);
    freed.push_back(m);
    root = merge(x, w);
  }
  bool access(int i) const {
    int v = root;
    while (true) {
      const Node& x = t[static_cast<std::size_t>(v)];
      int ls = sz(x.l);
      if (i < ls) v = x.l;
      else if (i == ls) return x.bit;
      else i -= ls + 1, v = x.r;
    }
  }
  int rank1(int k) const {  // [0, k) の 1 の個数
    int v = root, res = 0;
    while (v >= 0 && k > 0) {
      const Node& x = t[static_cast<std::size_t>(v)];
      int ls = sz(x.l);
      if (k <= ls) {
        v = x.l;
      } else {
        res += on(x.l) + (x.bit ? 1 : 0);
        k -= ls + 1;
        v = x.r;
      }
    }
    return res;
  }
  int rank0(int k) const { return k - rank1(k); }
};
}  // namespace wavelet_detail

/// 挿入・削除できる Wavelet Matrix（値は [0, 2^B)）
template <int B>
struct DynamicWaveletMatrix {
  using U = std::uint64_t;
  std::vector<wavelet_detail::DynamicBits> bv = std::vector<wavelet_detail::DynamicBits>(static_cast<std::size_t>(B));
  std::vector<int> zeros = std::vector<int>(static_cast<std::size_t>(B), 0);
  int n = 0;
  /// 長さを返す。O(1)
  int size() const { return n; }
  // 段 h は上位ビットから（h = B-1 が最上位）
  wavelet_detail::DynamicBits& at(int h) { return bv[static_cast<std::size_t>(h)]; }
  const wavelet_detail::DynamicBits& at(int h) const { return bv[static_cast<std::size_t>(h)]; }
  int& zero(int h) { return zeros[static_cast<std::size_t>(h)]; }
  int zero(int h) const { return zeros[static_cast<std::size_t>(h)]; }
  /// 位置 i に x を挿入する。O(B log n)
  void insert(int i, U x) {
    assert(0 <= i && i <= n && (B == 64 || x < (U(1) << B)));
    for (int h = B - 1; h >= 0; h--) {
      bool b = (x >> h) & 1;
      int nx = b ? zero(h) + at(h).rank1(i) : at(h).rank0(i);
      at(h).insert(i, b);
      if (!b) zero(h)++;
      i = nx;
    }
    n++;
  }
  /// 位置 i を削除する。O(B log n)
  void erase(int i) {
    assert(0 <= i && i < n);
    for (int h = B - 1; h >= 0; h--) {
      bool b = at(h).access(i);
      int nx = b ? zero(h) + at(h).rank1(i) : at(h).rank0(i);
      at(h).erase(i);
      if (!b) zero(h)--;
      i = nx;
    }
    n--;
  }
  /// a[i] を返す。O(B log n)
  U access(int i) const {
    U x = 0;
    for (int h = B - 1; h >= 0; h--) {
      bool b = at(h).access(i);
      if (b) x |= U(1) << h, i = zero(h) + at(h).rank1(i);
      else i = at(h).rank0(i);
    }
    return x;
  }
  /// a[i] を x にする。O(B log n)
  void set(int i, U x) {
    erase(i);
    insert(i, x);
  }
  /// [l, r) で小さい方から k 番目（0 始まり）を返す。O(B log n)
  U kth_smallest(int l, int r, int k) const {
    assert(0 <= k && k < r - l);
    U x = 0;
    for (int h = B - 1; h >= 0; h--) {
      int l0 = at(h).rank0(l), r0 = at(h).rank0(r);
      if (k < r0 - l0) l = l0, r = r0;
      else k -= r0 - l0, x |= U(1) << h, l = zero(h) + (l - l0), r = zero(h) + (r - r0);
    }
    return x;
  }
  // [l, r) で値が c 未満の個数
  /// [l, r) で c 未満の個数を返す。O(B log n)
  int count_less(int l, int r, U c) const {
    if (B < 64 && c >= (U(1) << B)) return r - l;
    int res = 0;
    for (int h = B - 1; h >= 0 && l < r; h--) {
      int l0 = at(h).rank0(l), r0 = at(h).rank0(r);
      if ((c >> h) & 1) res += r0 - l0, l = zero(h) + (l - l0), r = zero(h) + (r - r0);
      else l = l0, r = r0;
    }
    return res;
  }
  /// [l, r) で値が [lo, hi) の個数を返す。O(B log n)
  int range_freq(int l, int r, U lo, U hi) const {
    if (l >= r || lo >= hi) return 0;
    return count_less(l, r, hi) - count_less(l, r, lo);
  }
  /// [0, r) の x の個数を返す。O(B log n)
  int rank(int r, U x) const { return range_freq(0, r, x, x + 1); }
};

}  // namespace amentorimaru

// END cpp/include/data_structure/wavelet.hpp
