#pragma once
// BEGIN https://github.com/amentorimaru/library/blob/main/cpp/include/data_structure/multi.hpp

// MULTI-01 二次元 BIT / MULTI-02 疎な二次元 BIT / MULTI-03 二次元 Segment Tree / MULTI-04 二次元 Sparse Table
// MULTI-05 領域木 / MULTI-06 KD-tree / MULTI-13 長方形和 / MULTI-14 長方形の和集合面積
// 添字は 0 始まり、矩形は半開 [x1, x2) × [y1, y2)。
//
// - Fenwick2D<T> f(h, w)  add(x, y, v)、sum(x1, y1, x2, y2)、sum(x, y) は [0, x) × [0, y)。構築 O(HW)、各 O(log H log W)
// - SparseFenwick2D<T, C = long long> f(points)  更新しうる点 (x, y) を先に渡す。add(x, y, v) は登録点のみ、
//   sum(x1, y1, x2, y2) は任意座標の矩形和。構築 O(n log² n)、各 O(log² n)
// - SegTree2D<S, Op> s(h, w, op, e)  op は可換かつ結合的。set(x, y, v)、get(x, y)、prod(x1, y1, x2, y2)。
//   構築 O(HW)、各 O(log H log W)
// - SparseTable2D<S, Op> s(grid, op)  op は冪等（min、max、gcd など）。prod(x1, y1, x2, y2) は空でない矩形。
//   構築 O(HW log H log W)、質問 O(1)
// - RangeTree<C> t(points)  静的な点集合。count(x1, y1, x2, y2)、enumerate(x1, y1, x2, y2) は該当点の添字。
//   構築 O(n log n)、count O(log² n)、enumerate O(log² n + k)
// - KDTree<C, D = 2> t(points)  points は std::array<C, D>。nearest(q) は {添字, 二乗距離}（点が無ければ {-1, …}）。
//   二乗距離が C に収まること。構築 O(n log n)、質問は平均で速いが最悪 O(n)
// - rectangle_sum<W>(points {x, y, w}, rects {x1, y1, x2, y2})  各矩形の重み和。O((n + q) log(n + q))
// - union_area(rects {x1, y1, x2, y2})  軸平行矩形の和集合の面積（座標型 C、面積は long long か C）。O(n log n)
// 型の既定: Fenwick2D・SparseFenwick2D の値型を省略すると long long。

#include <algorithm>
#include <array>
#include <cassert>
#include <cstddef>
#include <limits>
#include <tuple>
#include <utility>
#include <vector>

namespace amentorimaru {

namespace multi_detail {
inline std::size_t z(int x) { return static_cast<std::size_t>(x); }
}  // namespace multi_detail

/// 二次元 BIT（一点加算・矩形和）
template <typename T = long long>
struct Fenwick2D {
  int h = 0, w = 0;
  std::vector<T> t;  // (h+1) × (w+1)、1 始まり
  /// h × w の全 0 で作る。O(HW)
  Fenwick2D(int h_, int w_) : h(h_), w(w_), t(static_cast<std::size_t>(h_ + 1) * static_cast<std::size_t>(w_ + 1), T()) {}
  /// (x, y) に v を加える。O(log H log W)
  void add(int x, int y, T v) {
    assert(0 <= x && x < h && 0 <= y && y < w);
    for (int i = x + 1; i <= h; i += i & -i)
      for (int j = y + 1; j <= w; j += j & -j) t[multi_detail::z(i) * multi_detail::z(w + 1) + multi_detail::z(j)] += v;
  }
  /// [0, x) × [0, y) の和を返す。O(log H log W)
  T sum(int x, int y) const {
    assert(0 <= x && x <= h && 0 <= y && y <= w);
    T s = T();
    for (int i = x; i > 0; i -= i & -i)
      for (int j = y; j > 0; j -= j & -j) s += t[multi_detail::z(i) * multi_detail::z(w + 1) + multi_detail::z(j)];
    return s;
  }
  /// [x1, x2) × [y1, y2) の和を返す。O(log H log W)
  T sum(int x1, int y1, int x2, int y2) const {
    if (x1 >= x2 || y1 >= y2) return T();
    return sum(x2, y2) - sum(x1, y2) - sum(x2, y1) + sum(x1, y1);
  }
};

/// 更新点を先に登録する疎な二次元 BIT
template <typename T = long long, typename C = long long>
struct SparseFenwick2D {
  std::vector<C> xs;
  std::vector<std::vector<C>> ys;  // BIT ノード i（1 始まり）が担当する y の整列列
  std::vector<std::vector<T>> t;
  /// 更新しうる点の列から作る。O(n log² n)
  explicit SparseFenwick2D(std::vector<std::pair<C, C>> points) {
    for (auto& p : points) xs.push_back(p.first);
    std::sort(xs.begin(), xs.end());
    xs.erase(std::unique(xs.begin(), xs.end()), xs.end());
    const std::size_t n = xs.size();
    ys.assign(n + 1, {});
    std::sort(points.begin(), points.end(), [](const auto& a, const auto& b) { return a.second < b.second; });
    for (auto& p : points) {
      std::size_t i = static_cast<std::size_t>(std::lower_bound(xs.begin(), xs.end(), p.first) - xs.begin()) + 1;
      for (; i <= n; i += i & (~i + 1))
        if (ys[i].empty() || ys[i].back() != p.second) ys[i].push_back(p.second);
    }
    t.resize(n + 1);
    for (std::size_t i = 0; i <= n; i++) t[i].assign(ys[i].size() + 1, T());
  }
  /// 登録した点 (x, y) に v を加える。O(log² n)
  void add(C x, C y, T v) {
    auto it = std::lower_bound(xs.begin(), xs.end(), x);
    assert(it != xs.end() && *it == x);
    for (std::size_t i = static_cast<std::size_t>(it - xs.begin()) + 1; i < t.size(); i += i & (~i + 1)) {
      auto jt = std::lower_bound(ys[i].begin(), ys[i].end(), y);
      assert(jt != ys[i].end() && *jt == y);
      for (std::size_t j = static_cast<std::size_t>(jt - ys[i].begin()) + 1; j < t[i].size(); j += j & (~j + 1)) t[i][j] += v;
    }
  }
  // [−∞, x) × [y1, y2)
  T prefix(C x, C y1, C y2) const {
    T s = T();
    for (std::size_t i = static_cast<std::size_t>(std::lower_bound(xs.begin(), xs.end(), x) - xs.begin()); i > 0; i &= i - 1) {
      std::size_t a = static_cast<std::size_t>(std::lower_bound(ys[i].begin(), ys[i].end(), y1) - ys[i].begin());
      std::size_t b = static_cast<std::size_t>(std::lower_bound(ys[i].begin(), ys[i].end(), y2) - ys[i].begin());
      for (std::size_t j = b; j > 0; j &= j - 1) s += t[i][j];
      for (std::size_t j = a; j > 0; j &= j - 1) s -= t[i][j];
    }
    return s;
  }
  /// [x1, x2) × [y1, y2) の和を返す（座標は任意）。O(log² n)
  T sum(C x1, C y1, C x2, C y2) const {
    if (!(x1 < x2) || !(y1 < y2)) return T();
    return prefix(x2, y1, y2) - prefix(x1, y1, y2);
  }
};

/// 二次元 Segment Tree（op は可換かつ結合的）
template <typename S, typename Op>
struct SegTree2D {
  int h = 0, w = 0, hs = 1, ws = 1;
  Op op;
  S e;
  std::vector<S> d;
  /// h × w を単位元 e で埋めて作る。O(HW)
  SegTree2D(int h_, int w_, Op op_, S e_) : h(h_), w(w_), op(op_), e(e_) {
    while (hs < h) hs <<= 1;
    while (ws < w) ws <<= 1;
    d.assign(multi_detail::z(2 * hs) * multi_detail::z(2 * ws), e);
  }
  /// 二次元配列 g から作る。O(HW)
  SegTree2D(const std::vector<std::vector<S>>& g, Op op_, S e_)
      : SegTree2D(static_cast<int>(g.size()), g.empty() ? 0 : static_cast<int>(g[0].size()), op_, e_) {
    for (int i = 0; i < h; i++)
      for (int j = 0; j < w; j++) at(i + hs, j + ws) = g[multi_detail::z(i)][multi_detail::z(j)];
    for (int i = 2 * hs - 1; i >= 1; i--) {
      if (i < hs)
        for (int j = ws; j < 2 * ws; j++) at(i, j) = op(at(2 * i, j), at(2 * i + 1, j));
      for (int j = ws - 1; j >= 1; j--) at(i, j) = op(at(i, 2 * j), at(i, 2 * j + 1));
    }
  }
  S& at(int i, int j) { return d[multi_detail::z(i) * multi_detail::z(2 * ws) + multi_detail::z(j)]; }
  const S& at(int i, int j) const { return d[multi_detail::z(i) * multi_detail::z(2 * ws) + multi_detail::z(j)]; }
  /// (x, y) を v にする。O(log H log W)
  void set(int x, int y, S v) {
    assert(0 <= x && x < h && 0 <= y && y < w);
    int i = x + hs;
    at(i, y + ws) = v;
    for (int j = (y + ws) >> 1; j >= 1; j >>= 1) at(i, j) = op(at(i, 2 * j), at(i, 2 * j + 1));
    for (i >>= 1; i >= 1; i >>= 1)
      for (int j = y + ws; j >= 1; j >>= 1) at(i, j) = op(at(2 * i, j), at(2 * i + 1, j));
  }
  /// (x, y) の値を返す。O(1)
  S get(int x, int y) const { return at(x + hs, y + ws); }
  S row_prod(int i, int y1, int y2) const {
    S s = e;
    for (int l = y1 + ws, r = y2 + ws; l < r; l >>= 1, r >>= 1) {
      if (l & 1) s = op(s, at(i, l++));
      if (r & 1) s = op(s, at(i, --r));
    }
    return s;
  }
  /// [x1, x2) × [y1, y2) の積を返す。O(log H log W)
  S prod(int x1, int y1, int x2, int y2) const {
    assert(0 <= x1 && x1 <= x2 && x2 <= h && 0 <= y1 && y1 <= y2 && y2 <= w);
    S s = e;
    for (int l = x1 + hs, r = x2 + hs; l < r; l >>= 1, r >>= 1) {
      if (l & 1) s = op(s, row_prod(l++, y1, y2));
      if (r & 1) s = op(s, row_prod(--r, y1, y2));
    }
    return s;
  }
};

/// 二次元 Sparse Table（op は冪等。min・max・gcd など）
template <typename S, typename Op>
struct SparseTable2D {
  int h = 0, w = 0, lh = 1, lw = 1;
  Op op;
  std::vector<S> t;  // [a][b][i][j]
  std::vector<int> lg;
  std::size_t idx(int a, int b, int i, int j) const {
    return ((multi_detail::z(a) * multi_detail::z(lw) + multi_detail::z(b)) * multi_detail::z(h) + multi_detail::z(i)) * multi_detail::z(w) +
           multi_detail::z(j);
  }
  /// 二次元配列 g から作る。O(HW log H log W)
  SparseTable2D(const std::vector<std::vector<S>>& g, Op op_) : op(op_) {
    h = static_cast<int>(g.size());
    w = h ? static_cast<int>(g[0].size()) : 0;
    int m = std::max(h, w) + 1;
    lg.assign(multi_detail::z(m + 1), 0);
    for (int i = 2; i <= m; i++) lg[multi_detail::z(i)] = lg[multi_detail::z(i / 2)] + 1;
    lh = lg[multi_detail::z(std::max(h, 1))] + 1;
    lw = lg[multi_detail::z(std::max(w, 1))] + 1;
    if (h == 0 || w == 0) return;
    t.resize(multi_detail::z(lh) * multi_detail::z(lw) * multi_detail::z(h) * multi_detail::z(w), g[0][0]);
    for (int a = 0; a < lh; a++)
      for (int b = 0; b < lw; b++)
        for (int i = 0; i + (1 << a) <= h; i++)
          for (int j = 0; j + (1 << b) <= w; j++) {
            if (a == 0 && b == 0) t[idx(0, 0, i, j)] = g[multi_detail::z(i)][multi_detail::z(j)];
            else if (a == 0) t[idx(0, b, i, j)] = op(t[idx(0, b - 1, i, j)], t[idx(0, b - 1, i, j + (1 << (b - 1)))]);
            else t[idx(a, b, i, j)] = op(t[idx(a - 1, b, i, j)], t[idx(a - 1, b, i + (1 << (a - 1)), j)]);
          }
  }
  /// 空でない矩形 [x1, x2) × [y1, y2) の積を返す。O(1)
  S prod(int x1, int y1, int x2, int y2) const {
    assert(0 <= x1 && x1 < x2 && x2 <= h && 0 <= y1 && y1 < y2 && y2 <= w);
    int a = lg[multi_detail::z(x2 - x1)], b = lg[multi_detail::z(y2 - y1)];
    int x3 = x2 - (1 << a), y3 = y2 - (1 << b);
    return op(op(t[idx(a, b, x1, y1)], t[idx(a, b, x1, y3)]), op(t[idx(a, b, x3, y1)], t[idx(a, b, x3, y3)]));
  }
};

/// 静的な点集合の矩形数え上げ・列挙（領域木）
template <typename C = long long>
struct RangeTree {
  int n = 0, sz = 1;
  std::vector<std::pair<C, C>> pts;
  std::vector<int> ord;                             // x で整列した添字
  std::vector<C> xs;                                // ord 順の x
  std::vector<std::vector<std::pair<C, int>>> nd;  // 区間木の各節点が持つ (y, 添字) の整列列
  /// 点の列から作る。O(n log n)
  explicit RangeTree(const std::vector<std::pair<C, C>>& p) : n(static_cast<int>(p.size())), pts(p) {
    ord.resize(p.size());
    for (int i = 0; i < n; i++) ord[multi_detail::z(i)] = i;
    std::sort(ord.begin(), ord.end(), [&](int a, int b) { return pts[multi_detail::z(a)].first < pts[multi_detail::z(b)].first; });
    for (int i : ord) xs.push_back(pts[multi_detail::z(i)].first);
    while (sz < n) sz <<= 1;
    nd.assign(multi_detail::z(2 * sz), {});
    for (int i = 0; i < n; i++) nd[multi_detail::z(sz + i)] = {{pts[multi_detail::z(ord[multi_detail::z(i)])].second, ord[multi_detail::z(i)]}};
    for (int k = sz - 1; k >= 1; k--) {
      auto& a = nd[multi_detail::z(2 * k)];
      auto& b = nd[multi_detail::z(2 * k + 1)];
      nd[multi_detail::z(k)].resize(a.size() + b.size());
      std::merge(a.begin(), a.end(), b.begin(), b.end(), nd[multi_detail::z(k)].begin());
    }
  }
  template <typename F>
  void visit(C x1, C y1, C x2, C y2, F f) const {
    if (!(x1 < x2) || !(y1 < y2)) return;
    int l = static_cast<int>(std::lower_bound(xs.begin(), xs.end(), x1) - xs.begin()) + sz;
    int r = static_cast<int>(std::lower_bound(xs.begin(), xs.end(), x2) - xs.begin()) + sz;
    auto go = [&](int k) {
      const auto& v = nd[multi_detail::z(k)];
      auto a = std::lower_bound(v.begin(), v.end(), std::pair<C, int>(y1, std::numeric_limits<int>::min()));
      auto b = std::lower_bound(v.begin(), v.end(), std::pair<C, int>(y2, std::numeric_limits<int>::min()));
      f(a, b);
    };
    for (; l < r; l >>= 1, r >>= 1) {
      if (l & 1) go(l++);
      if (r & 1) go(--r);
    }
  }
  /// [x1, x2) × [y1, y2) 内の点の個数を返す。O(log² n)
  int count(C x1, C y1, C x2, C y2) const {
    int c = 0;
    visit(x1, y1, x2, y2, [&](auto a, auto b) { c += static_cast<int>(b - a); });
    return c;
  }
  /// [x1, x2) × [y1, y2) 内の点の添字を返す。O(log² n + k)
  std::vector<int> enumerate(C x1, C y1, C x2, C y2) const {
    std::vector<int> res;
    visit(x1, y1, x2, y2, [&](auto a, auto b) {
      for (; a != b; ++a) res.push_back(a->second);
    });
    return res;
  }
};

/// 最近点探索の KD-tree
template <typename C = long long, int D = 2>
struct KDTree {
  using P = std::array<C, D>;
  struct Node {
    int id, axis, l, r;
    P lo, hi;
  };
  std::vector<P> pts;
  std::vector<Node> nodes;
  int root = -1;
  /// 点の列から作る。O(n log n)
  explicit KDTree(const std::vector<P>& p) : pts(p) {
    std::vector<int> ids(p.size());
    for (std::size_t i = 0; i < p.size(); i++) ids[i] = static_cast<int>(i);
    nodes.reserve(p.size());
    root = build(ids, 0, static_cast<int>(ids.size()));
  }
  int build(std::vector<int>& ids, int l, int r) {
    if (l >= r) return -1;
    P lo = pts[multi_detail::z(ids[multi_detail::z(l)])], hi = lo;
    for (int i = l; i < r; i++)
      for (int k = 0; k < D; k++) {
        const C c = pts[multi_detail::z(ids[multi_detail::z(i)])][multi_detail::z(k)];
        lo[multi_detail::z(k)] = std::min(lo[multi_detail::z(k)], c);
        hi[multi_detail::z(k)] = std::max(hi[multi_detail::z(k)], c);
      }
    int axis = 0;
    for (int k = 1; k < D; k++)
      if (hi[multi_detail::z(k)] - lo[multi_detail::z(k)] > hi[multi_detail::z(axis)] - lo[multi_detail::z(axis)]) axis = k;
    int m = (l + r) / 2;
    std::nth_element(ids.begin() + l, ids.begin() + m, ids.begin() + r,
                     [&](int a, int b) { return pts[multi_detail::z(a)][multi_detail::z(axis)] < pts[multi_detail::z(b)][multi_detail::z(axis)]; });
    int me = static_cast<int>(nodes.size());
    nodes.push_back({ids[multi_detail::z(m)], axis, -1, -1, lo, hi});
    int a = build(ids, l, m);
    int b = build(ids, m + 1, r);
    nodes[multi_detail::z(me)].l = a;
    nodes[multi_detail::z(me)].r = b;
    return me;
  }
  static C dist2(const P& a, const P& b) {
    C s = C();
    for (int k = 0; k < D; k++) {
      C d = a[multi_detail::z(k)] - b[multi_detail::z(k)];
      s += d * d;
    }
    return s;
  }
  static C box_dist2(const Node& nd, const P& q) {
    C s = C();
    for (int k = 0; k < D; k++) {
      C d = C();
      if (q[multi_detail::z(k)] < nd.lo[multi_detail::z(k)]) d = nd.lo[multi_detail::z(k)] - q[multi_detail::z(k)];
      else if (nd.hi[multi_detail::z(k)] < q[multi_detail::z(k)]) d = q[multi_detail::z(k)] - nd.hi[multi_detail::z(k)];
      s += d * d;
    }
    return s;
  }
  /// q に最も近い点の {添字, 二乗距離} を返す。平均は速く最悪 O(n)
  std::pair<int, C> nearest(const P& q) const {
    std::pair<int, C> best{-1, std::numeric_limits<C>::max()};
    search(root, q, best);
    return best;
  }
  void search(int v, const P& q, std::pair<int, C>& best) const {
    if (v < 0) return;
    const Node& nd = nodes[multi_detail::z(v)];
    if (best.first >= 0 && box_dist2(nd, q) >= best.second) return;
    C d = dist2(pts[multi_detail::z(nd.id)], q);
    if (best.first < 0 || d < best.second) best = {nd.id, d};
    int first = nd.l, second = nd.r;
    if (!(q[multi_detail::z(nd.axis)] < pts[multi_detail::z(nd.id)][multi_detail::z(nd.axis)])) std::swap(first, second);
    search(first, q, best);
    search(second, q, best);
  }
};

/// 各矩形内の点の重みの和を返す（オフライン）。O((n + q) log(n + q))
template <typename W, typename C>
std::vector<W> rectangle_sum(const std::vector<std::tuple<C, C, W>>& points, const std::vector<std::array<C, 4>>& rects) {
  std::vector<C> ys;
  for (auto& [x, y, w] : points) ys.push_back(y);
  std::sort(ys.begin(), ys.end());
  ys.erase(std::unique(ys.begin(), ys.end()), ys.end());
  auto yid = [&](C y) { return static_cast<std::size_t>(std::lower_bound(ys.begin(), ys.end(), y) - ys.begin()); };
  std::vector<int> po(points.size());
  for (std::size_t i = 0; i < po.size(); i++) po[i] = static_cast<int>(i);
  std::sort(po.begin(), po.end(), [&](int a, int b) { return std::get<0>(points[multi_detail::z(a)]) < std::get<0>(points[multi_detail::z(b)]); });
  // (x, 符号, 矩形番号)
  std::vector<std::tuple<C, int, int>> qs;
  for (std::size_t i = 0; i < rects.size(); i++) {
    qs.push_back({rects[i][0], -1, static_cast<int>(i)});
    qs.push_back({rects[i][2], 1, static_cast<int>(i)});
  }
  std::sort(qs.begin(), qs.end(), [](const auto& a, const auto& b) { return std::get<0>(a) < std::get<0>(b); });
  std::vector<W> bit(ys.size() + 1, W()), ans(rects.size(), W());
  auto add = [&](std::size_t i, W w) {
    for (i++; i < bit.size(); i += i & (~i + 1)) bit[i] += w;
  };
  auto pre = [&](std::size_t r) {
    W s = W();
    for (; r > 0; r &= r - 1) s += bit[r];
    return s;
  };
  std::size_t p = 0;
  for (auto& [x, sg, id] : qs) {
    while (p < po.size() && std::get<0>(points[multi_detail::z(po[p])]) < x) {
      add(yid(std::get<1>(points[multi_detail::z(po[p])])), std::get<2>(points[multi_detail::z(po[p])]));
      p++;
    }
    const auto& rc = rects[multi_detail::z(id)];
    if (!(rc[0] < rc[2]) || !(rc[1] < rc[3])) continue;
    W v = pre(yid(rc[3])) - pre(yid(rc[1]));
    if (sg > 0) ans[multi_detail::z(id)] += v;
    else ans[multi_detail::z(id)] -= v;
  }
  return ans;
}

/// 軸平行な矩形の和集合の面積を返す。O(n log n)
template <typename A = long long, typename C>
A union_area(const std::vector<std::array<C, 4>>& rects) {
  std::vector<C> ys;
  for (auto& r : rects)
    if (r[0] < r[2] && r[1] < r[3]) ys.push_back(r[1]), ys.push_back(r[3]);
  std::sort(ys.begin(), ys.end());
  ys.erase(std::unique(ys.begin(), ys.end()), ys.end());
  if (ys.size() < 2) return A();
  const int m = static_cast<int>(ys.size()) - 1;  // 区間 [ys[i], ys[i+1])
  int sz = 1;
  while (sz < m) sz <<= 1;
  // 各節点: 区間内の被覆回数の最小値と、最小値を取る長さ。add は遅延
  std::vector<int> mn(multi_detail::z(2 * sz), 0), lz(multi_detail::z(2 * sz), 0);
  std::vector<A> len(multi_detail::z(2 * sz), A());
  for (int i = 0; i < sz; i++) {
    if (i < m) len[multi_detail::z(sz + i)] = static_cast<A>(ys[multi_detail::z(i + 1)] - ys[multi_detail::z(i)]);
    else mn[multi_detail::z(sz + i)] = std::numeric_limits<int>::max() / 2;
  }
  auto pull = [&](int k) {
    int a = mn[multi_detail::z(2 * k)], b = mn[multi_detail::z(2 * k + 1)];
    mn[multi_detail::z(k)] = std::min(a, b) + lz[multi_detail::z(k)];
    len[multi_detail::z(k)] = (a == std::min(a, b) ? len[multi_detail::z(2 * k)] : A()) + (b == std::min(a, b) ? len[multi_detail::z(2 * k + 1)] : A());
  };
  for (int k = sz - 1; k >= 1; k--) pull(k);
  auto update = [&](auto&& self, int k, int nl, int nr, int l, int r, int v) -> void {
    if (r <= nl || nr <= l) return;
    if (l <= nl && nr <= r) {
      mn[multi_detail::z(k)] += v;
      lz[multi_detail::z(k)] += v;
      return;
    }
    int mid = (nl + nr) / 2;
    self(self, 2 * k, nl, mid, l, r, v);
    self(self, 2 * k + 1, mid, nr, l, r, v);
    pull(k);
  };
  std::vector<std::tuple<C, int, int, int>> ev;  // x, +1/-1, yl, yr
  for (auto& r : rects) {
    if (!(r[0] < r[2]) || !(r[1] < r[3])) continue;
    int a = static_cast<int>(std::lower_bound(ys.begin(), ys.end(), r[1]) - ys.begin());
    int b = static_cast<int>(std::lower_bound(ys.begin(), ys.end(), r[3]) - ys.begin());
    ev.push_back({r[0], 1, a, b});
    ev.push_back({r[2], -1, a, b});
  }
  std::sort(ev.begin(), ev.end(), [](const auto& a, const auto& b) { return std::get<0>(a) < std::get<0>(b); });
  const A total = static_cast<A>(ys.back() - ys.front());
  A res = A();
  for (std::size_t i = 0; i < ev.size(); i++) {
    if (i > 0) {
      A covered = total - (mn[1] == 0 ? len[1] : A());
      res += covered * static_cast<A>(std::get<0>(ev[i]) - std::get<0>(ev[i - 1]));
    }
    update(update, 1, 0, sz, std::get<2>(ev[i]), std::get<3>(ev[i]), std::get<1>(ev[i]));
  }
  return res;
}

}  // namespace amentorimaru

// END cpp/include/data_structure/multi.hpp
