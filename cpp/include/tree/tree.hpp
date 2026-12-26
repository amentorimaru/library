#pragma once
// BEGIN https://github.com/amentorimaru/library/blob/main/cpp/include/tree/tree.hpp

// TREE-01 根付き木と部分木サイズ / TREE-02 木の直径と中心 / TREE-03 Euler Tour / TREE-04 ダブリング LCA
// TREE-06 k 個上の祖先 / TREE-07・TREE-08 パスの辺長和とパス上の k 番目 / TREE-09 パス復元
//
// RootedTree<T> t(g, root = 0)  g は add_undirected_edge で作った n 頂点 n-1 辺の連結な木（assert）。
//   parent（根は -1）、parent_edge（辺 ID、根は -1）、depth（辺数）、dist（根からの費用和）、children、
//   size（部分木の頂点数）、order（行きがけ順。親が子より先）、in[v]・out[v]（order 上で v の部分木は
//   [in[v], out[v])）。構築 O(n log n)
//   lca(u, v)、kth_ancestor(v, k)（無ければ -1）、length(u, v)（辺数）、distance(u, v)（費用和）、
//   jump(u, v, k)（u から v へのパスで u から k 辺進んだ頂点、k が長さを超えれば -1）は O(log n)
//   path(u, v)  u から v への頂点列。O(n log n + パス長) の後 O(パス長)
// diameter(g)  辺の費用が非負の木。length（直径）、path（端点 u から v への頂点列）、
//   centers（直径上で両端までの遠い方の距離が最小の頂点すべて。辺長がすべて正なら 1 個か 2 個）。O(n)
// 型の既定: RootedTree・Diameter の重み型を省略すると long long（Graph から作るときは Graph の型を推論）。

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <vector>

#include "../graph/graph.hpp"

namespace amentorimaru {

/// 根付き木（親・深さ・部分木サイズ・Euler Tour・ダブリング LCA）
template <typename T = long long>
struct RootedTree {
  int n = 0, root = 0, LOG = 1;
  /// 親 parent・親への辺 parent_edge・深さ depth・部分木の大きさ size・行きがけ順 order・部分木の区間 [in, out)
  std::vector<int> parent, parent_edge, depth, size, order, in, out;
  /// 根からの費用和
  std::vector<T> dist;
  /// 子の列
  std::vector<std::vector<int>> children;
  std::vector<std::vector<int>> up;  // up[k][v] は 2^k 個上（無ければ -1）

  /// 無向辺で作った木 g を root で根付ける。O(n log n)
  explicit RootedTree(const Graph<T>& g, int root_ = 0) : n(g.size()), root(root_) {
    assert(n >= 1 && 0 <= root && root < n);
    const std::size_t N = static_cast<std::size_t>(n);
    parent.assign(N, -1);
    parent_edge.assign(N, -1);
    depth.assign(N, 0);
    size.assign(N, 1);
    in.assign(N, 0);
    out.assign(N, 0);
    dist.assign(N, T(0));
    children.assign(N, {});
    std::vector<int> st = {root};
    std::vector<char> seen(N, 0);
    seen[static_cast<std::size_t>(root)] = 1;
    while (!st.empty()) {
      int v = st.back();
      st.pop_back();
      in[static_cast<std::size_t>(v)] = static_cast<int>(order.size());
      order.push_back(v);
      auto& adj = g[v];
      for (std::size_t i = adj.size(); i-- > 0;) {  // 隣接リストの順に訪れる
        const auto& e = adj[i];
        if (e.id == parent_edge[static_cast<std::size_t>(v)]) continue;
        auto u = static_cast<std::size_t>(e.to);
        assert(!seen[u]);  // 閉路・多重辺なし
        seen[u] = 1;
        parent[u] = v;
        parent_edge[u] = e.id;
        depth[u] = depth[static_cast<std::size_t>(v)] + 1;
        dist[u] = dist[static_cast<std::size_t>(v)] + e.cost;
        st.push_back(e.to);
      }
    }
    assert(static_cast<int>(order.size()) == n);  // 連結
    for (std::size_t i = order.size(); i-- > 1;) {
      int v = order[i];
      size[static_cast<std::size_t>(parent[static_cast<std::size_t>(v)])] += size[static_cast<std::size_t>(v)];
    }
    for (int v : order) {
      out[static_cast<std::size_t>(v)] = in[static_cast<std::size_t>(v)] + size[static_cast<std::size_t>(v)];
      if (parent[static_cast<std::size_t>(v)] >= 0) children[static_cast<std::size_t>(parent[static_cast<std::size_t>(v)])].push_back(v);
    }
    while ((1 << LOG) < n) LOG++;
    up.assign(static_cast<std::size_t>(LOG), parent);
    for (std::size_t k = 1; k < up.size(); k++) {
      for (std::size_t v = 0; v < N; v++) {
        int m = up[k - 1][v];
        up[k][v] = m < 0 ? -1 : up[k - 1][static_cast<std::size_t>(m)];
      }
    }
  }

  /// v の k 個上の祖先を返す（無ければ −1）。O(log n)
  int kth_ancestor(int v, int k) const {
    assert(0 <= v && v < n && 0 <= k);
    if (k > depth[static_cast<std::size_t>(v)]) return -1;
    for (int i = 0; k; i++, k >>= 1)
      if (k & 1) v = up[static_cast<std::size_t>(i)][static_cast<std::size_t>(v)];
    return v;
  }

  /// LCA を返す。O(log n)
  int lca(int u, int v) const {
    assert(0 <= u && u < n && 0 <= v && v < n);
    if (depth[static_cast<std::size_t>(u)] < depth[static_cast<std::size_t>(v)]) std::swap(u, v);
    u = kth_ancestor(u, depth[static_cast<std::size_t>(u)] - depth[static_cast<std::size_t>(v)]);
    if (u == v) return u;
    for (std::size_t k = up.size(); k-- > 0;) {
      if (up[k][static_cast<std::size_t>(u)] != up[k][static_cast<std::size_t>(v)]) {
        u = up[k][static_cast<std::size_t>(u)];
        v = up[k][static_cast<std::size_t>(v)];
      }
    }
    return parent[static_cast<std::size_t>(u)];
  }

  /// u, v 間の辺数を返す。O(log n)
  int length(int u, int v) const {
    return depth[static_cast<std::size_t>(u)] + depth[static_cast<std::size_t>(v)] -
           2 * depth[static_cast<std::size_t>(lca(u, v))];
  }

  /// u, v 間の費用和を返す。O(log n)
  T distance(int u, int v) const {
    return dist[static_cast<std::size_t>(u)] + dist[static_cast<std::size_t>(v)] -
           2 * dist[static_cast<std::size_t>(lca(u, v))];
  }

  /// u から v へ k 辺進んだ頂点を返す（超えれば −1）。O(log n)
  int jump(int u, int v, int k) const {
    assert(0 <= k);
    int w = lca(u, v);
    int du = depth[static_cast<std::size_t>(u)] - depth[static_cast<std::size_t>(w)];
    int dv = depth[static_cast<std::size_t>(v)] - depth[static_cast<std::size_t>(w)];
    if (k > du + dv) return -1;
    if (k <= du) return kth_ancestor(u, k);
    return kth_ancestor(v, du + dv - k);
  }

  /// u から v への頂点列を返す。O(log n + パス長)
  std::vector<int> path(int u, int v) const {
    int w = lca(u, v);
    std::vector<int> a, b;
    for (int x = u; x != w; x = parent[static_cast<std::size_t>(x)]) a.push_back(x);
    a.push_back(w);
    for (int x = v; x != w; x = parent[static_cast<std::size_t>(x)]) b.push_back(x);
    a.insert(a.end(), b.rbegin(), b.rend());
    return a;
  }
};

/// 木の直径の結果（長さ length、端点間の頂点列 path、中心 centers）
template <typename T = long long>
struct Diameter {
  T length = 0;
  std::vector<int> path;
  std::vector<int> centers;
};

/// 非負費用の木の直径と中心を返す。O(n)
template <typename T>
Diameter<T> diameter(const Graph<T>& g) {
  assert(g.size() >= 1);
  auto farthest = [&](int s, std::vector<T>& dist, std::vector<int>& par) {
    const std::size_t N = static_cast<std::size_t>(g.size());
    dist.assign(N, T(0));
    par.assign(N, -1);
    std::vector<int> st = {s};
    std::vector<char> seen(N, 0);
    seen[static_cast<std::size_t>(s)] = 1;
    int best = s;
    while (!st.empty()) {
      int v = st.back();
      st.pop_back();
      if (dist[static_cast<std::size_t>(best)] < dist[static_cast<std::size_t>(v)]) best = v;
      for (auto& e : g[v]) {
        assert(e.cost >= 0);
        auto u = static_cast<std::size_t>(e.to);
        if (seen[u]) continue;
        seen[u] = 1;
        dist[u] = dist[static_cast<std::size_t>(v)] + e.cost;
        par[u] = v;
        st.push_back(e.to);
      }
    }
    return best;
  };
  std::vector<T> dist;
  std::vector<int> par;
  int a = farthest(0, dist, par);
  int b = farthest(a, dist, par);
  Diameter<T> res;
  res.length = dist[static_cast<std::size_t>(b)];
  for (int v = b; v != -1; v = par[static_cast<std::size_t>(v)]) res.path.push_back(v);
  std::reverse(res.path.begin(), res.path.end());  // a から b
  // 直径上で max(d(a,x), L - d(a,x)) が最小の頂点
  T best = res.length;
  for (int v : res.path) {
    T dv = dist[static_cast<std::size_t>(v)];
    T e = std::max(dv, res.length - dv);
    if (e < best) {
      best = e;
      res.centers = {v};
    } else if (e == best) {
      res.centers.push_back(v);
    }
  }
  return res;
}

}  // namespace amentorimaru
// END cpp/include/tree/tree.hpp
