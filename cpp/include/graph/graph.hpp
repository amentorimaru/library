#pragma once
// BEGIN https://github.com/amentorimaru/library/blob/main/cpp/include/graph/graph.hpp

// GRAPH-01 辺番号付き隣接リスト / GRAPH-03 逆グラフ / GRAPH-04 反復 DFS と行き帰り順
// GRAPH-05 連結成分 / GRAPH-06 二部判定と奇閉路復元 / GRAPH-07 トポロジカルソート
// 頂点は 0 始まり。n 頂点 m 辺で各処理 O(n + m)（辞書順最小のトポロジカル順は O(n + m log n)）。
//
// - Graph<T = long long> g(n)  g.add_edge(u, v, cost = 1) は有向辺、g.add_undirected_edge(u, v, cost = 1) は
//   両向きの辺を同じ ID で足す。ID は入力順に 0, 1, ...。g[v] は v から出る Edge{from, to, cost, id} の列、
//   g.edges[id] は追加時の辺。g.read(m, directed, weighted, one_indexed = true) は m 本を読む
// - reversed(g)  全辺を逆向きにした有向グラフ（ID を保つ）
// - dfs_order(g, root = -1)  再帰なしの DFS。root から到達できる頂点（-1 なら全頂点を番号順に根として）の
//   pre（行きがけ順）、post（帰りがけ順）、parent（根と未訪問は -1）
// - connected_components(g)  無向グラフの成分数 count と各頂点の成分番号 id（番号の小さい頂点の順に 0, 1, ...）
// - bipartite(g)  無向グラフ。ok なら color[v] は 0/1。そうでなければ odd_cycle に奇閉路の頂点列
//   （隣接する頂点が辺で結ばれ、末尾から先頭へも辺がある）
// - topological_sort(g, lexicographic = false)  有向グラフ。閉路があれば std::nullopt。
//   lexicographic なら辞書順最小の順序

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <functional>
#include <iostream>
#include <optional>
#include <queue>
#include <utility>
#include <vector>

namespace amentorimaru {

/// 辺 {from, to, cost, id}
template <typename T = long long>
struct Edge {
  int from, to;
  T cost;
  int id;
};

/// 辺番号付きの隣接リスト
template <typename T = long long>
struct Graph {
  using cost_type = T;
  /// 隣接リスト（adj[v] は v から出る辺）
  std::vector<std::vector<Edge<T>>> adj;
  /// 追加した順の辺（edges[id]）
  std::vector<Edge<T>> edges;

  /// n 頂点 0 辺で作る。O(n)
  explicit Graph(int n = 0) : adj(static_cast<std::size_t>(n)) { assert(0 <= n); }
  /// 頂点数を返す。O(1)
  int size() const { return static_cast<int>(adj.size()); }
  /// 辺数を返す。O(1)
  int edge_count() const { return static_cast<int>(edges.size()); }
  /// v から出る辺の列を返す。O(1)
  const std::vector<Edge<T>>& operator[](int v) const {
    assert(0 <= v && v < size());
    return adj[static_cast<std::size_t>(v)];
  }

  /// 有向辺 u → v を追加し、辺番号を返す。O(1)
  int add_edge(int u, int v, T cost = 1) {
    assert(0 <= u && u < size() && 0 <= v && v < size());
    int id = edge_count();
    edges.push_back({u, v, cost, id});
    adj[static_cast<std::size_t>(u)].push_back({u, v, cost, id});
    return id;
  }

  /// 無向辺（両向きを同じ番号）を追加し、辺番号を返す。O(1)
  int add_undirected_edge(int u, int v, T cost = 1) {
    assert(0 <= u && u < size() && 0 <= v && v < size());
    int id = edge_count();
    edges.push_back({u, v, cost, id});
    adj[static_cast<std::size_t>(u)].push_back({u, v, cost, id});
    adj[static_cast<std::size_t>(v)].push_back({v, u, cost, id});
    return id;
  }

  /// m 本の辺を読む（有向か、重み付きか、1 始まりか）。O(m)
  void read(int m, bool directed, bool weighted, bool one_indexed = true, std::istream& is = std::cin) {
    for (int i = 0; i < m; i++) {
      int u, v;
      T c = 1;
      is >> u >> v;
      if (weighted) is >> c;
      if (one_indexed) --u, --v;
      if (directed) {
        add_edge(u, v, c);
      } else {
        add_undirected_edge(u, v, c);
      }
    }
  }
};

/// 全辺を逆向きにしたグラフを返す（辺番号は同じ）。O(n + m)
template <typename T>
Graph<T> reversed(const Graph<T>& g) {
  Graph<T> r(g.size());
  r.edges.resize(g.edges.size());
  for (int v = 0; v < g.size(); v++) {
    for (auto& e : g[v]) {
      Edge<T> f{e.to, e.from, e.cost, e.id};
      r.adj[static_cast<std::size_t>(e.to)].push_back(f);
      r.edges[static_cast<std::size_t>(e.id)] = f;
    }
  }
  return r;
}

/// dfs_order の結果（行きがけ順 pre、帰りがけ順 post、親 parent）
struct DfsOrder {
  std::vector<int> pre, post, parent;
};

/// 再帰なしの DFS で行きがけ順・帰りがけ順・親を返す（root = −1 なら全頂点から）。O(n + m)
template <typename T>
DfsOrder dfs_order(const Graph<T>& g, int root = -1) {
  const int n = g.size();
  assert(-1 <= root && root < n);
  DfsOrder res;
  res.parent.assign(static_cast<std::size_t>(n), -1);
  std::vector<char> seen(static_cast<std::size_t>(n), 0);
  std::vector<std::size_t> it(static_cast<std::size_t>(n), 0);
  std::vector<int> st;
  auto run = [&](int r) {
    seen[static_cast<std::size_t>(r)] = 1;
    res.pre.push_back(r);
    st.push_back(r);
    while (!st.empty()) {
      int v = st.back();
      auto& adj = g.adj[static_cast<std::size_t>(v)];
      auto& i = it[static_cast<std::size_t>(v)];
      while (i < adj.size() && seen[static_cast<std::size_t>(adj[i].to)]) ++i;
      if (i == adj.size()) {
        res.post.push_back(v);
        st.pop_back();
        continue;
      }
      int u = adj[i++].to;
      seen[static_cast<std::size_t>(u)] = 1;
      res.parent[static_cast<std::size_t>(u)] = v;
      res.pre.push_back(u);
      st.push_back(u);
    }
  };
  if (root >= 0) {
    run(root);
  } else {
    for (int v = 0; v < n; v++)
      if (!seen[static_cast<std::size_t>(v)]) run(v);
  }
  return res;
}

/// 連結成分の数 count と各頂点の成分番号 id
struct Components {
  int count = 0;
  std::vector<int> id;
};

/// 無向グラフの連結成分を返す。O(n + m)
template <typename T>
Components connected_components(const Graph<T>& g) {
  Components c;
  c.id.assign(static_cast<std::size_t>(g.size()), -1);
  std::vector<int> st;
  for (int s = 0; s < g.size(); s++) {
    if (c.id[static_cast<std::size_t>(s)] >= 0) continue;
    c.id[static_cast<std::size_t>(s)] = c.count;
    st.push_back(s);
    while (!st.empty()) {
      int v = st.back();
      st.pop_back();
      for (auto& e : g[v]) {
        if (c.id[static_cast<std::size_t>(e.to)] < 0) {
          c.id[static_cast<std::size_t>(e.to)] = c.count;
          st.push_back(e.to);
        }
      }
    }
    c.count++;
  }
  return c;
}

/// 二部判定の結果（ok、色 color、奇閉路 odd_cycle）
struct Bipartite {
  bool ok = true;
  std::vector<int> color;
  std::vector<int> odd_cycle;
};

/// 無向グラフを二部判定し、二部でなければ奇閉路を返す。O(n + m)
template <typename T>
Bipartite bipartite(const Graph<T>& g) {
  const std::size_t n = static_cast<std::size_t>(g.size());
  Bipartite b;
  b.color.assign(n, -1);
  std::vector<int> parent(n, -1), depth(n, 0);
  std::queue<int> que;
  for (int s = 0; s < g.size(); s++) {
    if (b.color[static_cast<std::size_t>(s)] >= 0) continue;
    b.color[static_cast<std::size_t>(s)] = 0;
    que.push(s);
    while (!que.empty()) {
      int v = que.front();
      que.pop();
      for (auto& e : g[v]) {
        auto u = static_cast<std::size_t>(e.to);
        if (b.color[u] < 0) {
          b.color[u] = b.color[static_cast<std::size_t>(v)] ^ 1;
          parent[u] = v;
          depth[u] = depth[static_cast<std::size_t>(v)] + 1;
          que.push(e.to);
        } else if (b.color[u] == b.color[static_cast<std::size_t>(v)]) {
          // BFS 木上の v と u の経路に辺 (v, u) を加えると奇閉路
          std::vector<int> left, right;
          int x = v, y = e.to;
          while (depth[static_cast<std::size_t>(x)] > depth[static_cast<std::size_t>(y)])
            left.push_back(x), x = parent[static_cast<std::size_t>(x)];
          while (depth[static_cast<std::size_t>(y)] > depth[static_cast<std::size_t>(x)])
            right.push_back(y), y = parent[static_cast<std::size_t>(y)];
          while (x != y) {
            left.push_back(x), x = parent[static_cast<std::size_t>(x)];
            right.push_back(y), y = parent[static_cast<std::size_t>(y)];
          }
          left.push_back(x);
          left.insert(left.end(), right.rbegin(), right.rend());
          b.ok = false;
          b.color.clear();
          b.odd_cycle = std::move(left);
          return b;
        }
      }
    }
  }
  return b;
}

/// トポロジカル順を返す（閉路なら nullopt、lexicographic で辞書順最小）。O(n + m)（辞書順は O(n + m log n)）
template <typename T>
std::optional<std::vector<int>> topological_sort(const Graph<T>& g, bool lexicographic = false) {
  const std::size_t n = static_cast<std::size_t>(g.size());
  std::vector<int> indeg(n, 0), order;
  order.reserve(n);
  for (auto& e : g.edges) indeg[static_cast<std::size_t>(e.to)]++;
  auto relax = [&](int v, auto&& push) {
    for (auto& e : g[v])
      if (--indeg[static_cast<std::size_t>(e.to)] == 0) push(e.to);
  };
  if (lexicographic) {
    std::priority_queue<int, std::vector<int>, std::greater<int>> pq;
    for (int v = 0; v < g.size(); v++)
      if (indeg[static_cast<std::size_t>(v)] == 0) pq.push(v);
    while (!pq.empty()) {
      int v = pq.top();
      pq.pop();
      order.push_back(v);
      relax(v, [&](int u) { pq.push(u); });
    }
  } else {
    for (int v = 0; v < g.size(); v++)
      if (indeg[static_cast<std::size_t>(v)] == 0) order.push_back(v);
    for (std::size_t i = 0; i < order.size(); i++) relax(order[i], [&](int u) { order.push_back(u); });
  }
  if (order.size() != n) return std::nullopt;
  return order;
}

}  // namespace amentorimaru
// END cpp/include/graph/graph.hpp
