#pragma once
// BEGIN https://github.com/amentorimaru/library/blob/main/cpp/include/other/offline.hpp

// OFF-01 平方分割 / OFF-02 Mo 法 / OFF-03 更新付き Mo 法 / OFF-04 rollback Mo 法 / OFF-05 木上の Mo 法
// OFF-06 並列二分探索 / OFF-07 CDQ 分割統治 / OFF-08 時間軸 Segment Tree / OFF-09 平面走査 / OFF-10 Hilbert 順序
// 添字は 0 始まり、区間は半開区間 [l, r)。
//
// - SqrtDecomposition<S, Op> sq(v, op, e)  set(i, x) はブロックを再計算 O(√n)、prod(l, r) は O(√n)
// - Mo mo(n)  add(l, r) で質問を積み、run(add_left, add_right, erase_left, erase_right, out) は
//   窓 [L, R) を動かしながら out(質問番号) を呼ぶ。add_left(i) は窓に i を左から加える、などの意味。
//   run(add, erase, out) は左右の区別が無い版。hilbert = true にすると Hilbert 順で並べる。O((n + q)√n) 回の移動
// - MoWithUpdates mo(n)  add_query(l, r, t) の t はそれまでに行われた更新の個数。
//   run(add(i), erase(i), update(k, L, R), out(質問番号)) の update(k, L, R) は k 番目の更新を適用または取り消す
//   （同じ k が交互に来る。位置と値の交換で書くと楽）。L, R は現在の窓。移動は q≈n で n^(5/3) 程度
// - RollbackMo mo(n)  add(l, r)。run(add_left, add_right, snapshot, rollback, out)  削除を使わない。
//   snapshot() は現在の状態に印を付け（入れ子になる）、rollback() は直近の印まで戻して印を外す。
//   最初の状態は空。O((n + q)√n) 回の追加
// - TreeMo mo(g, root = 0)  g は無向の木（Graph）。add(u, v) で頂点対の質問。
//   run(toggle(v), out(質問番号))  toggle は頂点 v の有無を反転。out の時点で有効な頂点は u-v パス上の頂点ちょうど
// - parallel_binary_search(q, t, init, apply(k), check(i))  更新 0..t-1 を順に apply すると check(i) が単調に真へ変わるとき、
//   各質問 i について「先頭 k 個を適用すると真」になる最小の k（0..t、どれでも偽なら t + 1）。init() は状態を空に戻す。
//   init と全 apply を O(log t) 周行う
// - dominance_count_3d(points)  各点 i について a_j ≤ a_i、b_j ≤ b_i、c_j ≤ c_i を満たす j ≠ i の個数（CDQ と BIT）。O(n log² n)
// - cdq(n, solve(l, m, r))  [l, m) から [m, r) への寄与を計算する solve を分割統治の順に呼ぶ（左を先に再帰し、次に solve、次に右）
// - TimelineSegTree<Op> ts(t)  add(l, r, op) で時刻 [l, r) に有効な操作を登録。
//   run(apply(op), undo(), leaf(time))  apply・undo は対になる巻き戻し可能な操作（undo は直近の apply を取り消す）。
//   O(q log t) 回の apply
// - plane_sweep(intervals, on_start(id), on_end(id), between(x1, x2))  区間 [l, r) を座標順に処理する。
//   同じ座標では終了を開始より先に処理し、隣り合う座標 x1 < x2 の間で between を呼ぶ（その時点の有効集合が区間の上）
// - max_overlap(intervals)  {同時に有効な最大個数, その座標の一つ}。O(n log n)
// - hilbert_order(x, y, b)  0 ≤ x, y < 2^b の Hilbert 曲線上の順位。O(b)

#include <algorithm>
#include <array>
#include <cassert>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <tuple>
#include <utility>
#include <vector>

#include "../graph/graph.hpp"

namespace amentorimaru {

namespace offline_detail {
inline std::size_t z(int x) { return static_cast<std::size_t>(x); }
}  // namespace offline_detail

/// (x, y)（0 <= x, y < 2^b）の Hilbert 曲線上の順位を返す。O(b)
inline std::uint64_t hilbert_order(std::uint64_t x, std::uint64_t y, int b) {
  std::uint64_t d = 0;
  for (std::uint64_t s = std::uint64_t(1) << (b - 1); s > 0; s >>= 1) {
    std::uint64_t rx = (x & s) ? 1 : 0, ry = (y & s) ? 1 : 0;
    d += s * s * ((3 * rx) ^ ry);
    if (ry == 0) {
      if (rx == 1) x = s - 1 - (x & (s - 1)), y = s - 1 - (y & (s - 1));
      std::swap(x, y);
    }
    x &= s - 1, y &= s - 1;
  }
  return d;
}

/// 平方分割（点更新・区間積）
template <typename S, typename Op>
struct SqrtDecomposition {
  int n = 0, bs = 1;
  std::vector<S> a, blk;
  Op op;
  S e;
  /// 列 v、結合的な op、単位元 e から作る。O(n)
  SqrtDecomposition(const std::vector<S>& v, Op op_, S e_) : n(static_cast<int>(v.size())), a(v), op(op_), e(e_) {
    while (bs * bs < n) bs++;
    blk.assign(offline_detail::z((n + bs - 1) / bs), e);
    for (int b = 0; b < static_cast<int>(blk.size()); b++) rebuild(b);
  }
  void rebuild(int b) {
    S s = e;
    for (int i = b * bs; i < std::min(n, (b + 1) * bs); i++) s = op(s, a[offline_detail::z(i)]);
    blk[offline_detail::z(b)] = s;
  }
  /// a[i] = x にする。O(√n)
  void set(int i, S x) {
    a[offline_detail::z(i)] = x;
    rebuild(i / bs);
  }
  /// a[i] を返す。O(1)
  S get(int i) const { return a[offline_detail::z(i)]; }
  /// op(a[l], …, a[r−1]) を返す。O(√n)
  S prod(int l, int r) const {
    S s = e;
    while (l < r && l % bs) s = op(s, a[offline_detail::z(l++)]);
    while (l + bs <= r) s = op(s, blk[offline_detail::z(l / bs)]), l += bs;
    while (l < r) s = op(s, a[offline_detail::z(l++)]);
    return s;
  }
};

/// Mo 法（区間質問をまとめて処理する）
struct Mo {
  int n = 0;
  std::vector<std::pair<int, int>> qs;
  bool hilbert = false;
  /// 長さ n で作る（hilbert = true で Hilbert 順）
  explicit Mo(int n_, bool hilbert_ = false) : n(n_), hilbert(hilbert_) {}
  /// 質問 [l, r) を追加する。O(1)
  void add(int l, int r) {
    assert(0 <= l && l <= r && r <= n);
    qs.push_back({l, r});
  }
  std::vector<int> order() const {
    const std::size_t q = qs.size();
    std::vector<int> ord(q);
    for (std::size_t i = 0; i < q; i++) ord[i] = static_cast<int>(i);
    if (hilbert) {
      int b = 1;
      while ((1 << b) <= n) b++;
      std::vector<std::uint64_t> key(q);
      for (std::size_t i = 0; i < q; i++)
        key[i] = hilbert_order(static_cast<std::uint64_t>(qs[i].first), static_cast<std::uint64_t>(qs[i].second), b);
      std::sort(ord.begin(), ord.end(), [&](int x, int y) { return key[offline_detail::z(x)] < key[offline_detail::z(y)]; });
      return ord;
    }
    int bs = std::max(1, static_cast<int>(n / std::max(1.0, std::sqrt(static_cast<double>(q)))));
    std::sort(ord.begin(), ord.end(), [&](int x, int y) {
      int bx = qs[offline_detail::z(x)].first / bs, by = qs[offline_detail::z(y)].first / bs;
      if (bx != by) return bx < by;
      return (bx & 1) ? qs[offline_detail::z(x)].second > qs[offline_detail::z(y)].second
                      : qs[offline_detail::z(x)].second < qs[offline_detail::z(y)].second;
    });
    return ord;
  }
  /// 窓を左右別の追加・削除関数で動かし、各質問で out(質問番号) を呼ぶ。O((n + q)√n) 回の移動
  template <typename AL, typename AR, typename EL, typename ER, typename O>
  void run(AL add_left, AR add_right, EL erase_left, ER erase_right, O out) const {
    int l = 0, r = 0;
    for (int qi : order()) {
      auto [ql, qr] = qs[offline_detail::z(qi)];
      while (l > ql) add_left(--l);
      while (r < qr) add_right(r++);
      while (l < ql) erase_left(l++);
      while (r > qr) erase_right(--r);
      out(qi);
    }
  }
  /// 左右の区別が無い追加・削除で run する
  template <typename A, typename E, typename O>
  void run(A add_, E erase_, O out) const {
    run(add_, add_, erase_, erase_, out);
  }
};

/// 更新付き Mo 法
struct MoWithUpdates {
  int n = 0, updates = 0;
  std::vector<std::tuple<int, int, int>> qs;  // l, r, t
  /// 長さ n で作る
  explicit MoWithUpdates(int n_) : n(n_) {}
  /// 質問 [l, r)（それまでの更新 t 個を適用した時点）を追加する。O(1)
  void add_query(int l, int r, int t) {
    assert(0 <= l && l <= r && r <= n && 0 <= t);
    qs.push_back({l, r, t});
    updates = std::max(updates, t);
  }
  /// add・erase・update(k, L, R)・out を呼びながら全質問を処理する。O(n^(5/3)) 回の移動
  template <typename A, typename E, typename U, typename O>
  void run(A add_, E erase_, U update, O out) const {
    const std::size_t q = qs.size();
    if (q == 0) return;
    int bs = std::max(1, static_cast<int>(std::cbrt(static_cast<double>(std::max(n, 1)) * std::max(n, 1) * std::max(updates, 1) / static_cast<double>(q))));
    bs = std::max(bs, 1);
    std::vector<int> ord(q);
    for (std::size_t i = 0; i < q; i++) ord[i] = static_cast<int>(i);
    std::sort(ord.begin(), ord.end(), [&](int x, int y) {
      auto [lx, rx, tx] = qs[offline_detail::z(x)];
      auto [ly, ry, ty] = qs[offline_detail::z(y)];
      if (lx / bs != ly / bs) return lx / bs < ly / bs;
      if (rx / bs != ry / bs) return ((lx / bs) & 1) ? rx / bs > ry / bs : rx / bs < ry / bs;
      return ((rx / bs) & 1) ? tx > ty : tx < ty;
    });
    int l = 0, r = 0, t = 0;
    for (int qi : ord) {
      auto [ql, qr, qt] = qs[offline_detail::z(qi)];
      while (l > ql) add_(--l);
      while (r < qr) add_(r++);
      while (l < ql) erase_(l++);
      while (r > qr) erase_(--r);
      while (t < qt) update(t++, l, r);
      while (t > qt) update(--t, l, r);
      out(qi);
    }
  }
};

/// 削除を使わない rollback Mo 法
struct RollbackMo {
  int n = 0;
  std::vector<std::pair<int, int>> qs;
  /// 長さ n で作る
  explicit RollbackMo(int n_) : n(n_) {}
  /// 質問 [l, r) を追加する。O(1)
  void add(int l, int r) {
    assert(0 <= l && l <= r && r <= n);
    qs.push_back({l, r});
  }
  /// 追加・snapshot・rollback・out を呼びながら全質問を処理する。O((n + q)√n) 回の追加
  template <typename AL, typename AR, typename SN, typename RB, typename O>
  void run(AL add_left, AR add_right, SN snapshot, RB rollback, O out) const {
    const std::size_t q = qs.size();
    int bs = std::max(1, static_cast<int>(n / std::max(1.0, std::sqrt(static_cast<double>(q)))));
    std::vector<std::vector<int>> by((static_cast<std::size_t>(n) / static_cast<std::size_t>(bs)) + 1);
    for (std::size_t i = 0; i < q; i++) by[offline_detail::z(qs[i].first / bs)].push_back(static_cast<int>(i));
    for (std::size_t b = 0; b < by.size(); b++) {
      if (by[b].empty()) continue;
      const int border = std::min(n, static_cast<int>(b + 1) * bs);
      auto& v = by[b];
      std::sort(v.begin(), v.end(), [&](int x, int y) { return qs[offline_detail::z(x)].second < qs[offline_detail::z(y)].second; });
      snapshot();  // 空の状態
      int r = border;
      for (int qi : v) {
        auto [ql, qr] = qs[offline_detail::z(qi)];
        if (qr <= border) {
          snapshot();
          for (int i = ql; i < qr; i++) add_right(i);
          out(qi);
          rollback();
          continue;
        }
        while (r < qr) add_right(r++);
        snapshot();
        for (int i = border - 1; i >= ql; i--) add_left(i);
        out(qi);
        rollback();
      }
      rollback();
    }
  }
};

/// 木上の Mo 法（パス上の頂点集合）
struct TreeMo {
  int n = 0;
  std::vector<int> in, out, euler, depth, par;
  std::vector<std::vector<int>> up;
  std::vector<std::pair<int, int>> qs;
  /// 木 g と根から作る。O(n log n)
  template <typename T>
  explicit TreeMo(const Graph<T>& g, int root = 0) : n(g.size()) {
    in.assign(offline_detail::z(n), 0), out.assign(offline_detail::z(n), 0), depth.assign(offline_detail::z(n), 0), par.assign(offline_detail::z(n), root);
    std::vector<std::pair<int, std::size_t>> st{{root, 0}};
    in[offline_detail::z(root)] = 0;
    euler.push_back(root);
    while (!st.empty()) {
      auto& [v, k] = st.back();
      const auto& adj = g[v];
      if (k < adj.size()) {
        int to = adj[k++].to;
        if (to == par[offline_detail::z(v)] && v != root) continue;
        if (to == root) continue;
        par[offline_detail::z(to)] = v;
        depth[offline_detail::z(to)] = depth[offline_detail::z(v)] + 1;
        in[offline_detail::z(to)] = static_cast<int>(euler.size());
        euler.push_back(to);
        st.push_back({to, 0});
      } else {
        out[offline_detail::z(v)] = static_cast<int>(euler.size());
        euler.push_back(v);
        st.pop_back();
      }
    }
    int lg = 1;
    while ((1 << lg) < n) lg++;
    up.assign(offline_detail::z(lg), par);
    for (int k = 1; k < lg; k++)
      for (int v = 0; v < n; v++) up[offline_detail::z(k)][offline_detail::z(v)] = up[offline_detail::z(k - 1)][offline_detail::z(up[offline_detail::z(k - 1)][offline_detail::z(v)])];
  }
  /// LCA を返す。O(log n)
  int lca(int u, int v) const {
    if (depth[offline_detail::z(u)] < depth[offline_detail::z(v)]) std::swap(u, v);
    int d = depth[offline_detail::z(u)] - depth[offline_detail::z(v)];
    for (int k = 0; d; k++, d >>= 1)
      if (d & 1) u = up[offline_detail::z(k)][offline_detail::z(u)];
    if (u == v) return u;
    for (int k = static_cast<int>(up.size()) - 1; k >= 0; k--)
      if (up[offline_detail::z(k)][offline_detail::z(u)] != up[offline_detail::z(k)][offline_detail::z(v)])
        u = up[offline_detail::z(k)][offline_detail::z(u)], v = up[offline_detail::z(k)][offline_detail::z(v)];
    return par[offline_detail::z(u)];
  }
  /// 頂点対 (u, v) のパスの質問を追加する。O(1)
  void add(int u, int v) { qs.push_back({u, v}); }
  /// toggle(v) で頂点の有無を反転しながら、各質問で out(質問番号) を呼ぶ。O((n + q)√n)
  template <typename Tg, typename O>
  void run(Tg toggle, O out_) const {
    Mo mo(static_cast<int>(euler.size()));
    std::vector<int> extra(qs.size(), -1);
    for (std::size_t i = 0; i < qs.size(); i++) {
      auto [u, v] = qs[i];
      if (in[offline_detail::z(u)] > in[offline_detail::z(v)]) std::swap(u, v);
      int w = lca(u, v);
      if (w == u) {
        mo.add(in[offline_detail::z(u)], in[offline_detail::z(v)] + 1);
      } else {
        mo.add(out[offline_detail::z(u)], in[offline_detail::z(v)] + 1);
        extra[i] = w;
      }
    }
    auto tg = [&](int p) { toggle(euler[offline_detail::z(p)]); };
    mo.run(tg, tg, [&](int qi) {
      int w = extra[offline_detail::z(qi)];
      if (w >= 0) toggle(w);
      out_(qi);
      if (w >= 0) toggle(w);
    });
  }
};

/// 並列二分探索。各質問 i が真になる最小の更新数 k を返す（無ければ t + 1）。apply は O(t log t) 回
template <typename I, typename Ap, typename Ch>
std::vector<int> parallel_binary_search(int q, int t, I init, Ap apply, Ch check) {
  // 答えは [lo, hi] にあり、hi = t + 1 は「真にならない」
  std::vector<int> lo(offline_detail::z(q), 0), hi(offline_detail::z(q), t + 1);
  while (true) {
    std::vector<std::vector<int>> at(offline_detail::z(t + 1));
    bool any = false;
    for (int i = 0; i < q; i++)
      if (lo[offline_detail::z(i)] < hi[offline_detail::z(i)]) {
        int mid = (lo[offline_detail::z(i)] + hi[offline_detail::z(i)]) / 2;  // mid ≤ t
        at[offline_detail::z(mid)].push_back(i);
        any = true;
      }
    if (!any) break;
    init();
    for (int k = 0; k <= t; k++) {
      if (k > 0) apply(k - 1);
      for (int i : at[offline_detail::z(k)]) {
        if (check(i)) hi[offline_detail::z(i)] = k;
        else lo[offline_detail::z(i)] = k + 1;
      }
    }
  }
  return lo;
}

/// [l, m) から [m, r) への寄与を solve(l, m, r) で求める分割統治の順に呼ぶ。O(n log n) 回の範囲
template <typename F>
void cdq(int n, F solve) {
  auto rec = [&](auto&& self, int l, int r) -> void {
    if (r - l <= 1) return;
    int m = (l + r) / 2;
    self(self, l, m);
    solve(l, m, r);
    self(self, m, r);
  };
  rec(rec, 0, n);
}

/// 各点について 3 座標すべてが以下の他の点の個数を返す。O(n log² n)
template <typename T>
std::vector<int> dominance_count_3d(const std::vector<std::array<T, 3>>& pts) {
  const std::size_t n = pts.size();
  std::vector<int> ord(n);
  for (std::size_t i = 0; i < n; i++) ord[i] = static_cast<int>(i);
  std::sort(ord.begin(), ord.end(), [&](int x, int y) { return pts[offline_detail::z(x)] < pts[offline_detail::z(y)]; });
  // 同一点をまとめる
  std::vector<int> grp_of(n);
  std::vector<std::array<T, 3>> u;
  std::vector<int> mult;
  for (std::size_t i = 0; i < n; i++) {
    if (i == 0 || pts[offline_detail::z(ord[i])] != pts[offline_detail::z(ord[i - 1])]) u.push_back(pts[offline_detail::z(ord[i])]), mult.push_back(0);
    mult.back()++;
    grp_of[offline_detail::z(ord[i])] = static_cast<int>(u.size()) - 1;
  }
  const std::size_t m = u.size();
  std::vector<T> cs;
  for (auto& p : u) cs.push_back(p[2]);
  std::sort(cs.begin(), cs.end());
  cs.erase(std::unique(cs.begin(), cs.end()), cs.end());
  std::vector<int> cid(m), res(m, 0), bit(cs.size() + 1, 0), idx(m);
  for (std::size_t i = 0; i < m; i++) cid[i] = static_cast<int>(std::lower_bound(cs.begin(), cs.end(), u[i][2]) - cs.begin()), idx[i] = static_cast<int>(i);
  auto add = [&](int i, int x) {
    for (std::size_t k = offline_detail::z(i) + 1; k < bit.size(); k += k & (~k + 1)) bit[k] += x;
  };
  auto pre = [&](int i) {
    int s = 0;
    for (std::size_t k = offline_detail::z(i) + 1; k > 0; k &= k - 1) s += bit[k];
    return s;
  };
  // u は (a, b, c) の辞書順。区間 [l, r) を b で整列しながら左から右への寄与を数える
  std::vector<int> tmp(m);
  auto rec = [&](auto&& self, int l, int r) -> void {
    if (r - l <= 1) return;
    int mid = (l + r) / 2;
    self(self, l, mid);
    self(self, mid, r);
    // idx[l, mid)、idx[mid, r) はそれぞれ (b, c) 順
    int i = l;
    for (int j = mid; j < r; j++) {
      const auto& pj = u[offline_detail::z(idx[offline_detail::z(j)])];
      while (i < mid && u[offline_detail::z(idx[offline_detail::z(i)])][1] <= pj[1]) add(cid[offline_detail::z(idx[offline_detail::z(i)])], mult[offline_detail::z(idx[offline_detail::z(i)])]), i++;
      res[offline_detail::z(idx[offline_detail::z(j)])] += pre(cid[offline_detail::z(idx[offline_detail::z(j)])]);
    }
    for (int k = l; k < i; k++) add(cid[offline_detail::z(idx[offline_detail::z(k)])], -mult[offline_detail::z(idx[offline_detail::z(k)])]);
    std::merge(idx.begin() + l, idx.begin() + mid, idx.begin() + mid, idx.begin() + r, tmp.begin() + l, [&](int x, int y) {
      const auto& px = u[offline_detail::z(x)];
      const auto& py = u[offline_detail::z(y)];
      return px[1] != py[1] ? px[1] < py[1] : px[2] < py[2];
    });
    std::copy(tmp.begin() + l, tmp.begin() + r, idx.begin() + l);
  };
  rec(rec, 0, static_cast<int>(m));
  std::vector<int> ans(n);
  for (std::size_t i = 0; i < n; i++) {
    int g = grp_of[i];
    ans[i] = res[offline_detail::z(g)] + mult[offline_detail::z(g)] - 1;
  }
  return ans;
}

/// 時間軸 Segment Tree（区間で有効な操作を巻き戻しで処理する）
template <typename Op>
struct TimelineSegTree {
  int t = 0, sz = 1;
  std::vector<std::vector<Op>> nd;
  /// 時刻 [0, t) で作る
  explicit TimelineSegTree(int t_) : t(t_) {
    while (sz < t) sz <<= 1;
    nd.assign(offline_detail::z(2 * sz), {});
  }
  /// 時刻 [l, r) に有効な操作 op を登録する。O(log t)
  void add(int l, int r, const Op& op) {
    assert(0 <= l && l <= r && r <= t);
    for (l += sz, r += sz; l < r; l >>= 1, r >>= 1) {
      if (l & 1) nd[offline_detail::z(l++)].push_back(op);
      if (r & 1) nd[offline_detail::z(--r)].push_back(op);
    }
  }
  /// apply・undo しながら各時刻で leaf(time) を呼ぶ。O(q log t) 回の apply
  template <typename A, typename U, typename L>
  void run(A apply, U undo, L leaf) const {
    auto rec = [&](auto&& self, int k, int nl) -> void {
      if (nl >= t) return;
      for (const auto& op : nd[offline_detail::z(k)]) apply(op);
      if (k >= sz) {
        leaf(k - sz);
      } else {
        int half = (sz >> (31 - __builtin_clz(static_cast<unsigned>(k)))) / 2;
        self(self, 2 * k, nl);
        self(self, 2 * k + 1, nl + half);
      }
      for (std::size_t i = 0; i < nd[offline_detail::z(k)].size(); i++) undo();
    };
    if (t > 0) rec(rec, 1, 0);
  }
};

/// 区間を座標順に開始・終了し、隣り合う座標の間で between を呼ぶ。O(n log n)
template <typename T, typename St, typename En, typename Bt>
void plane_sweep(const std::vector<std::pair<T, T>>& intervals, St on_start, En on_end, Bt between) {
  std::vector<std::tuple<T, int, int>> ev;  // 座標, 0 = 終了 / 1 = 開始, 番号
  for (std::size_t i = 0; i < intervals.size(); i++) {
    if (!(intervals[i].first < intervals[i].second)) continue;
    ev.push_back({intervals[i].first, 1, static_cast<int>(i)});
    ev.push_back({intervals[i].second, 0, static_cast<int>(i)});
  }
  std::sort(ev.begin(), ev.end());
  for (std::size_t i = 0; i < ev.size(); i++) {
    if (i > 0 && std::get<0>(ev[i - 1]) < std::get<0>(ev[i])) between(std::get<0>(ev[i - 1]), std::get<0>(ev[i]));
    if (std::get<1>(ev[i])) on_start(std::get<2>(ev[i]));
    else on_end(std::get<2>(ev[i]));
  }
}

/// 同時に重なる最大個数とその座標を返す。O(n log n)
template <typename T>
std::pair<int, T> max_overlap(const std::vector<std::pair<T, T>>& intervals) {
  int cur = 0;
  std::pair<int, T> best{0, T()};
  plane_sweep(
      intervals, [&](int) { cur++; }, [&](int) { cur--; },
      [&](const T& x1, const T&) {
        if (cur > best.first) best = {cur, x1};
      });
  return best;
}

}  // namespace amentorimaru

// END cpp/include/other/offline.hpp
