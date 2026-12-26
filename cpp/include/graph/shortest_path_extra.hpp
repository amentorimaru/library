#pragma once
// BEGIN https://github.com/amentorimaru/library/blob/main/cpp/include/graph/shortest_path_extra.hpp

// PATH-08 DAG 最短路・最長路 / PATH-09 Dial 法 / PATH-10 Radix Heap / PATH-11 Johnson 法
// PATH-12 A* 探索 / PATH-13 K 番目の最短歩道 / PATH-14 最短閉路
//
// - dag_path(g, sources, longest = false)  DAG（assert）。負の費用も可。DagPath<T> の reached[v] が到達可否、
//   dist[v] は到達時のみ有効な最短（longest なら最長）距離、prev_edge[v] は直前の辺 ID（始点・未到達は -1）。O(n + m)
// - dial(g, sources, max_cost)  費用は 0..max_cost の整数（assert）。ShortestPath<T>（未到達 -1）。
//   バケットを max_cost + 1 個の環で持ち O(n + m + n·max_cost)
// - RadixHeap<V> h  キーは 64 bit 符号なし整数で、push するキーは直前に pop したキー以上（assert）。
//   push(key, val)、pop() で {最小キー, 値}、top_key()、size()、empty()。償却 O(64)
// - johnson(g)  負の費用を許す全点対最短距離。負閉路があれば std::nullopt。
//   d[s][t] は未到達なら infinity<T>()。O(nm log m)
// - astar(n, s, is_goal, neighbors, h)  暗黙グラフ（頂点 0..n-1）。neighbors(v, push) は push(u, cost)（cost >= 0）を呼ぶ。
//   h(v) は整合的な下界（h(goal) = 0、h(v) <= cost + h(u)）。最初に取り出したゴールまでの距離、無ければ -1。
//   astar(g, s, t, h) は Graph 版。最悪 O((n + m) log m)
// - k_shortest_walks(g, s, t, k)  非負費用。頂点の重複を許す s→t 歩道の短い順に最大 k 個の長さ
//   （s == t なら長さ 0 の歩道も含む）。各頂点を k 回まで展開し O(n + km log(km + 2))
// - shortest_cycle(g)  非負費用の有向グラフの最小閉路長（自己ループを含む）、無ければ std::nullopt。
//   shortest_cycle_undirected(g) は無向（add_undirected_edge）版で、同じ辺を往復しない最小閉路。
//   どちらも全始点 Dijkstra で O(n (n + m) log m)
// 型の既定: DagPath の型を省略すると long long。

#include <algorithm>
#include <array>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <limits>
#include <optional>
#include <queue>
#include <utility>
#include <vector>

#include "../base/base.hpp"
#include "graph.hpp"
#include "shortest_path.hpp"

namespace amentorimaru {

/// DAG 上の最短路・最長路の結果（dist、到達 reached、直前の辺 prev_edge）
template <typename T = long long>
struct DagPath {
  std::vector<T> dist;
  std::vector<char> reached;
  std::vector<int> prev_edge;
};

/// DAG 上の最短路（longest なら最長路）。負の費用も可。O(n + m)
template <typename T, typename S>
DagPath<T> dag_path(const Graph<T>& g, const S& sources, bool longest = false) {
  auto order = topological_sort(g);
  assert(order);
  const std::size_t n = static_cast<std::size_t>(g.size());
  DagPath<T> r{std::vector<T>(n, T{}), std::vector<char>(n, 0), std::vector<int>(n, -1)};
  for (int s : detail::as_sources(sources)) r.reached[static_cast<std::size_t>(s)] = 1;
  for (int v : *order) {
    const std::size_t vi = static_cast<std::size_t>(v);
    if (!r.reached[vi]) continue;
    for (auto& e : g[v]) {
      const std::size_t u = static_cast<std::size_t>(e.to);
      const T nd = r.dist[vi] + e.cost;
      if (!r.reached[u] || (longest ? r.dist[u] < nd : nd < r.dist[u])) {
        r.reached[u] = 1;
        r.dist[u] = nd;
        r.prev_edge[u] = e.id;
      }
    }
  }
  return r;
}

/// 費用が 0..max_cost の整数の最短路（Dial 法）。O(n + m + n max_cost)
template <typename T, typename S>
ShortestPath<T> dial(const Graph<T>& g, const S& sources, int max_cost) {
  assert(max_cost >= 0);
  const std::size_t B = static_cast<std::size_t>(max_cost) + 1;
  ShortestPath<T> r(g.size());
  std::vector<std::vector<int>> bucket(B);
  std::size_t pending = 0;
  for (int s : detail::as_sources(sources)) {
    r.dist[static_cast<std::size_t>(s)] = 0;
    bucket[0].push_back(s);
    pending++;
  }
  for (T d = 0; pending > 0; d++) {
    auto& bk = bucket[static_cast<std::size_t>(d) % B];
    while (!bk.empty()) {  // 費用 0 の辺で同じバケットに追加されることがある
      const int v = bk.back();
      bk.pop_back();
      pending--;
      if (r.dist[static_cast<std::size_t>(v)] != d) continue;
      for (auto& e : g[v]) {
        assert(0 <= e.cost && e.cost <= max_cost);
        const std::size_t u = static_cast<std::size_t>(e.to);
        const T nd = d + e.cost;
        if (r.dist[u] == T(-1) || nd < r.dist[u]) {
          r.dist[u] = nd;
          r.prev_vertex[u] = v;
          r.prev_edge[u] = e.id;
          bucket[static_cast<std::size_t>(nd) % B].push_back(e.to);
          pending++;
        }
      }
    }
  }
  return r;
}

/// 単調な優先度付きキュー（Radix Heap、キーは直前に pop したキー以上）
template <typename V>
struct RadixHeap {
  std::array<std::vector<std::pair<std::uint64_t, V>>, 65> b;
  std::uint64_t last = 0;
  std::size_t sz = 0;

  static int bucket(std::uint64_t x) { return x == 0 ? 0 : 64 - __builtin_clzll(x); }
  /// 要素数を返す。O(1)
  std::size_t size() const { return sz; }
  /// 空か。O(1)
  bool empty() const { return sz == 0; }
  /// キー key で val を追加する。O(1)
  void push(std::uint64_t key, V val) {
    assert(key >= last);
    sz++;
    b[static_cast<std::size_t>(bucket(key ^ last))].emplace_back(key, std::move(val));
  }
  void pull() {
    if (!b[0].empty()) return;
    std::size_t i = 1;
    while (b[i].empty()) i++;
    std::uint64_t mn = std::numeric_limits<std::uint64_t>::max();
    for (auto& p : b[i]) mn = std::min(mn, p.first);
    last = mn;
    for (auto& p : b[i]) b[static_cast<std::size_t>(bucket(p.first ^ last))].push_back(std::move(p));
    b[i].clear();
  }
  /// 最小キーを返す。償却 O(64)
  std::uint64_t top_key() {
    assert(sz > 0);
    pull();
    return last;
  }
  /// 最小キーの {キー, 値} を取り出す。償却 O(64)
  std::pair<std::uint64_t, V> pop() {
    assert(sz > 0);
    pull();
    sz--;
    auto res = std::move(b[0].back());
    b[0].pop_back();
    return res;
  }
};

namespace detail {
// 非負費用（ポテンシャルで補正済み）の Dijkstra。距離は補正後の値、未到達は infinity
template <typename T, typename Cost>
std::vector<T> dijkstra_dense(const Graph<T>& g, int s, Cost cost) {
  const std::size_t n = static_cast<std::size_t>(g.size());
  std::vector<T> d(n, infinity<T>());
  using P = std::pair<T, int>;
  std::priority_queue<P, std::vector<P>, std::greater<P>> pq;
  d[static_cast<std::size_t>(s)] = 0;
  pq.push({0, s});
  while (!pq.empty()) {
    auto [dv, v] = pq.top();
    pq.pop();
    if (dv != d[static_cast<std::size_t>(v)]) continue;
    for (auto& e : g[v]) {
      const T nd = dv + cost(e);
      if (nd < d[static_cast<std::size_t>(e.to)]) {
        d[static_cast<std::size_t>(e.to)] = nd;
        pq.push({nd, e.to});
      }
    }
  }
  return d;
}
}  // namespace detail

/// 負の費用を許す全点対最短距離（負閉路なら nullopt、未到達は infinity）。O(nm log m)
template <typename T>
std::optional<std::vector<std::vector<T>>> johnson(const Graph<T>& g) {
  const int n = g.size();
  const std::size_t un = static_cast<std::size_t>(n);
  std::vector<T> h(un, 0);  // 全頂点に費用 0 の仮想始点を置いた Bellman-Ford
  for (int it = 0;; it++) {
    bool upd = false;
    for (auto& e : g.edges) {
      const T nd = h[static_cast<std::size_t>(e.from)] + e.cost;
      if (nd < h[static_cast<std::size_t>(e.to)]) {
        h[static_cast<std::size_t>(e.to)] = nd;
        upd = true;
      }
    }
    if (!upd) break;
    if (it >= n) return std::nullopt;
  }
  std::vector<std::vector<T>> res(un);
  for (int s = 0; s < n; s++) {
    auto d = detail::dijkstra_dense(
        g, s, [&](const Edge<T>& e) { return e.cost + h[static_cast<std::size_t>(e.from)] - h[static_cast<std::size_t>(e.to)]; });
    for (std::size_t t = 0; t < un; t++) {
      if (d[t] != infinity<T>()) d[t] = d[t] - h[static_cast<std::size_t>(s)] + h[t];
    }
    res[static_cast<std::size_t>(s)] = std::move(d);
  }
  return res;
}

/// 暗黙グラフの A* 探索で最初に見つかるゴールまでの距離を返す（無ければ −1）。最悪 O((n + m) log m)
template <typename T = long long, typename Goal, typename Nb, typename H>
T astar(int n, int s, Goal is_goal, Nb neighbors, H h) {
  const std::size_t un = static_cast<std::size_t>(n);
  std::vector<T> dist(un, T(-1));
  std::vector<char> closed(un, 0);
  using P = std::pair<T, int>;  // {g + h, 頂点}
  std::priority_queue<P, std::vector<P>, std::greater<P>> pq;
  dist[static_cast<std::size_t>(s)] = 0;
  pq.push({static_cast<T>(h(s)), s});
  while (!pq.empty()) {
    const int v = pq.top().second;
    pq.pop();
    const std::size_t vi = static_cast<std::size_t>(v);
    if (closed[vi]) continue;
    closed[vi] = 1;
    if (is_goal(v)) return dist[vi];
    neighbors(v, [&](int u, T c) {
      assert(c >= 0);
      const std::size_t ui = static_cast<std::size_t>(u);
      const T nd = dist[vi] + c;
      if (!closed[ui] && (dist[ui] == T(-1) || nd < dist[ui])) {
        dist[ui] = nd;
        pq.push({nd + static_cast<T>(h(u)), u});
      }
    });
  }
  return T(-1);
}

/// Graph 上で s から t への A* 探索の距離を返す（無ければ −1）。最悪 O((n + m) log m)
template <typename T, typename H>
T astar(const Graph<T>& g, int s, int t, H h) {
  return astar<T>(
      g.size(), s, [t](int v) { return v == t; },
      [&](int v, auto&& push) {
        for (auto& e : g[v]) push(e.to, e.cost);
      },
      h);
}

/// s から t への歩道の長さを短い順に最大 k 個返す。O(n + km log(km))
template <typename T>
std::vector<T> k_shortest_walks(const Graph<T>& g, int s, int t, int k) {
  assert(k >= 0);
  std::vector<int> cnt(static_cast<std::size_t>(g.size()), 0);
  std::vector<T> res;
  using P = std::pair<T, int>;
  std::priority_queue<P, std::vector<P>, std::greater<P>> pq;
  if (k == 0) return res;
  pq.push({0, s});
  while (!pq.empty()) {
    auto [d, v] = pq.top();
    pq.pop();
    auto& c = cnt[static_cast<std::size_t>(v)];
    if (c >= k) continue;
    c++;
    if (v == t) {
      res.push_back(d);
      if (static_cast<int>(res.size()) == k) break;
    }
    for (auto& e : g[v]) {
      assert(e.cost >= 0);
      if (cnt[static_cast<std::size_t>(e.to)] < k) pq.push({d + e.cost, e.to});
    }
  }
  return res;
}

/// 有向グラフの最小閉路長を返す（無ければ nullopt）。O(n (n + m) log m)
template <typename T>
std::optional<T> shortest_cycle(const Graph<T>& g) {
  std::optional<T> best;
  for (int s = 0; s < g.size(); s++) {
    auto d = detail::dijkstra_dense(g, s, [](const Edge<T>& e) {
      assert(e.cost >= 0);
      return e.cost;
    });
    for (auto& e : g.edges) {
      if (e.to != s || d[static_cast<std::size_t>(e.from)] == infinity<T>()) continue;
      const T c = d[static_cast<std::size_t>(e.from)] + e.cost;
      if (!best || c < *best) best = c;
    }
  }
  return best;
}

/// 無向グラフの最小閉路長を返す（無ければ nullopt）。O(n (n + m) log m)
template <typename T>
std::optional<T> shortest_cycle_undirected(const Graph<T>& g) {
  // 始点 s の最短路木で、木に含まれない辺 (u, v) を足した d[u] + c + d[v] の最小。
  // u, v の最短路が s の同じ子に入る場合の値は真の閉路長以上で、真の最短閉路は必ずどこかの始点で正確に数えられる
  std::optional<T> best;
  const std::size_t n = static_cast<std::size_t>(g.size());
  for (int s = 0; s < g.size(); s++) {
    std::vector<T> d(n, infinity<T>());
    std::vector<int> pe(n, -1);
    using P = std::pair<T, int>;
    std::priority_queue<P, std::vector<P>, std::greater<P>> pq;
    d[static_cast<std::size_t>(s)] = 0;
    pq.push({0, s});
    while (!pq.empty()) {
      auto [dv, v] = pq.top();
      pq.pop();
      if (dv != d[static_cast<std::size_t>(v)]) continue;
      for (auto& e : g[v]) {
        assert(e.cost >= 0);
        const T nd = dv + e.cost;
        if (nd < d[static_cast<std::size_t>(e.to)]) {
          d[static_cast<std::size_t>(e.to)] = nd;
          pe[static_cast<std::size_t>(e.to)] = e.id;
          pq.push({nd, e.to});
        }
      }
    }
    for (auto& e : g.edges) {
      const std::size_t u = static_cast<std::size_t>(e.from), v = static_cast<std::size_t>(e.to);
      if (d[u] == infinity<T>() || d[v] == infinity<T>()) continue;
      if (pe[u] == e.id || pe[v] == e.id) continue;
      const T c = d[u] + e.cost + d[v];
      if (!best || c < *best) best = c;
    }
  }
  return best;
}

}  // namespace amentorimaru
// END cpp/include/graph/shortest_path_extra.hpp
