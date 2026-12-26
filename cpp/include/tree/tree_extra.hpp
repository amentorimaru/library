#pragma once
// BEGIN https://github.com/amentorimaru/library/blob/main/cpp/include/tree/tree_extra.hpp

// TREE-05 RMQ による LCA / TREE-10 部分木・パスの差分加算 / TREE-11 全方位木 DP / TREE-12 重心
// TREE-13 木の同型判定 / TREE-14 Cartesian Tree
// 木は add_undirected_edge で作った連結な n 頂点 n-1 辺の Graph（RootedTree と同じ）。
//
// - LcaRmq<T> l(t)  RootedTree t の行きがけ順から作る（t への参照を保持する）。l.lca(u, v) は O(1)。構築 O(n log n)
//   （u != v で in[u] < in[v] なら、order[in[u]+1 .. in[v]] の最浅の頂点の親が LCA）
// - TreeImos<T, X> im(t)  （t への参照を保持する）subtree_add(v, x)（v の部分木の全頂点）、path_add(u, v, x)（パス上の全頂点）、
//   path_edge_add(u, v, x)（パス上の全辺）を記録し、vertex_values() で各頂点の値、edge_values() で辺 ID ごとの値。
//   記録 O(1)（パスは LCA の O(log n)）、集計 O(n)
// - rerooting(g, e, merge, put_edge, put_vertex)  全方位木 DP。部分木の値 S について
//     dp(c 方向の部分木) = put_vertex(merge(e, put_edge(dp(子), 辺), …), c)
//   put_edge(x, edge) の edge は親側 from・子側 to の向き（Edge の id・cost は元の辺）。merge は結合的・可換。
//   返り値 res[v] は v を根としたときの値。各関数 O(1) なら O(n)
// - centroids(g)  除くと各成分の頂点数が n/2 以下になる頂点（1 個か 2 個、昇順）。O(n)
// - TreeIsomorphism d  共有の辞書で根付き部分木の形を番号付けする。d.ids(t) は RootedTree t の各頂点の形番号
//   （同じ番号 ⇔ 根付き部分木が同型）。d.count() は辞書の大きさ。O(n log n)
//   tree_isomorphic(g1, g2) は根なし木の同型判定（重心を根にして比較）。O(n log n)
// - cartesian_tree(a, cmp = std::less)  最小（cmp で先）を根とし、中間順が元の列になる木。
//   同値は左が祖先。{root, parent（根は -1）, left, right（無ければ -1）}。O(n)
// 型の既定: LcaRmq の重み型を省略すると long long。

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <functional>
#include <map>
#include <utility>
#include <vector>

#include "../data_structure/segtree.hpp"
#include "../graph/graph.hpp"
#include "tree.hpp"

namespace amentorimaru {

/// RootedTree から作る O(1) LCA（Sparse Table）
template <typename T = long long>
struct LcaRmq {
  struct Op {
    std::pair<int, int> operator()(const std::pair<int, int>& a, const std::pair<int, int>& b) const { return std::min(a, b); }
  };
  const RootedTree<T>* t;
  SparseTable<std::pair<int, int>, Op> st;  // {depth, vertex}

  static std::vector<std::pair<int, int>> make(const RootedTree<T>& tr) {
    std::vector<std::pair<int, int>> v(tr.order.size());
    for (std::size_t i = 0; i < v.size(); i++) v[i] = {tr.depth[static_cast<std::size_t>(tr.order[i])], tr.order[i]};
    return v;
  }
  /// RootedTree tr から作る（tr への参照を保持）。O(n log n)
  explicit LcaRmq(const RootedTree<T>& tr) : t(&tr), st(make(tr), Op{}) {}
  /// LCA を返す。O(1)
  int lca(int u, int v) const {
    if (u == v) return u;
    int a = t->in[static_cast<std::size_t>(u)], b = t->in[static_cast<std::size_t>(v)];
    if (a > b) std::swap(a, b);
    return t->parent[static_cast<std::size_t>(st.prod(a + 1, b + 1).second)];
  }
};

/// 木の部分木・パスへの差分加算をまとめて反映する
template <typename T, typename X = long long>
struct TreeImos {
  const RootedTree<T>* t;
  std::vector<X> sub, up, edge_up;  // sub は行きがけ順の差分、up・edge_up は頂点の差分（葉から集める）

  /// RootedTree tr から作る（tr への参照を保持）。O(n)
  explicit TreeImos(const RootedTree<T>& tr)
      : t(&tr), sub(static_cast<std::size_t>(tr.n) + 1, X{}), up(static_cast<std::size_t>(tr.n), X{}),
        edge_up(static_cast<std::size_t>(tr.n), X{}) {}
  /// v の部分木の全頂点に x を加える。O(1)
  void subtree_add(int v, X x) {
    sub[static_cast<std::size_t>(t->in[static_cast<std::size_t>(v)])] += x;
    sub[static_cast<std::size_t>(t->out[static_cast<std::size_t>(v)])] -= x;
  }
  /// u–v パス上の全頂点に x を加える。O(log n)
  void path_add(int u, int v, X x) {
    const int w = t->lca(u, v), p = t->parent[static_cast<std::size_t>(w)];
    up[static_cast<std::size_t>(u)] += x;
    up[static_cast<std::size_t>(v)] += x;
    up[static_cast<std::size_t>(w)] -= x;
    if (p >= 0) up[static_cast<std::size_t>(p)] -= x;
  }
  /// u–v パス上の全辺に x を加える。O(log n)
  void path_edge_add(int u, int v, X x) {
    const int w = t->lca(u, v);
    edge_up[static_cast<std::size_t>(u)] += x;
    edge_up[static_cast<std::size_t>(v)] += x;
    edge_up[static_cast<std::size_t>(w)] -= x;
    edge_up[static_cast<std::size_t>(w)] -= x;
  }
  /// 各頂点の値を返す。O(n)
  std::vector<X> vertex_values() const {
    const std::size_t n = static_cast<std::size_t>(t->n);
    std::vector<X> res(n), acc = up;
    for (std::size_t i = n; i-- > 1;) {
      const std::size_t v = static_cast<std::size_t>(t->order[i]);
      acc[static_cast<std::size_t>(t->parent[v])] += acc[v];
    }
    X run{};
    for (std::size_t i = 0; i < n; i++) {
      run += sub[i];
      const std::size_t v = static_cast<std::size_t>(t->order[i]);
      res[v] = run + acc[v];
    }
    return res;
  }
  /// 辺番号ごとの値を返す。O(n)
  std::vector<X> edge_values() const {
    const std::size_t n = static_cast<std::size_t>(t->n);
    std::vector<X> acc = edge_up, res(n > 0 ? n - 1 : 0, X{});
    for (std::size_t i = n; i-- > 1;) {
      const std::size_t v = static_cast<std::size_t>(t->order[i]);
      acc[static_cast<std::size_t>(t->parent[v])] += acc[v];
      res[static_cast<std::size_t>(t->parent_edge[v])] = acc[v];
    }
    return res;
  }
};

/// 全方位木 DP で各頂点を根としたときの値を返す。O(n)
template <typename T, typename S, typename Merge, typename PutEdge, typename PutVertex>
std::vector<S> rerooting(const Graph<T>& g, S e, Merge merge, PutEdge put_edge, PutVertex put_vertex) {
  const int n = g.size();
  assert(n >= 1);
  RootedTree<T> t(g, 0);
  const std::size_t N = static_cast<std::size_t>(n);
  std::vector<S> down(N, e), upv(N, e), res(N, e);  // upv[v] は v から親方向を見た部分木の値（親を根とする側）
  // 親側の辺を逆向きにしたもの
  auto rev = [&](int v) {
    const auto& ed = g.edges[static_cast<std::size_t>(t.parent_edge[static_cast<std::size_t>(v)])];
    Edge<T> r{v, t.parent[static_cast<std::size_t>(v)], ed.cost, ed.id};
    return r;
  };
  auto fwd = [&](int v) {
    const auto& ed = g.edges[static_cast<std::size_t>(t.parent_edge[static_cast<std::size_t>(v)])];
    Edge<T> r{t.parent[static_cast<std::size_t>(v)], v, ed.cost, ed.id};
    return r;
  };
  for (std::size_t i = N; i-- > 0;) {
    const int v = t.order[i];
    S acc = e;
    for (int c : t.children[static_cast<std::size_t>(v)]) acc = merge(acc, put_edge(down[static_cast<std::size_t>(c)], fwd(c)));
    down[static_cast<std::size_t>(v)] = put_vertex(acc, v);
  }
  for (int v : t.order) {
    const auto& ch = t.children[static_cast<std::size_t>(v)];
    const std::size_t k = ch.size();
    std::vector<S> items(k + 1, e);  // items[0] は親側、残りは子
    if (t.parent[static_cast<std::size_t>(v)] >= 0) items[0] = put_edge(upv[static_cast<std::size_t>(v)], rev(v));
    for (std::size_t i = 0; i < k; i++) items[i + 1] = put_edge(down[static_cast<std::size_t>(ch[i])], fwd(ch[i]));
    std::vector<S> suf(k + 2, e);
    for (std::size_t i = k + 1; i-- > 0;) suf[i] = merge(items[i], suf[i + 1]);
    res[static_cast<std::size_t>(v)] = put_vertex(suf[0], v);
    S pre = items[0];
    for (std::size_t i = 0; i < k; i++) {
      upv[static_cast<std::size_t>(ch[i])] = put_vertex(merge(pre, suf[i + 2]), v);
      pre = merge(pre, items[i + 1]);
    }
  }
  return res;
}

/// 木の重心（1 個か 2 個、昇順）を返す。O(n)
template <typename T>
std::vector<int> centroids(const Graph<T>& g) {
  RootedTree<T> t(g, 0);
  const int n = t.n;
  std::vector<int> res;
  for (int v = 0; v < n; v++) {
    int mx = n - t.size[static_cast<std::size_t>(v)];
    for (int c : t.children[static_cast<std::size_t>(v)]) mx = std::max(mx, t.size[static_cast<std::size_t>(c)]);
    if (2 * mx <= n) res.push_back(v);
  }
  return res;
}

/// 根付き部分木の形を共有の辞書で番号付けする（同じ番号 ⇔ 同型）
struct TreeIsomorphism {
  std::map<std::vector<int>, int> dict;

  /// 辞書の大きさ（形の種類数）を返す。O(1)
  int count() const { return static_cast<int>(dict.size()); }
  /// RootedTree t の各頂点の部分木の形番号を返す。O(n log n)
  template <typename T>
  std::vector<int> ids(const RootedTree<T>& t) {
    std::vector<int> id(static_cast<std::size_t>(t.n));
    for (std::size_t i = t.order.size(); i-- > 0;) {
      const int v = t.order[i];
      std::vector<int> key;
      for (int c : t.children[static_cast<std::size_t>(v)]) key.push_back(id[static_cast<std::size_t>(c)]);
      std::sort(key.begin(), key.end());
      auto it = dict.find(key);
      if (it == dict.end()) it = dict.emplace(std::move(key), count()).first;
      id[static_cast<std::size_t>(v)] = it->second;
    }
    return id;
  }
};

/// 根なし木どうしが同型か。O(n log n)
template <typename T>
bool tree_isomorphic(const Graph<T>& a, const Graph<T>& b) {
  if (a.size() != b.size()) return false;
  auto ca = centroids(a), cb = centroids(b);
  if (ca.size() != cb.size()) return false;
  TreeIsomorphism d;
  const int ra = d.ids(RootedTree<T>(a, ca[0]))[static_cast<std::size_t>(ca[0])];
  for (int c : cb) {
    if (d.ids(RootedTree<T>(b, c))[static_cast<std::size_t>(c)] == ra) return true;
  }
  return false;
}

/// Cartesian Tree（根 root、親 parent、左右の子 left・right）
struct CartesianTree {
  int root = -1;
  std::vector<int> parent, left, right;
};

/// 列 a の Cartesian Tree（最小を根、同値は左が祖先）を返す。O(n)
template <typename V, typename Cmp = std::less<V>>
CartesianTree cartesian_tree(const std::vector<V>& a, Cmp cmp = Cmp{}) {
  const std::size_t n = a.size();
  CartesianTree r;
  r.parent.assign(n, -1);
  r.left.assign(n, -1);
  r.right.assign(n, -1);
  std::vector<int> st;
  for (std::size_t i = 0; i < n; i++) {
    int last = -1;
    while (!st.empty() && cmp(a[i], a[static_cast<std::size_t>(st.back())])) {
      last = st.back();
      st.pop_back();
    }
    if (last >= 0) {
      r.left[i] = last;
      r.parent[static_cast<std::size_t>(last)] = static_cast<int>(i);
    }
    if (!st.empty()) {
      r.right[static_cast<std::size_t>(st.back())] = static_cast<int>(i);
      r.parent[i] = st.back();
    }
    st.push_back(static_cast<int>(i));
  }
  if (!st.empty()) r.root = st[0];
  return r;
}

}  // namespace amentorimaru
// END cpp/include/tree/tree_extra.hpp
