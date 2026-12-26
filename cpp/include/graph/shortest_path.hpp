#pragma once
// BEGIN https://github.com/amentorimaru/library/blob/main/cpp/include/graph/shortest_path.hpp

// PATH-01 BFS / PATH-02 多始点 BFS / PATH-03 0-1 BFS / PATH-04 Dijkstra / PATH-05 経路と辺列の復元
// PATH-06 Bellman-Ford と負閉路の影響範囲 / PATH-07 Floyd-Warshall
//
// - bfs(g, sources)、zero_one_bfs(g, sources)、dijkstra(g, sources)  sources は頂点 1 個か vector。
//   ShortestPath<T> を返す。dist[v] は最寄りの始点からの距離で、未到達は -1。
//   prev_vertex[v]・prev_edge[v] は最短路木での直前の頂点と辺 ID（始点と未到達は -1）。
//   path(t) は始点から t への頂点列と辺 ID 列、未到達なら std::nullopt（PATH-05）。
//   bfs は辺数、zero_one_bfs は費用 0/1（assert）、dijkstra は非負の費用（assert）。
//   計算量 O(n + m)、O(n + m)、O((n + m) log m)
// - bellman_ford(g, s)  負の費用を許す。BellmanFord<T> の state[v] は UNREACHABLE / FINITE / NEG_INF
//   （s から v への途中に負閉路があり下限なし）。dist は FINITE のときだけ有効。O(nm + n)
// - floyd_warshall(d)  d[i][j] は辺の費用（無ければ infinity<T>()、d[i][i] は 0 以下）。その場で全点対最短距離に
//   書き換え、負閉路があれば真を返す（そのとき d の値は下限の目安にならない）。O(n³)、空間 n²
// 型の既定: ShortestPath・BellmanFord の型を省略すると long long。

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <deque>
#include <functional>
#include <optional>
#include <queue>
#include <utility>
#include <vector>

#include "../base/base.hpp"
#include "graph.hpp"

namespace amentorimaru {

/// 経路（頂点列 vertices と辺番号の列 edges）
struct Path {
  std::vector<int> vertices, edges;
};

/// 単一始点最短路の結果
template <typename T = long long>
struct ShortestPath {
  /// 最寄りの始点からの距離（未到達は −1）
  std::vector<T> dist;
  /// 最短路木での直前の頂点と辺番号（始点と未到達は −1）
  std::vector<int> prev_vertex, prev_edge;

  explicit ShortestPath(int n = 0)
      : dist(static_cast<std::size_t>(n), T(-1)),
        prev_vertex(static_cast<std::size_t>(n), -1),
        prev_edge(static_cast<std::size_t>(n), -1) {}
  /// v に到達したか。O(1)
  bool reachable(int v) const { return dist[static_cast<std::size_t>(v)] != T(-1); }
  /// 始点から t への経路を返す（未到達なら nullopt）。O(経路長)
  std::optional<Path> path(int t) const {
    assert(0 <= t && t < static_cast<int>(dist.size()));
    if (!reachable(t)) return std::nullopt;
    Path p;
    for (int v = t; v != -1; v = prev_vertex[static_cast<std::size_t>(v)]) {
      p.vertices.push_back(v);
      if (prev_edge[static_cast<std::size_t>(v)] != -1) p.edges.push_back(prev_edge[static_cast<std::size_t>(v)]);
    }
    std::reverse(p.vertices.begin(), p.vertices.end());
    std::reverse(p.edges.begin(), p.edges.end());
    return p;
  }
};

namespace detail {
inline std::vector<int> as_sources(int s) { return {s}; }
inline std::vector<int> as_sources(const std::vector<int>& s) { return s; }
}  // namespace detail

/// 辺数で測る最短路（BFS、始点は 1 個か vector）。O(n + m)
template <typename T, typename S>
ShortestPath<T> bfs(const Graph<T>& g, const S& sources) {
  ShortestPath<T> r(g.size());
  std::vector<int> que;
  for (int s : detail::as_sources(sources)) {
    assert(0 <= s && s < g.size());
    if (r.dist[static_cast<std::size_t>(s)] != T(-1)) continue;
    r.dist[static_cast<std::size_t>(s)] = 0;
    que.push_back(s);
  }
  for (std::size_t i = 0; i < que.size(); i++) {
    int v = que[i];
    for (auto& e : g[v]) {
      auto u = static_cast<std::size_t>(e.to);
      if (r.dist[u] != T(-1)) continue;
      r.dist[u] = r.dist[static_cast<std::size_t>(v)] + 1;
      r.prev_vertex[u] = v;
      r.prev_edge[u] = e.id;
      que.push_back(e.to);
    }
  }
  return r;
}

/// 費用 0 / 1 の最短路（0-1 BFS）。O(n + m)
template <typename T, typename S>
ShortestPath<T> zero_one_bfs(const Graph<T>& g, const S& sources) {
  ShortestPath<T> r(g.size());
  std::deque<int> dq;
  for (int s : detail::as_sources(sources)) {
    assert(0 <= s && s < g.size());
    r.dist[static_cast<std::size_t>(s)] = 0;
    dq.push_back(s);
  }
  std::vector<char> done(static_cast<std::size_t>(g.size()), 0);
  while (!dq.empty()) {
    int v = dq.front();
    dq.pop_front();
    if (done[static_cast<std::size_t>(v)]) continue;
    done[static_cast<std::size_t>(v)] = 1;
    for (auto& e : g[v]) {
      assert(e.cost == 0 || e.cost == 1);
      auto u = static_cast<std::size_t>(e.to);
      T nd = r.dist[static_cast<std::size_t>(v)] + e.cost;
      if (r.dist[u] == T(-1) || nd < r.dist[u]) {
        r.dist[u] = nd;
        r.prev_vertex[u] = v;
        r.prev_edge[u] = e.id;
        if (e.cost == 0) {
          dq.push_front(e.to);
        } else {
          dq.push_back(e.to);
        }
      }
    }
  }
  return r;
}

/// 非負費用の最短路（Dijkstra）。O((n + m) log m)
template <typename T, typename S>
ShortestPath<T> dijkstra(const Graph<T>& g, const S& sources) {
  ShortestPath<T> r(g.size());
  using P = std::pair<T, int>;
  std::priority_queue<P, std::vector<P>, std::greater<P>> pq;
  for (int s : detail::as_sources(sources)) {
    assert(0 <= s && s < g.size());
    r.dist[static_cast<std::size_t>(s)] = 0;
    pq.emplace(T(0), s);
  }
  while (!pq.empty()) {
    auto [d, v] = pq.top();
    pq.pop();
    if (d != r.dist[static_cast<std::size_t>(v)]) continue;
    for (auto& e : g[v]) {
      assert(e.cost >= 0);
      auto u = static_cast<std::size_t>(e.to);
      T nd = d + e.cost;
      if (r.dist[u] == T(-1) || nd < r.dist[u]) {
        r.dist[u] = nd;
        r.prev_vertex[u] = v;
        r.prev_edge[u] = e.id;
        pq.emplace(nd, e.to);
      }
    }
  }
  return r;
}

/// Bellman-Ford の結果（dist と、状態 UNREACHABLE / FINITE / NEG_INF）
template <typename T = long long>
struct BellmanFord {
  enum State { UNREACHABLE = 0, FINITE = 1, NEG_INF = 2 };
  std::vector<T> dist;
  std::vector<int> state;
};

/// 負の費用を許す単一始点最短路（負閉路の影響は NEG_INF）。O(nm)
template <typename T>
BellmanFord<T> bellman_ford(const Graph<T>& g, int s) {
  const std::size_t n = static_cast<std::size_t>(g.size());
  assert(0 <= s && s < g.size());
  BellmanFord<T> r;
  r.dist.assign(n, T(0));
  r.state.assign(n, BellmanFord<T>::UNREACHABLE);
  r.state[static_cast<std::size_t>(s)] = BellmanFord<T>::FINITE;
  for (std::size_t it = 0; it + 1 < n; it++) {
    bool updated = false;
    for (auto& e : g.edges) {
      auto a = static_cast<std::size_t>(e.from), b = static_cast<std::size_t>(e.to);
      if (r.state[a] == BellmanFord<T>::UNREACHABLE) continue;
      if (r.state[b] == BellmanFord<T>::UNREACHABLE || r.dist[a] + e.cost < r.dist[b]) {
        r.dist[b] = r.dist[a] + e.cost;
        r.state[b] = BellmanFord<T>::FINITE;
        updated = true;
      }
    }
    if (!updated) return r;
  }
  // まだ緩和できる辺の終点から先は下限なし。n 回伝播すれば十分
  for (std::size_t it = 0; it < n; it++) {
    bool updated = false;
    for (auto& e : g.edges) {
      auto a = static_cast<std::size_t>(e.from), b = static_cast<std::size_t>(e.to);
      if (r.state[a] == BellmanFord<T>::UNREACHABLE || r.state[b] == BellmanFord<T>::NEG_INF) continue;
      if (r.state[a] == BellmanFord<T>::NEG_INF || r.dist[a] + e.cost < r.dist[b]) {
        r.state[b] = BellmanFord<T>::NEG_INF;
        updated = true;
      }
    }
    if (!updated) break;
  }
  return r;
}

/// 隣接行列 d をその場で全点対最短距離にし、負閉路があれば true。O(n³)
template <typename T>
bool floyd_warshall(std::vector<std::vector<T>>& d) {
  const std::size_t n = d.size();
  const T INF = infinity<T>();
  for (std::size_t k = 0; k < n; k++) {
    for (std::size_t i = 0; i < n; i++) {
      if (d[i][k] == INF) continue;
      for (std::size_t j = 0; j < n; j++) {
        if (d[k][j] == INF) continue;
        T nd = d[i][k] + d[k][j];
        if (nd < d[i][j]) d[i][j] = nd;
      }
    }
  }
  for (std::size_t i = 0; i < n; i++)
    if (d[i][i] < 0) return true;
  return false;
}

}  // namespace amentorimaru
// END cpp/include/graph/shortest_path.hpp
