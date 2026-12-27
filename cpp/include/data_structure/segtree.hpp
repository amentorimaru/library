#pragma once
// BEGIN https://github.com/amentorimaru/library/blob/main/cpp/include/data_structure/segtree.hpp

// SEG-04 Segment Tree / SEG-05 区間加算・最小値 / SEG-06 区間更新・区間和 / SEG-07 区間 affine 変換・区間和
// SEG-10 双対 Segment Tree / SEG-14 Sparse Table
// 添字は 0 始まり、区間は半開区間 [l, r)。演算はラムダなどの関数オブジェクトで渡す。
//
// - SegTree seg(n or v, op, e)  op は結合的、e は単位元。set(i, x)、get(i)、prod(l, r)、all_prod()、
//   max_right(l, pred)（pred(prod(l, r)) が真の最大の r。pred(e) は真）、min_left(r, pred)。構築 O(n)、各 O(log n)
//   例 SegTree seg(v, [](int a, int b) { return std::min(a, b); }, INT_MAX)
// - LazySegTree seg(n or v, op, e, mapping, composition, id)  mapping(f, x) は作用 f を値 x に、
//   composition(f, g) は「g の後に f」を返す。apply(l, r, f)、apply(i, f) と SegTree の操作。各 O(log n)
// - MinSegTree<T> / MaxSegTree<T> / SumSegTree<T>（SEG-04 のプリセット）  set(i, x)、add(i, x)、get(i)、
//   min(l, r)・argmin(l, r)（最も左の位置）/ max(l, r)・argmax(l, r) / sum(l, r)。max_right・min_left もそのまま使える。
//   単位元は省略可（min は T の最大値、max は T の最小値）。(n) か列 v から作る
// - LazySegTree の max_right(l, pred)・min_left(r, pred) も SegTree と同じ意味で使える
// - RangeAddMin<T>（SEG-05）  add(l, r, x)、min(l, r)、set(i, x)、get(i)。初期値は 0 か v。inf は省略可
// - RangeAddMax<T>・RangeAddSum<T>  add(l, r, x) と max(l, r)・sum(l, r)、set、get
// - RangeAssignMin<T>・RangeAssignMax<T>  assign(l, r, x) と min(l, r)・max(l, r)、set、get
// - RangeAssignSum<T>（SEG-06）  assign(l, r, x)、sum(l, r)、get(i)
// - RangeAffineSum<T>（SEG-07）  affine(l, r, a, b) で各値を a x + b に、add(l, r, x)・assign(l, r, x) も（区間加算と代入の混在）、
//   sum(l, r)、set(i, x)、get(i)
//   どちらも (n) か列 v から作る。v の要素型 U は集計型 T と異なってよく、葉を作るときに T へ変換する。
//   型を省略して列から作ると T = default_sum_t<U>（整数は 64 bit。vector<int> なら long long）
// - DualSegTree seg(n, composition, id)  apply(l, r, f) と、位置 i にかかった作用の合成 get(i)。
//   作用は後から加えたものが外側（composition(新, 旧)）。各 O(log n)
// - SparseTable st(v, op)  op は結合的かつ冪等（min、max、gcd など）。prod(l, r) は l < r。構築 O(n log n)、質問 O(1)
// 型の既定: 各プリセットの T を省略すると long long。列から作ると和・加算を含むものは default_sum_t<U>（vector<int> → long long）、
// min・max・代入だけのもの（MinSegTree・MaxSegTree・RangeAssignMin・RangeAssignMax）は要素型のまま。

#include <cassert>
#include <cstddef>
#include <limits>
#include <type_traits>
#include <utility>
#include <vector>

#include "../base/types.hpp"

namespace amentorimaru {

/// 一点更新・区間積の Segment Tree（op は結合的、e は単位元）
template <typename S, typename Op>
struct SegTree {
  int n = 0, size = 1, log = 0;
  std::vector<S> d;
  Op op;
  S e;

  /// 長さ n を e で埋めて作る。O(n)
  SegTree(int n_, Op op_, S e_) : SegTree(std::vector<S>(static_cast<std::size_t>(n_), e_), op_, e_) {}
  /// 列 v から作る。O(n)
  SegTree(const std::vector<S>& v, Op op_, S e_) : n(static_cast<int>(v.size())), op(op_), e(e_) {
    while (size < n) size <<= 1, log++;
    d.assign(2 * static_cast<std::size_t>(size), e);
    for (int i = 0; i < n; i++) d[static_cast<std::size_t>(size + i)] = v[static_cast<std::size_t>(i)];
    for (int i = size - 1; i >= 1; i--) update(i);
  }
  void update(int k) { d[static_cast<std::size_t>(k)] = op(d[static_cast<std::size_t>(2 * k)], d[static_cast<std::size_t>(2 * k + 1)]); }
  /// a[p] = x にする。O(log n)
  void set(int p, S x) {
    assert(0 <= p && p < n);
    p += size;
    d[static_cast<std::size_t>(p)] = x;
    for (int i = 1; i <= log; i++) update(p >> i);
  }
  /// a[p] を返す。O(1)
  S get(int p) const {
    assert(0 <= p && p < n);
    return d[static_cast<std::size_t>(p + size)];
  }
  /// op(a[l], …, a[r−1]) を返す。O(log n)
  S prod(int l, int r) const {
    assert(0 <= l && l <= r && r <= n);
    S sml = e, smr = e;
    l += size, r += size;
    while (l < r) {
      if (l & 1) sml = op(sml, d[static_cast<std::size_t>(l++)]);
      if (r & 1) smr = op(d[static_cast<std::size_t>(--r)], smr);
      l >>= 1, r >>= 1;
    }
    return op(sml, smr);
  }
  /// 全体の積を返す。O(1)
  S all_prod() const { return d[1]; }
  /// pred(prod(l, r)) が真となる最大の r を返す（pred(e) は真）。O(log n)
  template <typename F>
  int max_right(int l, F pred) const {
    assert(0 <= l && l <= n && pred(e));
    if (l == n) return n;
    l += size;
    S sm = e;
    do {
      while (l % 2 == 0) l >>= 1;
      if (!pred(op(sm, d[static_cast<std::size_t>(l)]))) {
        while (l < size) {
          l = 2 * l;
          if (pred(op(sm, d[static_cast<std::size_t>(l)]))) sm = op(sm, d[static_cast<std::size_t>(l++)]);
        }
        return l - size;
      }
      sm = op(sm, d[static_cast<std::size_t>(l++)]);
    } while ((l & -l) != l);
    return n;
  }
  /// pred(prod(l, r)) が真となる最小の l を返す。O(log n)
  template <typename F>
  int min_left(int r, F pred) const {
    assert(0 <= r && r <= n && pred(e));
    if (r == 0) return 0;
    r += size;
    S sm = e;
    do {
      r--;
      while (r > 1 && (r % 2)) r >>= 1;
      if (!pred(op(d[static_cast<std::size_t>(r)], sm))) {
        while (r < size) {
          r = 2 * r + 1;
          if (pred(op(d[static_cast<std::size_t>(r)], sm))) sm = op(d[static_cast<std::size_t>(r--)], sm);
        }
        return r + 1 - size;
      }
      sm = op(d[static_cast<std::size_t>(r)], sm);
    } while ((r & -r) != r);
    return 0;
  }
};

/// 区間作用・区間積の遅延 Segment Tree（mapping(f, x) で作用、composition(f, g) は g の後に f）
template <typename S, typename F, typename Op, typename Mapping, typename Composition>
struct LazySegTree {
  int n = 0, size = 1, log = 0;
  std::vector<S> d;
  std::vector<F> lz;
  Op op;
  S e;
  Mapping mapping;
  Composition composition;
  F id;

  /// 長さ n を e で埋めて作る。O(n)
  LazySegTree(int n_, Op op_, S e_, Mapping m_, Composition c_, F id_)
      : LazySegTree(std::vector<S>(static_cast<std::size_t>(n_), e_), op_, e_, m_, c_, id_) {}
  /// 列 v から作る。O(n)
  LazySegTree(const std::vector<S>& v, Op op_, S e_, Mapping m_, Composition c_, F id_)
      : n(static_cast<int>(v.size())), op(op_), e(e_), mapping(m_), composition(c_), id(id_) {
    while (size < n) size <<= 1, log++;
    d.assign(2 * static_cast<std::size_t>(size), e);
    lz.assign(static_cast<std::size_t>(size), id);
    for (int i = 0; i < n; i++) d[static_cast<std::size_t>(size + i)] = v[static_cast<std::size_t>(i)];
    for (int i = size - 1; i >= 1; i--) update(i);
  }

  void update(int k) { d[static_cast<std::size_t>(k)] = op(d[static_cast<std::size_t>(2 * k)], d[static_cast<std::size_t>(2 * k + 1)]); }
  void all_apply(int k, const F& f) {
    d[static_cast<std::size_t>(k)] = mapping(f, d[static_cast<std::size_t>(k)]);
    if (k < size) lz[static_cast<std::size_t>(k)] = composition(f, lz[static_cast<std::size_t>(k)]);
  }
  void push(int k) {
    all_apply(2 * k, lz[static_cast<std::size_t>(k)]);
    all_apply(2 * k + 1, lz[static_cast<std::size_t>(k)]);
    lz[static_cast<std::size_t>(k)] = id;
  }

  /// a[p] = x にする。O(log n)
  void set(int p, S x) {
    assert(0 <= p && p < n);
    p += size;
    for (int i = log; i >= 1; i--) push(p >> i);
    d[static_cast<std::size_t>(p)] = x;
    for (int i = 1; i <= log; i++) update(p >> i);
  }
  /// a[p] を返す。O(log n)
  S get(int p) {
    assert(0 <= p && p < n);
    p += size;
    for (int i = log; i >= 1; i--) push(p >> i);
    return d[static_cast<std::size_t>(p)];
  }
  /// op(a[l], …, a[r−1]) を返す。O(log n)
  S prod(int l, int r) {
    assert(0 <= l && l <= r && r <= n);
    if (l == r) return e;
    l += size, r += size;
    for (int i = log; i >= 1; i--) {
      if (((l >> i) << i) != l) push(l >> i);
      if (((r >> i) << i) != r) push((r - 1) >> i);
    }
    S sml = e, smr = e;
    while (l < r) {
      if (l & 1) sml = op(sml, d[static_cast<std::size_t>(l++)]);
      if (r & 1) smr = op(d[static_cast<std::size_t>(--r)], smr);
      l >>= 1, r >>= 1;
    }
    return op(sml, smr);
  }
  /// 全体の積を返す。O(1)
  S all_prod() const { return d[1]; }
  /// a[p] に作用 f をかける。O(log n)
  void apply(int p, const F& f) {
    assert(0 <= p && p < n);
    p += size;
    for (int i = log; i >= 1; i--) push(p >> i);
    d[static_cast<std::size_t>(p)] = mapping(f, d[static_cast<std::size_t>(p)]);
    for (int i = 1; i <= log; i++) update(p >> i);
  }
  /// [l, r) に作用 f をかける。O(log n)
  void apply(int l, int r, const F& f) {
    assert(0 <= l && l <= r && r <= n);
    if (l == r) return;
    l += size, r += size;
    for (int i = log; i >= 1; i--) {
      if (((l >> i) << i) != l) push(l >> i);
      if (((r >> i) << i) != r) push((r - 1) >> i);
    }
    {
      int l2 = l, r2 = r;
      while (l < r) {
        if (l & 1) all_apply(l++, f);
        if (r & 1) all_apply(--r, f);
        l >>= 1, r >>= 1;
      }
      l = l2, r = r2;
    }
    for (int i = 1; i <= log; i++) {
      if (((l >> i) << i) != l) update(l >> i);
      if (((r >> i) << i) != r) update((r - 1) >> i);
    }
  }
  /// pred(prod(l, r)) が真となる最大の r を返す（pred(e) は真）。O(log n)
  template <typename G>
  int max_right(int l, G pred) {
    assert(0 <= l && l <= n && pred(e));
    if (l == n) return n;
    l += size;
    for (int i = log; i >= 1; i--) push(l >> i);
    S sm = e;
    do {
      while (l % 2 == 0) l >>= 1;
      if (!pred(op(sm, d[static_cast<std::size_t>(l)]))) {
        while (l < size) {
          push(l);
          l = 2 * l;
          if (pred(op(sm, d[static_cast<std::size_t>(l)]))) sm = op(sm, d[static_cast<std::size_t>(l++)]);
        }
        return l - size;
      }
      sm = op(sm, d[static_cast<std::size_t>(l++)]);
    } while ((l & -l) != l);
    return n;
  }
  /// pred(prod(l, r)) が真となる最小の l を返す（pred(e) は真）。O(log n)
  template <typename G>
  int min_left(int r, G pred) {
    assert(0 <= r && r <= n && pred(e));
    if (r == 0) return 0;
    r += size;
    for (int i = log; i >= 1; i--) push((r - 1) >> i);
    S sm = e;
    do {
      r--;
      while (r > 1 && (r % 2)) r >>= 1;
      if (!pred(op(d[static_cast<std::size_t>(r)], sm))) {
        while (r < size) {
          push(r);
          r = 2 * r + 1;
          if (pred(op(d[static_cast<std::size_t>(r)], sm))) sm = op(d[static_cast<std::size_t>(r--)], sm);
        }
        return r + 1 - size;
      }
      sm = op(d[static_cast<std::size_t>(r)], sm);
    } while ((r & -r) != r);
    return 0;
  }
};

namespace detail {
template <typename T>
struct MinOp {
  T operator()(const T& a, const T& b) const { return b < a ? b : a; }
};
template <typename T>
struct MaxOp {
  T operator()(const T& a, const T& b) const { return a < b ? b : a; }
};
template <typename T>
struct SumOp {
  T operator()(const T& a, const T& b) const { return a + b; }
};
template <typename T>
struct AddMap {
  T operator()(const T& f, const T& x) const { return f + x; }
};
template <typename T>
struct AddComp {
  T operator()(const T& f, const T& g) const { return f + g; }
};
template <typename T>
struct SumLen {
  T sum;
  long long len;
};
template <typename T>
struct SumLenOp {
  SumLen<T> operator()(const SumLen<T>& a, const SumLen<T>& b) const { return {a.sum + b.sum, a.len + b.len}; }
};
template <typename T>
struct Assign {
  bool has;
  T x;
};
template <typename T>
struct AssignMap {
  SumLen<T> operator()(const Assign<T>& f, const SumLen<T>& s) const { return f.has ? SumLen<T>{f.x * static_cast<T>(s.len), s.len} : s; }
};
template <typename T>
struct AssignComp {
  Assign<T> operator()(const Assign<T>& f, const Assign<T>& g) const { return f.has ? f : g; }
};
template <typename T>
struct AddSumMap {
  SumLen<T> operator()(const T& f, const SumLen<T>& s) const { return {s.sum + f * static_cast<T>(s.len), s.len}; }
};
// 区間代入（has が偽なら恒等）を min・max の値へ
template <typename T>
struct AssignValMap {
  T operator()(const Assign<T>& f, const T& x) const { return f.has ? f.x : x; }
};
template <typename T>
struct Affine {
  T a, b;
};
template <typename T>
struct AffineMap {
  SumLen<T> operator()(const Affine<T>& f, const SumLen<T>& s) const { return {f.a * s.sum + f.b * static_cast<T>(s.len), s.len}; }
};
template <typename T>
struct AffineComp {
  Affine<T> operator()(const Affine<T>& f, const Affine<T>& g) const { return {f.a * g.a, f.a * g.b + f.b}; }
};
// 葉を作る時点で集計型 T に変換する（入力型 U は T と異なってよい）
template <typename T, typename U>
std::vector<SumLen<T>> with_len(const std::vector<U>& v) {
  std::vector<SumLen<T>> s(v.size());
  for (std::size_t i = 0; i < v.size(); i++) s[i] = {static_cast<T>(v[i]), 1};
  return s;
}
}  // namespace detail

// 一点更新のプリセット（区間 min・max・和）。Base は SegTree そのもの（max_right などもそのまま使える）
template <typename T, typename Op>
struct PresetSeg : SegTree<T, Op> {
  using SegTree<T, Op>::SegTree;
  /// a[i] に x を加える。O(log n)
  void add(int i, T x) { this->set(i, this->get(i) + x); }
};

/// 一点更新・区間最小（空区間は inf、省略時は T の最大値）
template <typename T = long long>
struct MinSegTree : PresetSeg<T, detail::MinOp<T>> {
  using Base = PresetSeg<T, detail::MinOp<T>>;
  /// 列 v から作る。O(n)
  explicit MinSegTree(const std::vector<T>& v, T inf = std::numeric_limits<T>::max()) : Base(v, detail::MinOp<T>(), inf) {}
  /// 長さ n を inf で埋めて作る。O(n)
  explicit MinSegTree(int n_, T inf = std::numeric_limits<T>::max()) : Base(n_, detail::MinOp<T>(), inf) {}
  /// [l, r) の最小値を返す（空なら inf）。O(log n)
  T min(int l, int r) const { return this->prod(l, r); }
  /// [l, r) で最小値をとる最も左の位置を返す（l < r）。O(log n)
  int argmin(int l, int r) const {
    assert(l < r);
    const T m = min(l, r);
    if (!(m < this->e)) return l;  // すべて inf なら左端
    return this->max_right(l, [&](const T& v) { return m < v; });
  }
};
/// 一点更新・区間最大（空区間は minus_inf、省略時は T の最小値）
template <typename T = long long>
struct MaxSegTree : PresetSeg<T, detail::MaxOp<T>> {
  using Base = PresetSeg<T, detail::MaxOp<T>>;
  /// 列 v から作る。O(n)
  explicit MaxSegTree(const std::vector<T>& v, T minus_inf = std::numeric_limits<T>::lowest()) : Base(v, detail::MaxOp<T>(), minus_inf) {}
  /// 長さ n を minus_inf で埋めて作る。O(n)
  explicit MaxSegTree(int n_, T minus_inf = std::numeric_limits<T>::lowest()) : Base(n_, detail::MaxOp<T>(), minus_inf) {}
  /// [l, r) の最大値を返す（空なら minus_inf）。O(log n)
  T max(int l, int r) const { return this->prod(l, r); }
  /// [l, r) で最大値をとる最も左の位置を返す（l < r）。O(log n)
  int argmax(int l, int r) const {
    assert(l < r);
    const T m = max(l, r);
    if (!(this->e < m)) return l;  // すべて minus_inf なら左端
    return this->max_right(l, [&](const T& v) { return v < m; });
  }
};
/// 一点更新・区間和
template <typename T = long long>
struct SumSegTree : PresetSeg<T, detail::SumOp<T>> {
  using Base = PresetSeg<T, detail::SumOp<T>>;
  /// 列 v から作る。O(n)
  explicit SumSegTree(const std::vector<T>& v) : Base(v, detail::SumOp<T>(), T(0)) {}
  /// 要素型の違う列 v から作る（T に変換して集計）。O(n)
  template <typename U, std::enable_if_t<!std::is_same_v<U, T>, int> = 0>
  explicit SumSegTree(const std::vector<U>& v) : SumSegTree(std::vector<T>(v.begin(), v.end())) {}
  /// 長さ n の全 0 で作る。O(n)
  explicit SumSegTree(int n_) : Base(n_, detail::SumOp<T>(), T(0)) {}
  /// [l, r) の和を返す。O(log n)
  T sum(int l, int r) const { return this->prod(l, r); }
};
template <typename U>
MinSegTree(const std::vector<U>&) -> MinSegTree<U>;
template <typename U>
MaxSegTree(const std::vector<U>&) -> MaxSegTree<U>;
template <typename U>
SumSegTree(const std::vector<U>&) -> SumSegTree<default_sum_t<U>>;

/// 区間加算・区間最小
template <typename T = long long>
struct RangeAddMin {
  LazySegTree<T, T, detail::MinOp<T>, detail::AddMap<T>, detail::AddComp<T>> seg;
  /// 列 v から作る（inf は空区間の最小値。省略時は T の最大値）。O(n)
  explicit RangeAddMin(const std::vector<T>& v, T inf = std::numeric_limits<T>::max())
      : seg(v, detail::MinOp<T>(), inf, detail::AddMap<T>(), detail::AddComp<T>(), T(0)) {}
  /// 要素型の違う列 v から作る（T に変換）。O(n)
  template <typename U, std::enable_if_t<!std::is_same_v<U, T>, int> = 0>
  explicit RangeAddMin(const std::vector<U>& v, T inf = std::numeric_limits<T>::max()) : RangeAddMin(std::vector<T>(v.begin(), v.end()), inf) {}
  /// 長さ n の全 0 で作る。O(n)
  explicit RangeAddMin(int n, T inf = std::numeric_limits<T>::max()) : RangeAddMin(std::vector<T>(static_cast<std::size_t>(n), T(0)), inf) {}
  /// [l, r) に x を加える。O(log n)
  void add(int l, int r, T x) { seg.apply(l, r, x); }
  /// [l, r) の最小値を返す。O(log n)
  T min(int l, int r) { return seg.prod(l, r); }
  /// a[i] = x にする。O(log n)
  void set(int i, T x) { seg.set(i, x); }
  /// a[i] を返す。O(log n)
  T get(int i) { return seg.get(i); }
};

/// 区間加算・区間最大
template <typename T = long long>
struct RangeAddMax {
  LazySegTree<T, T, detail::MaxOp<T>, detail::AddMap<T>, detail::AddComp<T>> seg;
  /// 列 v から作る（minus_inf は空区間の最大値。省略時は T の最小値）。O(n)
  explicit RangeAddMax(const std::vector<T>& v, T minus_inf = std::numeric_limits<T>::lowest())
      : seg(v, detail::MaxOp<T>(), minus_inf, detail::AddMap<T>(), detail::AddComp<T>(), T(0)) {}
  /// 要素型の違う列 v から作る（T に変換）。O(n)
  template <typename U, std::enable_if_t<!std::is_same_v<U, T>, int> = 0>
  explicit RangeAddMax(const std::vector<U>& v, T minus_inf = std::numeric_limits<T>::lowest()) : RangeAddMax(std::vector<T>(v.begin(), v.end()), minus_inf) {}
  /// 長さ n の全 0 で作る。O(n)
  explicit RangeAddMax(int n, T minus_inf = std::numeric_limits<T>::lowest()) : RangeAddMax(std::vector<T>(static_cast<std::size_t>(n), T(0)), minus_inf) {}
  /// [l, r) に x を加える。O(log n)
  void add(int l, int r, T x) { seg.apply(l, r, x); }
  /// [l, r) の最大値を返す。O(log n)
  T max(int l, int r) { return seg.prod(l, r); }
  /// a[i] = x にする。O(log n)
  void set(int i, T x) { seg.set(i, x); }
  /// a[i] を返す。O(log n)
  T get(int i) { return seg.get(i); }
};

/// 区間加算・区間和
template <typename T = long long>
struct RangeAddSum {
  using S = detail::SumLen<T>;
  LazySegTree<S, T, detail::SumLenOp<T>, detail::AddSumMap<T>, detail::AddComp<T>> seg;
  /// 列 v から作る。O(n)
  explicit RangeAddSum(const std::vector<T>& v)
      : seg(detail::with_len<T>(v), detail::SumLenOp<T>(), S{T(0), 0}, detail::AddSumMap<T>(), detail::AddComp<T>(), T(0)) {}
  /// 要素型の違う列 v から作る（T に変換して集計）。O(n)
  template <typename U, std::enable_if_t<!std::is_same_v<U, T>, int> = 0>
  explicit RangeAddSum(const std::vector<U>& v)
      : seg(detail::with_len<T>(v), detail::SumLenOp<T>(), S{T(0), 0}, detail::AddSumMap<T>(), detail::AddComp<T>(), T(0)) {}
  /// 長さ n の全 0 で作る。O(n)
  explicit RangeAddSum(int n) : RangeAddSum(std::vector<T>(static_cast<std::size_t>(n), T(0))) {}
  /// [l, r) に x を加える。O(log n)
  void add(int l, int r, T x) { seg.apply(l, r, x); }
  /// [l, r) の和を返す。O(log n)
  T sum(int l, int r) { return seg.prod(l, r).sum; }
  /// a[i] = x にする。O(log n)
  void set(int i, T x) { seg.set(i, S{x, 1}); }
  /// a[i] を返す。O(log n)
  T get(int i) { return seg.get(i).sum; }
};

/// 区間代入・区間最小
template <typename T = long long>
struct RangeAssignMin {
  using F = detail::Assign<T>;
  LazySegTree<T, F, detail::MinOp<T>, detail::AssignValMap<T>, detail::AssignComp<T>> seg;
  /// 列 v から作る（inf は空区間の最小値。省略時は T の最大値）。O(n)
  explicit RangeAssignMin(const std::vector<T>& v, T inf = std::numeric_limits<T>::max())
      : seg(v, detail::MinOp<T>(), inf, detail::AssignValMap<T>(), detail::AssignComp<T>(), F{false, T(0)}) {}
  /// 長さ n の全 0 で作る。O(n)
  explicit RangeAssignMin(int n, T inf = std::numeric_limits<T>::max()) : RangeAssignMin(std::vector<T>(static_cast<std::size_t>(n), T(0)), inf) {}
  /// [l, r) を x にする。O(log n)
  void assign(int l, int r, T x) { seg.apply(l, r, F{true, x}); }
  /// [l, r) の最小値を返す。O(log n)
  T min(int l, int r) { return seg.prod(l, r); }
  /// a[i] = x にする。O(log n)
  void set(int i, T x) { seg.set(i, x); }
  /// a[i] を返す。O(log n)
  T get(int i) { return seg.get(i); }
};

/// 区間代入・区間最大
template <typename T = long long>
struct RangeAssignMax {
  using F = detail::Assign<T>;
  LazySegTree<T, F, detail::MaxOp<T>, detail::AssignValMap<T>, detail::AssignComp<T>> seg;
  /// 列 v から作る（minus_inf は空区間の最大値。省略時は T の最小値）。O(n)
  explicit RangeAssignMax(const std::vector<T>& v, T minus_inf = std::numeric_limits<T>::lowest())
      : seg(v, detail::MaxOp<T>(), minus_inf, detail::AssignValMap<T>(), detail::AssignComp<T>(), F{false, T(0)}) {}
  /// 長さ n の全 0 で作る。O(n)
  explicit RangeAssignMax(int n, T minus_inf = std::numeric_limits<T>::lowest()) : RangeAssignMax(std::vector<T>(static_cast<std::size_t>(n), T(0)), minus_inf) {}
  /// [l, r) を x にする。O(log n)
  void assign(int l, int r, T x) { seg.apply(l, r, F{true, x}); }
  /// [l, r) の最大値を返す。O(log n)
  T max(int l, int r) { return seg.prod(l, r); }
  /// a[i] = x にする。O(log n)
  void set(int i, T x) { seg.set(i, x); }
  /// a[i] を返す。O(log n)
  T get(int i) { return seg.get(i); }
};

/// 区間代入・区間和
template <typename T = long long>
struct RangeAssignSum {
  using S = detail::SumLen<T>;
  using F = detail::Assign<T>;
  LazySegTree<S, F, detail::SumLenOp<T>, detail::AssignMap<T>, detail::AssignComp<T>> seg;
  // 要素型が T の列（波括弧の初期化子リストも可）
  /// 列 v から作る。O(n)
  explicit RangeAssignSum(const std::vector<T>& v)
      : seg(detail::with_len<T>(v), detail::SumLenOp<T>(), S{T(0), 0}, detail::AssignMap<T>(), detail::AssignComp<T>(), F{false, T(0)}) {}
  // 要素型 U が T と異なる列。葉を作るときに T へ変換する
  /// 要素型の違う列 v から作る（T に変換して集計）。O(n)
  template <typename U, std::enable_if_t<!std::is_same_v<U, T>, int> = 0>
  explicit RangeAssignSum(const std::vector<U>& v)
      : seg(detail::with_len<T>(v), detail::SumLenOp<T>(), S{T(0), 0}, detail::AssignMap<T>(), detail::AssignComp<T>(), F{false, T(0)}) {}
  /// 長さ n の全 0 で作る。O(n)
  explicit RangeAssignSum(int n) : RangeAssignSum(std::vector<T>(static_cast<std::size_t>(n), T(0))) {}
  /// [l, r) を x にする。O(log n)
  void assign(int l, int r, T x) { seg.apply(l, r, F{true, x}); }
  /// [l, r) の和を返す。O(log n)
  T sum(int l, int r) { return seg.prod(l, r).sum; }
  /// a[i] = x にする。O(log n)
  void set(int i, T x) { seg.set(i, S{x, 1}); }
  /// a[i] を返す。O(log n)
  T get(int i) { return seg.get(i).sum; }
};

/// 区間 affine 変換（x → ax + b）・区間和
template <typename T = long long>
struct RangeAffineSum {
  using S = detail::SumLen<T>;
  using F = detail::Affine<T>;
  LazySegTree<S, F, detail::SumLenOp<T>, detail::AffineMap<T>, detail::AffineComp<T>> seg;
  // 要素型が T の列（波括弧の初期化子リストも可）
  /// 列 v から作る。O(n)
  explicit RangeAffineSum(const std::vector<T>& v)
      : seg(detail::with_len<T>(v), detail::SumLenOp<T>(), S{T(0), 0}, detail::AffineMap<T>(), detail::AffineComp<T>(), F{T(1), T(0)}) {}
  // 要素型 U が T と異なる列。葉を作るときに T へ変換する
  /// 要素型の違う列 v から作る（T に変換して集計）。O(n)
  template <typename U, std::enable_if_t<!std::is_same_v<U, T>, int> = 0>
  explicit RangeAffineSum(const std::vector<U>& v)
      : seg(detail::with_len<T>(v), detail::SumLenOp<T>(), S{T(0), 0}, detail::AffineMap<T>(), detail::AffineComp<T>(), F{T(1), T(0)}) {}
  /// 長さ n の全 0 で作る。O(n)
  explicit RangeAffineSum(int n) : RangeAffineSum(std::vector<T>(static_cast<std::size_t>(n), T(0))) {}
  /// [l, r) の各値を a x + b にする。O(log n)
  void affine(int l, int r, T a, T b) { seg.apply(l, r, F{a, b}); }
  /// [l, r) に x を加える（affine(l, r, 1, x)）。O(log n)
  void add(int l, int r, T x) { affine(l, r, T(1), x); }
  /// [l, r) を x にする（affine(l, r, 0, x)）。O(log n)
  void assign(int l, int r, T x) { affine(l, r, T(0), x); }
  /// [l, r) の和を返す。O(log n)
  T sum(int l, int r) { return seg.prod(l, r).sum; }
  /// a[i] = x にする。O(log n)
  void set(int i, T x) { seg.set(i, S{x, 1}); }
  /// a[i] を返す。O(log n)
  T get(int i) { return seg.get(i).sum; }
};

// 列から作るとき型を省略すると集計型を推論する（整数は 64 bit。vector<int> → RangeAssignSum<long long>）
template <typename U>
RangeAssignSum(const std::vector<U>&) -> RangeAssignSum<default_sum_t<U>>;
template <typename U>
RangeAddSum(const std::vector<U>&) -> RangeAddSum<default_sum_t<U>>;
template <typename U>
RangeAddMin(const std::vector<U>&) -> RangeAddMin<default_sum_t<U>>;
template <typename U>
RangeAddMax(const std::vector<U>&) -> RangeAddMax<default_sum_t<U>>;
template <typename U>
RangeAssignMin(const std::vector<U>&) -> RangeAssignMin<U>;
template <typename U>
RangeAssignMax(const std::vector<U>&) -> RangeAssignMax<U>;
template <typename U>
RangeAffineSum(const std::vector<U>&) -> RangeAffineSum<default_sum_t<U>>;

/// 区間作用・一点取得の双対 Segment Tree（後から加えた作用が外側）
template <typename F, typename Composition>
struct DualSegTree {
  int n = 0, size = 1, log = 0;
  std::vector<F> lz;
  Composition composition;
  F id;

  /// 長さ n を恒等作用 id で埋めて作る。O(n)
  DualSegTree(int n_, Composition c_, F id_) : n(n_), composition(c_), id(id_) {
    assert(0 <= n);
    while (size < n) size <<= 1, log++;
    lz.assign(2 * static_cast<std::size_t>(size), id);
  }
  void push(int k) {
    for (int c : {2 * k, 2 * k + 1}) lz[static_cast<std::size_t>(c)] = composition(lz[static_cast<std::size_t>(k)], lz[static_cast<std::size_t>(c)]);
    lz[static_cast<std::size_t>(k)] = id;
  }
  /// [l, r) に作用 f をかける。O(log n)
  void apply(int l, int r, const F& f) {
    assert(0 <= l && l <= r && r <= n);
    if (l == r) return;
    l += size, r += size;
    // 非可換な作用でも順序を保つため、先に上の作用を下ろしておく
    for (int i = log; i >= 1; i--) {
      if (((l >> i) << i) != l) push(l >> i);
      if (((r >> i) << i) != r) push((r - 1) >> i);
    }
    while (l < r) {
      if (l & 1) lz[static_cast<std::size_t>(l)] = composition(f, lz[static_cast<std::size_t>(l)]), l++;
      if (r & 1) --r, lz[static_cast<std::size_t>(r)] = composition(f, lz[static_cast<std::size_t>(r)]);
      l >>= 1, r >>= 1;
    }
  }
  /// 位置 p にかかった作用の合成を返す。O(log n)
  F get(int p) const {
    assert(0 <= p && p < n);
    p += size;
    F f = lz[static_cast<std::size_t>(p)];
    for (p >>= 1; p >= 1; p >>= 1) f = composition(lz[static_cast<std::size_t>(p)], f);
    return f;
  }
};

/// 静的な区間積（op は結合的かつ冪等。min・max・gcd など）
template <typename T, typename Op>
struct SparseTable {
  std::vector<std::vector<T>> t;
  std::vector<int> lg;
  Op op;
  /// 列 v から作る。O(n log n)
  SparseTable(const std::vector<T>& v, Op op_) : op(op_) {
    const std::size_t n = v.size();
    lg.assign(n + 1, 0);
    for (std::size_t i = 2; i <= n; i++) lg[i] = lg[i / 2] + 1;
    t.push_back(v);
    for (std::size_t k = 1; (std::size_t{1} << k) <= n; k++) {
      const std::size_t len = std::size_t{1} << k;
      t.emplace_back(n - len + 1);
      for (std::size_t i = 0; i + len <= n; i++) t[k][i] = op(t[k - 1][i], t[k - 1][i + len / 2]);
    }
  }
  /// [l, r)（l < r）の積を返す。O(1)
  T prod(int l, int r) const {
    assert(0 <= l && l < r && static_cast<std::size_t>(r) <= t[0].size());
    const int k = lg[static_cast<std::size_t>(r - l)];
    return op(t[static_cast<std::size_t>(k)][static_cast<std::size_t>(l)], t[static_cast<std::size_t>(k)][static_cast<std::size_t>(r - (1 << k))]);
  }
};

}  // namespace amentorimaru
// END cpp/include/data_structure/segtree.hpp
