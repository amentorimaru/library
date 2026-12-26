#pragma once
// BEGIN https://github.com/amentorimaru/library/blob/main/cpp/include/tree/hld.hpp

// ADV-01 Heavy-Light Decomposition / ADV-02 向き付きパス集約 / ADV-03 補助木（Virtual Tree）
//
// - HLD h(g, root = 0)  g は add_undirected_edge で作った木。in[v] は重い子を先にした行きがけ順の位置、
//   out[v] は部分木の終端（部分木は [in[v], out[v])）、head[v] は v を含む重い道の先頭、order[i] は位置 i の頂点、
//   parent・depth・size。構築 O(n)
//   lca(u, v)、distance(u, v)（辺数）、la(v, k)（k 個上、無ければ -1）、jump(u, v, k)（u から v へ k 辺進んだ頂点、
//   無ければ -1）は O(log n)
//   path(u, v, edge = false)  u から v への道を位置の区間 {l, r, reversed} の列で返す（u 側から順）。
//   reversed なら道の向きは位置の降順（r-1 → l）。edge なら頂点の代わりに辺（子側の頂点の位置で表す）を並べ、
//   LCA の位置は含めない。区間は O(log n) 個
//   subtree(v) = {in[v], out[v]}
// - path_fold(h, u, v, e, op, fwd, rev, edge = false)  道順の積 op(…op(op(e, x_u), …), x_v)。
//   fwd(l, r) は位置の昇順の積、rev(l, r) は降順の積（非可換モノイド用に 2 本の Segment Tree を持つ想定）。O(log n × 区間積)
// - virtual_tree(h, vs)  vs（重複可）と、そのうち 2 点の LCA をすべて含む最小の集合を in 順に vertices に、
//   parent[i] は vertices 内の親の添字（根は -1）、weight[i] は元の木での親との距離（辺数）。O(k log k + k log n)

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <utility>
#include <vector>

#include "../graph/graph.hpp"

namespace amentorimaru {

/// 重軽分解（Heavy-Light Decomposition）
struct HLD {
  /// パスを表す位置の区間 [l, r)（reversed なら道順は位置の降順）
  struct Segment {
    int l, r;
    bool reversed;
  };
  int n = 0;
  /// 親 parent・深さ depth・部分木の大きさ size・重い道の先頭 head・位置 in・部分木の終端 out・位置 i の頂点 order
  std::vector<int> parent, depth, size, heavy, head, in, out, order;

  /// 無向辺で作った木 g を root で分解する。O(n)
  template <typename T>
  explicit HLD(const Graph<T>& g, int root = 0) : n(g.size()) {
    assert(n >= 1 && 0 <= root && root < n);
    const std::size_t N = static_cast<std::size_t>(n);
    parent.assign(N, -1);
    depth.assign(N, 0);
    size.assign(N, 1);
    heavy.assign(N, -1);
    head.assign(N, root);
    in.assign(N, 0);
    out.assign(N, 0);
    std::vector<int> bfs{root}, pe(N, -1);
    for (std::size_t i = 0; i < bfs.size(); i++) {
      const int v = bfs[i];
      for (auto& e : g[v]) {
        if (e.id == pe[static_cast<std::size_t>(v)]) continue;
        const std::size_t u = static_cast<std::size_t>(e.to);
        parent[u] = v;
        pe[u] = e.id;
        depth[u] = depth[static_cast<std::size_t>(v)] + 1;
        bfs.push_back(e.to);
      }
    }
    assert(bfs.size() == N);  // 連結で閉路なし
    for (std::size_t i = N; i-- > 1;) {
      const std::size_t v = static_cast<std::size_t>(bfs[i]), p = static_cast<std::size_t>(parent[v]);
      size[p] += size[v];
    }
    for (std::size_t i = N; i-- > 1;) {
      const std::size_t v = static_cast<std::size_t>(bfs[i]), p = static_cast<std::size_t>(parent[v]);
      if (heavy[p] < 0 || size[static_cast<std::size_t>(heavy[p])] < size[v]) heavy[p] = static_cast<int>(v);
    }
    // 重い子を最後に積んで先に取り出す DFS
    order.reserve(N);
    std::vector<int> st{root};
    while (!st.empty()) {
      const int v = st.back();
      st.pop_back();
      const std::size_t vi = static_cast<std::size_t>(v);
      in[vi] = static_cast<int>(order.size());
      order.push_back(v);
      for (auto& e : g[v]) {
        if (e.to == parent[vi] && e.id == pe[vi]) continue;
        if (e.to == heavy[vi]) continue;
        head[static_cast<std::size_t>(e.to)] = e.to;
        st.push_back(e.to);
      }
      if (heavy[vi] >= 0) {
        head[static_cast<std::size_t>(heavy[vi])] = head[vi];
        st.push_back(heavy[vi]);
      }
    }
    for (std::size_t v = 0; v < N; v++) out[v] = in[v] + size[v];
  }

  /// LCA を返す。O(log n)
  int lca(int u, int v) const {
    while (head[static_cast<std::size_t>(u)] != head[static_cast<std::size_t>(v)]) {
      if (in[static_cast<std::size_t>(head[static_cast<std::size_t>(u)])] > in[static_cast<std::size_t>(head[static_cast<std::size_t>(v)])]) {
        u = parent[static_cast<std::size_t>(head[static_cast<std::size_t>(u)])];
      } else {
        v = parent[static_cast<std::size_t>(head[static_cast<std::size_t>(v)])];
      }
    }
    return in[static_cast<std::size_t>(u)] < in[static_cast<std::size_t>(v)] ? u : v;
  }
  /// u, v 間の辺数を返す。O(log n)
  int distance(int u, int v) const {
    return depth[static_cast<std::size_t>(u)] + depth[static_cast<std::size_t>(v)] - 2 * depth[static_cast<std::size_t>(lca(u, v))];
  }
  /// v の k 個上の祖先を返す（無ければ −1）。O(log n)
  int la(int v, int k) const {
    assert(k >= 0);
    if (k > depth[static_cast<std::size_t>(v)]) return -1;
    while (true) {
      const int h = head[static_cast<std::size_t>(v)];
      const int d = in[static_cast<std::size_t>(v)] - in[static_cast<std::size_t>(h)];
      if (k <= d) return order[static_cast<std::size_t>(in[static_cast<std::size_t>(v)] - k)];
      k -= d + 1;
      v = parent[static_cast<std::size_t>(h)];
    }
  }
  /// u から v へ k 辺進んだ頂点を返す（無ければ −1）。O(log n)
  int jump(int u, int v, int k) const {
    const int w = lca(u, v);
    const int du = depth[static_cast<std::size_t>(u)] - depth[static_cast<std::size_t>(w)];
    const int dv = depth[static_cast<std::size_t>(v)] - depth[static_cast<std::size_t>(w)];
    if (k < 0 || k > du + dv) return -1;
    return k <= du ? la(u, k) : la(v, du + dv - k);
  }
  /// v の部分木の位置の区間 {in, out} を返す。O(1)
  std::pair<int, int> subtree(int v) const { return {in[static_cast<std::size_t>(v)], out[static_cast<std::size_t>(v)]}; }

  /// u から v への道を位置の区間の列で返す（edge なら辺で、LCA を除く）。O(log n)
  std::vector<Segment> path(int u, int v, bool edge = false) const {
    std::vector<Segment> up, down;
    while (head[static_cast<std::size_t>(u)] != head[static_cast<std::size_t>(v)]) {
      const int hu = head[static_cast<std::size_t>(u)], hv = head[static_cast<std::size_t>(v)];
      if (in[static_cast<std::size_t>(hu)] > in[static_cast<std::size_t>(hv)]) {
        up.push_back({in[static_cast<std::size_t>(hu)], in[static_cast<std::size_t>(u)] + 1, true});
        u = parent[static_cast<std::size_t>(hu)];
      } else {
        down.push_back({in[static_cast<std::size_t>(hv)], in[static_cast<std::size_t>(v)] + 1, false});
        v = parent[static_cast<std::size_t>(hv)];
      }
    }
    const int a = in[static_cast<std::size_t>(u)], b = in[static_cast<std::size_t>(v)];
    if (a >= b) {
      if (a + 1 > b + (edge ? 1 : 0)) up.push_back({b + (edge ? 1 : 0), a + 1, true});
    } else {
      if (b + 1 > a + (edge ? 1 : 0)) down.push_back({a + (edge ? 1 : 0), b + 1, false});
    }
    up.insert(up.end(), down.rbegin(), down.rend());
    return up;
  }
};

/// u から v への道順の積を返す（fwd・rev は位置の昇順・降順の区間積）。O(log n × 区間積)
template <typename S, typename Op, typename Fwd, typename Rev>
S path_fold(const HLD& h, int u, int v, S e, Op op, Fwd fwd, Rev rev, bool edge = false) {
  S acc = e;
  for (auto& s : h.path(u, v, edge)) acc = op(acc, s.reversed ? rev(s.l, s.r) : fwd(s.l, s.r));
  return acc;
}

/// 補助木（頂点 vertices、親の添字 parent、親との辺数 weight）
struct VirtualTree {
  std::vector<int> vertices, parent, weight;
};

/// 頂点集合 vs の補助木（Virtual Tree）を返す。O(k log k + k log n)
inline VirtualTree virtual_tree(const HLD& h, std::vector<int> vs) {
  auto by_in = [&](int a, int b) { return h.in[static_cast<std::size_t>(a)] < h.in[static_cast<std::size_t>(b)]; };
  std::sort(vs.begin(), vs.end(), by_in);
  vs.erase(std::unique(vs.begin(), vs.end()), vs.end());
  const std::size_t k = vs.size();
  for (std::size_t i = 0; i + 1 < k; i++) vs.push_back(h.lca(vs[i], vs[i + 1]));
  std::sort(vs.begin(), vs.end(), by_in);
  vs.erase(std::unique(vs.begin(), vs.end()), vs.end());
  VirtualTree r;
  r.vertices = vs;
  r.parent.assign(vs.size(), -1);
  r.weight.assign(vs.size(), 0);
  std::vector<std::size_t> st;
  for (std::size_t i = 0; i < vs.size(); i++) {
    const int v = vs[i];
    while (!st.empty() && h.out[static_cast<std::size_t>(vs[st.back()])] <= h.in[static_cast<std::size_t>(v)]) st.pop_back();
    if (!st.empty()) {
      r.parent[i] = static_cast<int>(st.back());
      r.weight[i] = h.depth[static_cast<std::size_t>(v)] - h.depth[static_cast<std::size_t>(vs[st.back()])];
    }
    st.push_back(i);
  }
  return r;
}

}  // namespace amentorimaru
// END cpp/include/tree/hld.hpp
