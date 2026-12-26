#pragma once
// BEGIN https://github.com/amentorimaru/library/blob/main/cpp/include/data_structure/segtree_extra.hpp

// SEG-08 区間反転・転倒数 / SEG-09 区間 gcd / SEG-11 動的 Segment Tree / SEG-12 永続 Segment Tree
// SEG-13 Segment Tree Beats / SEG-15 Disjoint Sparse Table / SEG-16 線形構築 RMQ
//
// - FlipInversion f(bits)  0/1 列。flip(l, r) で区間の 0 と 1 を入れ替え、inversions(l, r) は区間内の
//   i < j かつ a_i = 1, a_j = 0 の組の数、ones(l, r) は 1 の個数。各 O(log n)
// - RangeGcd<T> g(v)  set(i, x)、gcd(l, r)（空区間は 0）。O(log n) 回の gcd
// - DynamicSegTree<S, Op> t(lo, hi, op, e)  添字 [lo, hi)（long long）。set(i, x)、get(i)、prod(l, r)。
//   未使用の位置は e。各 O(log(hi - lo))、set ごとに O(log) 節点
// - PersistentSegTree<S, Op> t(v, op, e)  版 0 が初期列。set(ver, i, x) は新しい版番号、get(ver, i)、prod(ver, l, r)。
//   各 O(log n)、set ごとに O(log n) 節点
// - SegTreeBeats b(v)  long long 列。chmin(l, r, x)、chmax(l, r, x)、add(l, r, x)、sum(l, r)、max(l, r)、min(l, r)。
//   償却 O(log² n)（chmin・chmax のみなら O(log n)）
// - DisjointSparseTable<S, Op> t(v, op)  結合的な op（冪等・可換でなくてよい）。prod(l, r)（l < r）は O(1)、構築 O(n log n)
// - LinearRmq<T, Cmp = std::less<T>> r(v)  argmin(l, r)（l < r）は最小（Cmp で先、同値は左）の位置。
//   64 要素ごとの単調スタックのビット列とブロック間の Sparse Table で 構築 O(n)、質問 O(1)
// 型の既定: RangeGcd の T を省略すると long long。

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <limits>
#include <numeric>
#include <utility>
#include <vector>

#include "segtree.hpp"

namespace amentorimaru {

namespace detail {
struct FlipNode {
  long long zeros, ones, inv, rinv;  // rinv は i < j で a_i = 0, a_j = 1 の数
};
struct FlipOp {
  FlipNode operator()(const FlipNode& a, const FlipNode& b) const {
    return {a.zeros + b.zeros, a.ones + b.ones, a.inv + b.inv + a.ones * b.zeros, a.rinv + b.rinv + a.zeros * b.ones};
  }
};
struct FlipMap {
  FlipNode operator()(bool f, const FlipNode& x) const { return f ? FlipNode{x.ones, x.zeros, x.rinv, x.inv} : x; }
};
struct FlipComp {
  bool operator()(bool f, bool g) const { return f != g; }
};
}  // namespace detail

/// 0/1 列の区間反転と区間内の転倒数
struct FlipInversion {
  LazySegTree<detail::FlipNode, bool, detail::FlipOp, detail::FlipMap, detail::FlipComp> seg;
  static std::vector<detail::FlipNode> init(const std::vector<int>& a) {
    std::vector<detail::FlipNode> v(a.size());
    for (std::size_t i = 0; i < a.size(); i++) v[i] = a[i] ? detail::FlipNode{0, 1, 0, 0} : detail::FlipNode{1, 0, 0, 0};
    return v;
  }
  /// 0/1 列 a から作る。O(n)
  explicit FlipInversion(const std::vector<int>& a)
      : seg(init(a), detail::FlipOp{}, detail::FlipNode{0, 0, 0, 0}, detail::FlipMap{}, detail::FlipComp{}, false) {}
  /// [l, r) の 0 と 1 を入れ替える。O(log n)
  void flip(int l, int r) { seg.apply(l, r, true); }
  /// [l, r) 内の i < j かつ a_i = 1, a_j = 0 の組数を返す。O(log n)
  long long inversions(int l, int r) { return seg.prod(l, r).inv; }
  /// [l, r) の 1 の個数を返す。O(log n)
  long long ones(int l, int r) { return seg.prod(l, r).ones; }
};

namespace detail {
template <typename T>
struct GcdOp {
  T operator()(T a, T b) const { return std::gcd(a, b); }
};
}  // namespace detail

/// 一点更新・区間 gcd
template <typename T = long long>
struct RangeGcd {
  SegTree<T, detail::GcdOp<T>> seg;
  /// 列 v から作る。O(n)
  explicit RangeGcd(const std::vector<T>& v) : seg(v, detail::GcdOp<T>{}, T(0)) {}
  /// a[i] = x にする。O(log n) 回の gcd
  void set(int i, T x) { seg.set(i, x); }
  /// [l, r) の gcd を返す（空なら 0）。O(log n) 回の gcd
  T gcd(int l, int r) const { return seg.prod(l, r); }
};

/// 添字 [lo, hi)（long long）を必要な節点だけ作る動的 Segment Tree
template <typename S, typename Op>
struct DynamicSegTree {
  struct Node {
    S val;
    int l = -1, r = -1;
  };
  long long lo, hi;
  Op op;
  S e;
  std::vector<Node> t;

  /// 範囲 [lo, hi)、op、単位元 e で作る。O(1)
  DynamicSegTree(long long lo_, long long hi_, Op op_, S e_) : lo(lo_), hi(hi_), op(op_), e(e_) {
    assert(lo < hi);
    t.push_back(Node{e, -1, -1});
  }
  /// a[i] = x にする。O(log(hi − lo))
  void set(long long i, S x) {
    assert(lo <= i && i < hi);
    std::vector<int> path;
    int v = 0;
    long long l = lo, r = hi;
    while (r - l > 1) {
      path.push_back(v);
      const long long m = l + (r - l) / 2;
      const bool right = i >= m;
      int c = right ? t[static_cast<std::size_t>(v)].r : t[static_cast<std::size_t>(v)].l;
      if (c < 0) {
        c = static_cast<int>(t.size());
        t.push_back(Node{e, -1, -1});
        if (right) t[static_cast<std::size_t>(v)].r = c;
        else t[static_cast<std::size_t>(v)].l = c;
      }
      v = c;
      if (right) l = m;
      else r = m;
    }
    t[static_cast<std::size_t>(v)].val = x;
    for (std::size_t k = path.size(); k-- > 0;) {
      Node& nd = t[static_cast<std::size_t>(path[k])];
      const S a = nd.l < 0 ? e : t[static_cast<std::size_t>(nd.l)].val;
      const S b = nd.r < 0 ? e : t[static_cast<std::size_t>(nd.r)].val;
      nd.val = op(a, b);
    }
  }
  /// a[i] を返す。O(log(hi − lo))
  S get(long long i) const { return prod(i, i + 1); }
  /// [l, r) の積を返す。O(log(hi − lo))
  S prod(long long l, long long r) const {
    assert(lo <= l && l <= r && r <= hi);
    return rec(0, lo, hi, l, r);
  }
  S rec(int v, long long nl, long long nr, long long l, long long r) const {
    if (v < 0 || r <= nl || nr <= l) return e;
    if (l <= nl && nr <= r) return t[static_cast<std::size_t>(v)].val;
    const long long m = nl + (nr - nl) / 2;
    return op(rec(t[static_cast<std::size_t>(v)].l, nl, m, l, r), rec(t[static_cast<std::size_t>(v)].r, m, nr, l, r));
  }
};

/// 永続 Segment Tree（版ごとの値を残す）
template <typename S, typename Op>
struct PersistentSegTree {
  struct Node {
    S val;
    int l, r;
  };
  int n;
  Op op;
  S e;
  std::vector<Node> t;
  std::vector<int> roots;

  /// 列 v を版 0 として作る。O(n)
  PersistentSegTree(const std::vector<S>& v, Op op_, S e_) : n(static_cast<int>(v.size())), op(op_), e(e_) {
    assert(n >= 1);
    roots.push_back(build(v, 0, n));
  }
  int build(const std::vector<S>& v, int l, int r) {
    if (r - l == 1) {
      t.push_back(Node{v[static_cast<std::size_t>(l)], -1, -1});
      return static_cast<int>(t.size()) - 1;
    }
    const int m = (l + r) / 2;
    const int a = build(v, l, m), b = build(v, m, r);
    t.push_back(Node{op(t[static_cast<std::size_t>(a)].val, t[static_cast<std::size_t>(b)].val), a, b});
    return static_cast<int>(t.size()) - 1;
  }
  /// 版の数を返す。O(1)
  int versions() const { return static_cast<int>(roots.size()); }
  int set_rec(int v, int l, int r, int i, const S& x) {
    if (r - l == 1) {
      t.push_back(Node{x, -1, -1});
      return static_cast<int>(t.size()) - 1;
    }
    const int m = (l + r) / 2;
    int a = t[static_cast<std::size_t>(v)].l, b = t[static_cast<std::size_t>(v)].r;
    if (i < m) a = set_rec(a, l, m, i, x);
    else b = set_rec(b, m, r, i, x);
    t.push_back(Node{op(t[static_cast<std::size_t>(a)].val, t[static_cast<std::size_t>(b)].val), a, b});
    return static_cast<int>(t.size()) - 1;
  }
  /// 版 ver の a[i] を x にした新しい版の番号を返す。O(log n)
  int set(int ver, int i, const S& x) {
    assert(0 <= i && i < n);
    roots.push_back(set_rec(roots[static_cast<std::size_t>(ver)], 0, n, i, x));
    return static_cast<int>(roots.size()) - 1;
  }
  S prod_rec(int v, int nl, int nr, int l, int r) const {
    if (r <= nl || nr <= l) return e;
    if (l <= nl && nr <= r) return t[static_cast<std::size_t>(v)].val;
    const int m = (nl + nr) / 2;
    return op(prod_rec(t[static_cast<std::size_t>(v)].l, nl, m, l, r), prod_rec(t[static_cast<std::size_t>(v)].r, m, nr, l, r));
  }
  /// 版 ver の [l, r) の積を返す。O(log n)
  S prod(int ver, int l, int r) const {
    assert(0 <= l && l <= r && r <= n);
    return prod_rec(roots[static_cast<std::size_t>(ver)], 0, n, l, r);
  }
  /// 版 ver の a[i] を返す。O(log n)
  S get(int ver, int i) const { return prod(ver, i, i + 1); }
};

/// 区間 chmin・chmax・加算と区間和・最大・最小（Segment Tree Beats）
struct SegTreeBeats {
  static constexpr long long INF = std::numeric_limits<long long>::max() / 4;
  struct Node {
    long long sum = 0, mx = -INF, mx2 = -INF, mn = INF, mn2 = INF, lz = 0;
    int mxc = 0, mnc = 0, len = 0;
  };
  int n, sz = 1;
  std::vector<Node> t;

  /// 列 v から作る。O(n)
  explicit SegTreeBeats(const std::vector<long long>& v) : n(static_cast<int>(v.size())) {
    while (sz < n) sz <<= 1;
    t.assign(2 * static_cast<std::size_t>(sz), Node{});
    for (int i = 0; i < n; i++) {
      Node& x = t[static_cast<std::size_t>(sz + i)];
      x.sum = x.mx = x.mn = v[static_cast<std::size_t>(i)];
      x.mxc = x.mnc = x.len = 1;
    }
    for (int k = sz - 1; k >= 1; k--) pull(k);
  }
  Node& at(int k) { return t[static_cast<std::size_t>(k)]; }
  void pull(int k) {
    Node &x = at(k), &a = at(2 * k), &b = at(2 * k + 1);
    x.sum = a.sum + b.sum;
    x.len = a.len + b.len;
    if (a.mx == b.mx) x.mx = a.mx, x.mxc = a.mxc + b.mxc, x.mx2 = std::max(a.mx2, b.mx2);
    else if (a.mx > b.mx) x.mx = a.mx, x.mxc = a.mxc, x.mx2 = std::max(a.mx2, b.mx);
    else x.mx = b.mx, x.mxc = b.mxc, x.mx2 = std::max(a.mx, b.mx2);
    if (a.mn == b.mn) x.mn = a.mn, x.mnc = a.mnc + b.mnc, x.mn2 = std::min(a.mn2, b.mn2);
    else if (a.mn < b.mn) x.mn = a.mn, x.mnc = a.mnc, x.mn2 = std::min(a.mn2, b.mn);
    else x.mn = b.mn, x.mnc = b.mnc, x.mn2 = std::min(a.mn, b.mn2);
  }
  // 最大値を x に下げる（mx2 < x < mx）
  void apply_chmin(int k, long long x) {
    Node& nd = at(k);
    if (nd.mx <= x) return;
    nd.sum -= (nd.mx - x) * nd.mxc;
    if (nd.mn == nd.mx) nd.mn = x;
    else if (nd.mn2 == nd.mx) nd.mn2 = x;
    nd.mx = x;
  }
  void apply_chmax(int k, long long x) {
    Node& nd = at(k);
    if (nd.mn >= x) return;
    nd.sum += (x - nd.mn) * nd.mnc;
    if (nd.mx == nd.mn) nd.mx = x;
    else if (nd.mx2 == nd.mn) nd.mx2 = x;
    nd.mn = x;
  }
  void apply_add(int k, long long x) {
    Node& nd = at(k);
    if (nd.len == 0) return;
    nd.sum += x * nd.len;
    nd.mx += x;
    if (nd.mx2 != -INF) nd.mx2 += x;
    nd.mn += x;
    if (nd.mn2 != INF) nd.mn2 += x;
    nd.lz += x;
  }
  void push(int k) {
    Node& nd = at(k);
    for (int c : {2 * k, 2 * k + 1}) {
      if (nd.lz) apply_add(c, nd.lz);
      if (at(c).mx > nd.mx) apply_chmin(c, nd.mx);
      if (at(c).mn < nd.mn) apply_chmax(c, nd.mn);
    }
    nd.lz = 0;
  }
  template <int TYPE>
  void update(int k, int nl, int nr, int l, int r, long long x) {
    if (r <= nl || nr <= l) return;
    Node& nd = at(k);
    if (TYPE == 0 && nd.mx <= x) return;
    if (TYPE == 1 && nd.mn >= x) return;
    if (l <= nl && nr <= r) {
      if (TYPE == 2) {
        apply_add(k, x);
        return;
      }
      if (TYPE == 0 && nd.mx2 < x) {
        apply_chmin(k, x);
        return;
      }
      if (TYPE == 1 && nd.mn2 > x) {
        apply_chmax(k, x);
        return;
      }
    }
    push(k);
    const int m = (nl + nr) / 2;
    update<TYPE>(2 * k, nl, m, l, r, x);
    update<TYPE>(2 * k + 1, m, nr, l, r, x);
    pull(k);
  }
  /// [l, r) の各値を min(a_i, x) にする。償却 O(log² n)
  void chmin(int l, int r, long long x) { update<0>(1, 0, sz, l, r, x); }
  /// [l, r) の各値を max(a_i, x) にする。償却 O(log² n)
  void chmax(int l, int r, long long x) { update<1>(1, 0, sz, l, r, x); }
  /// [l, r) に x を加える。O(log² n)
  void add(int l, int r, long long x) { update<2>(1, 0, sz, l, r, x); }
  template <typename F>
  void query(int k, int nl, int nr, int l, int r, F& f) {
    if (r <= nl || nr <= l) return;
    if (l <= nl && nr <= r) {
      f(at(k));
      return;
    }
    push(k);
    const int m = (nl + nr) / 2;
    query(2 * k, nl, m, l, r, f);
    query(2 * k + 1, m, nr, l, r, f);
  }
  /// [l, r) の和を返す。O(log n)
  long long sum(int l, int r) {
    long long s = 0;
    auto f = [&](const Node& x) { s += x.sum; };
    query(1, 0, sz, l, r, f);
    return s;
  }
  /// [l, r) の最大値を返す。O(log n)
  long long max(int l, int r) {
    long long s = -INF;
    auto f = [&](const Node& x) { s = std::max(s, x.mx); };
    query(1, 0, sz, l, r, f);
    return s;
  }
  /// [l, r) の最小値を返す。O(log n)
  long long min(int l, int r) {
    long long s = INF;
    auto f = [&](const Node& x) { s = std::min(s, x.mn); };
    query(1, 0, sz, l, r, f);
    return s;
  }
};

/// 静的な区間積（op は結合的なら冪等・可換でなくてよい）
template <typename S, typename Op>
struct DisjointSparseTable {
  std::vector<std::vector<S>> t;
  Op op;
  std::size_t n;

  /// 列 v から作る。O(n log n)
  DisjointSparseTable(const std::vector<S>& v, Op op_) : op(op_), n(v.size()) {
    t.push_back(v);
    for (std::size_t k = 1; (std::size_t{1} << k) < n; k++) {
      std::vector<S> row(v);
      const std::size_t len = std::size_t{1} << k;
      for (std::size_t mid = len; mid < n; mid += 2 * len) {
        // row[i] (mid-len <= i < mid) = v[i] … v[mid-1]、row[i] (mid <= i < mid+len) = v[mid] … v[i]
        for (std::size_t i = mid - 1; i-- > mid - len;) row[i] = op(v[i], row[i + 1]);
        for (std::size_t i = mid + 1; i < std::min(n, mid + len); i++) row[i] = op(row[i - 1], v[i]);
      }
      t.push_back(std::move(row));
    }
  }
  /// [l, r)（l < r）の積を返す。O(1)
  S prod(int l, int r) const {
    assert(0 <= l && l < r && static_cast<std::size_t>(r) <= n);
    const std::size_t a = static_cast<std::size_t>(l), b = static_cast<std::size_t>(r - 1);
    if (a == b) return t[0][a];
    const std::size_t k = static_cast<std::size_t>(63 - __builtin_clzll(static_cast<unsigned long long>(a ^ b)));
    return op(t[k][a], t[k][b]);
  }
};

/// 線形構築の区間最小位置（RMQ）
template <typename T, typename Cmp = std::less<T>>
struct LinearRmq {
  std::vector<T> a;
  std::vector<std::uint64_t> mask;  // mask[i] のビット j は、ブロック内の位置 j..i の最小の候補（右から見た単調スタック）
  std::vector<std::vector<int>> sp;  // ブロックの最小位置の Sparse Table
  Cmp cmp;

  int better(int i, int j) const {
    // 同値なら左
    return cmp(a[static_cast<std::size_t>(j)], a[static_cast<std::size_t>(i)]) ? j : i;
  }
  /// 列 v から作る。O(n)
  explicit LinearRmq(const std::vector<T>& v, Cmp cmp_ = Cmp{}) : a(v), mask(v.size()), cmp(cmp_) {
    const std::size_t n = a.size();
    std::vector<int> st;
    std::uint64_t cur = 0;
    for (std::size_t i = 0; i < n; i++) {
      if (i % 64 == 0) st.clear(), cur = 0;
      // a[i] より大きい（同値は残す: 左優先）候補を除く
      while (!st.empty() && cmp(a[i], a[static_cast<std::size_t>(st.back())])) {
        cur &= ~(std::uint64_t{1} << (static_cast<std::size_t>(st.back()) % 64));
        st.pop_back();
      }
      st.push_back(static_cast<int>(i));
      cur |= std::uint64_t{1} << (i % 64);
      mask[i] = cur;
    }
    const std::size_t nb = (n + 63) / 64;
    std::vector<int> bm(nb);
    for (std::size_t b = 0; b < nb; b++) bm[b] = in_block(static_cast<int>(b * 64), static_cast<int>(std::min(n, b * 64 + 64) - 1));
    sp.push_back(bm);
    for (std::size_t k = 1; (std::size_t{1} << k) <= nb; k++) {
      std::vector<int> row(nb - (std::size_t{1} << k) + 1);
      for (std::size_t i = 0; i < row.size(); i++) row[i] = better(sp[k - 1][i], sp[k - 1][i + (std::size_t{1} << (k - 1))]);
      sp.push_back(std::move(row));
    }
  }
  // 同じブロック内 [l, r]（閉区間）
  int in_block(int l, int r) const {
    const std::uint64_t m = mask[static_cast<std::size_t>(r)] & (~std::uint64_t{0} << (static_cast<unsigned>(l) % 64));
    return (r / 64) * 64 + __builtin_ctzll(m);
  }
  /// [l, r)（l < r）の最小の位置（同値は左）を返す。O(1)
  int argmin(int l, int r) const {
    assert(0 <= l && l < r && static_cast<std::size_t>(r) <= a.size());
    r--;
    const int bl = l / 64, br = r / 64;
    if (bl == br) return in_block(l, r);
    int res = in_block(l, bl * 64 + 63);
    if (bl + 1 < br) {
      const int x = bl + 1, y = br - 1;
      const int k = 31 - __builtin_clz(static_cast<unsigned>(y - x + 1));
      res = better(res, better(sp[static_cast<std::size_t>(k)][static_cast<std::size_t>(x)], sp[static_cast<std::size_t>(k)][static_cast<std::size_t>(y - (1 << k) + 1)]));
    }
    return better(res, in_block(br * 64, r));
  }
};

}  // namespace amentorimaru
// END cpp/include/data_structure/segtree_extra.hpp
