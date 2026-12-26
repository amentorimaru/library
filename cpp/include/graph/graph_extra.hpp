#pragma once
// BEGIN https://github.com/amentorimaru/library/blob/main/cpp/include/graph/graph_extra.hpp

// GRAPH-02 CSR / GRAPH-09 有向閉路復元 / GRAPH-10 無向閉路復元 / GRAPH-11 Euler 路
// GRAPH-12 DAG 到達可能性の一括判定 / GRAPH-13 区間辺グラフ / GRAPH-14 補グラフの連結成分
// （GRAPH-08 辞書順最小トポロジカル順は graph.hpp の topological_sort(g, true)）
//
// - CSR<E> c(n, edges)  edges は {始点, 値} の列。c.start[v]..c.start[v+1] が v の範囲、c[v] で range-for。
//   同じ始点の辺は入力順。O(n + m)
// - directed_cycle(g)  有向閉路の辺 ID 列（e0.to == e1.from …、末尾の to が先頭の from）。無ければ std::nullopt。O(n + m)
// - undirected_cycle(g)  add_undirected_edge で作った無向グラフの閉路の辺 ID 列（自己ループ・多重辺も閉路）。
//   列の順に辿れる（各辺は g.edges の向きとは限らない）。無ければ std::nullopt。O(n + m)
// - euler_path(g, directed, start = -1)  全辺を 1 度ずつ通る路（閉路でもよい）を Path{vertices, edges} で返す。
//   vertices は m + 1 個で edges[i] は vertices[i] と vertices[i+1] を結ぶ。start >= 0 ならそこから始める。
//   辺が無ければ edges は空で vertices は {start}（start < 0 なら {0}、n = 0 なら空）。
//   存在しなければ std::nullopt。無向は add_undirected_edge で作ったグラフ。O(n + m)
// - dag_reachability(g, queries)  DAG（assert）で queries[i] = {s, t} について s から t へ行けるか。
//   64 個ずつ bit 並列。O((n + m) ⌈q / 64⌉ + q)
// - RangeEdgeGraph<T> h(n)  頂点 0..n-1 に区間辺を張る。add_edge(u, v, c)、add_range_edge(l1, r1, l2, r2, c) は
//   [l1, r1) の各点から [l2, r2) の各点へ費用 c（中継点 1 個と O(log n) 本の辺）。h.g は補助頂点込みの Graph で、
//   頂点 0..n-1 が元の点。dijkstra(h.g, s) の dist の先頭 n 個がそのまま答え。構築 O(n)、区間辺 1 本 O(log n)
// - complement_components(g)  無向グラフ g の補グラフの連結成分 {count, id}（id は番号の小さい頂点の順）。
//   未訪問頂点の連結リストを使い O(n + m)

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <utility>
#include <vector>

#include "graph.hpp"
#include "shortest_path.hpp"

namespace amentorimaru {

/// CSR 形式の隣接リスト
template <typename E>
struct CSR {
  std::vector<int> start;
  std::vector<E> elist;

  struct Range {
    const E* b;
    const E* e;
    const E* begin() const { return b; }
    const E* end() const { return e; }
    std::size_t size() const { return static_cast<std::size_t>(e - b); }
  };

  /// {始点, 値} の列から作る（同じ始点は入力順）。O(n + m)
  CSR(int n, const std::vector<std::pair<int, E>>& edges) : start(static_cast<std::size_t>(n) + 1, 0) {
    for (auto& [v, x] : edges) {
      assert(0 <= v && v < n);
      start[static_cast<std::size_t>(v) + 1]++;
    }
    for (std::size_t i = 0; i < static_cast<std::size_t>(n); i++) start[i + 1] += start[i];
    std::vector<int> pos(start.begin(), start.end() - 1);
    elist.resize(edges.size());
    for (auto& [v, x] : edges) elist[static_cast<std::size_t>(pos[static_cast<std::size_t>(v)]++)] = x;
  }
  /// 頂点数を返す。O(1)
  int size() const { return static_cast<int>(start.size()) - 1; }
  /// v の要素の範囲（range-for 可）を返す。O(1)
  Range operator[](int v) const {
    return Range{elist.data() + start[static_cast<std::size_t>(v)], elist.data() + start[static_cast<std::size_t>(v) + 1]};
  }
};

/// 有向閉路の辺番号の列を返す（無ければ nullopt）。O(n + m)
template <typename T>
std::optional<std::vector<int>> directed_cycle(const Graph<T>& g) {
  const std::size_t n = static_cast<std::size_t>(g.size());
  std::vector<char> color(n, 0);  // 0 未訪問 1 探索中 2 完了
  std::vector<int> par_edge(n, -1);
  std::vector<std::size_t> it(n, 0);
  for (std::size_t r = 0; r < n; r++) {
    if (color[r]) continue;
    std::vector<int> st{static_cast<int>(r)};
    color[r] = 1;
    while (!st.empty()) {
      const std::size_t v = static_cast<std::size_t>(st.back());
      if (it[v] == g.adj[v].size()) {
        color[v] = 2;
        st.pop_back();
        continue;
      }
      const auto& e = g.adj[v][it[v]++];
      const std::size_t u = static_cast<std::size_t>(e.to);
      if (color[u] == 0) {
        color[u] = 1;
        par_edge[u] = e.id;
        st.push_back(e.to);
      } else if (color[u] == 1) {
        std::vector<int> res{e.id};
        for (std::size_t w = v; w != u; w = static_cast<std::size_t>(g.edges[static_cast<std::size_t>(par_edge[w])].from)) {
          res.push_back(par_edge[w]);
        }
        std::reverse(res.begin(), res.end());
        return res;
      }
    }
  }
  return std::nullopt;
}

/// 無向グラフの閉路の辺番号の列を返す（無ければ nullopt）。O(n + m)
template <typename T>
std::optional<std::vector<int>> undirected_cycle(const Graph<T>& g) {
  const std::size_t n = static_cast<std::size_t>(g.size());
  std::vector<char> color(n, 0);
  std::vector<int> par_edge(n, -1), par(n, -1);
  std::vector<std::size_t> it(n, 0);
  for (std::size_t r = 0; r < n; r++) {
    if (color[r]) continue;
    std::vector<int> st{static_cast<int>(r)};
    color[r] = 1;
    while (!st.empty()) {
      const std::size_t v = static_cast<std::size_t>(st.back());
      if (it[v] == g.adj[v].size()) {
        color[v] = 2;
        st.pop_back();
        continue;
      }
      const auto& e = g.adj[v][it[v]++];
      if (e.id == par_edge[v]) continue;
      const std::size_t u = static_cast<std::size_t>(e.to);
      if (color[u] == 0) {
        color[u] = 1;
        par_edge[u] = e.id;
        par[u] = static_cast<int>(v);
        st.push_back(e.to);
      } else if (color[u] == 1) {
        // u は v の祖先（または v 自身）。u → … → v の木辺のあと v → u
        std::vector<int> res;
        for (std::size_t w = v; w != u; w = static_cast<std::size_t>(par[w])) res.push_back(par_edge[w]);
        std::reverse(res.begin(), res.end());
        res.push_back(e.id);
        return res;
      }
    }
  }
  return std::nullopt;
}

/// 全辺を 1 度ずつ通る路（Euler 路）を返す（無ければ nullopt）。O(n + m)
template <typename T>
std::optional<Path> euler_path(const Graph<T>& g, bool directed, int start = -1) {
  const int n = g.size();
  const std::size_t m = g.edges.size();
  assert(-1 <= start && start < n);
  if (m == 0) {
    Path p;
    if (n > 0) p.vertices.push_back(std::max(start, 0));
    return p;
  }
  std::vector<int> deg(static_cast<std::size_t>(n), 0);  // 有向は 出 - 入、無向は次数
  for (auto& e : g.edges) {
    if (directed) {
      deg[static_cast<std::size_t>(e.from)]++;
      deg[static_cast<std::size_t>(e.to)]--;
    } else {
      deg[static_cast<std::size_t>(e.from)]++;
      deg[static_cast<std::size_t>(e.to)]++;
    }
  }
  int s = -1, odd = 0;
  for (int v = 0; v < n; v++) {
    const int d = deg[static_cast<std::size_t>(v)];
    if (directed) {
      if (d == 1) {
        if (s >= 0) return std::nullopt;
        s = v;
      } else if (d != 0 && d != -1) {
        return std::nullopt;
      }
      if (d != 0) odd++;
    } else if (d % 2 == 1) {
      odd++;
      if (s < 0) s = v;
    }
  }
  if (odd > 2) return std::nullopt;
  if (s < 0) s = g.edges[0].from;  // 閉路になる場合
  if (start >= 0) {
    if (odd > 0) {
      if (directed ? start != s : deg[static_cast<std::size_t>(start)] % 2 == 0) return std::nullopt;
    } else if (g.adj[static_cast<std::size_t>(start)].empty()) {
      return std::nullopt;
    }
    s = start;
  }
  std::vector<char> used(m, 0);
  std::vector<std::size_t> it(static_cast<std::size_t>(n), 0);
  std::vector<std::pair<int, int>> st{{s, -1}};  // {頂点, そこへ来た辺}
  Path res;
  while (!st.empty()) {
    const std::size_t v = static_cast<std::size_t>(st.back().first);
    auto& i = it[v];
    while (i < g.adj[v].size() && used[static_cast<std::size_t>(g.adj[v][i].id)]) i++;
    if (i == g.adj[v].size()) {
      res.vertices.push_back(st.back().first);
      if (st.back().second >= 0) res.edges.push_back(st.back().second);
      st.pop_back();
    } else {
      const auto& e = g.adj[v][i];
      used[static_cast<std::size_t>(e.id)] = 1;
      st.push_back({e.to, e.id});
    }
  }
  if (res.edges.size() != m) return std::nullopt;
  std::reverse(res.vertices.begin(), res.vertices.end());
  std::reverse(res.edges.begin(), res.edges.end());
  return res;
}

/// DAG で各質問 {s, t} について s から t へ行けるかを返す。O((n + m) ⌈q / 64⌉)
template <typename T>
std::vector<bool> dag_reachability(const Graph<T>& g, const std::vector<std::pair<int, int>>& queries) {
  auto order = topological_sort(g);
  assert(order);
  const std::size_t n = static_cast<std::size_t>(g.size());
  std::vector<bool> res(queries.size());
  std::vector<std::uint64_t> bits(n);
  for (std::size_t base = 0; base < queries.size(); base += 64) {
    std::fill(bits.begin(), bits.end(), 0);
    const std::size_t end = std::min(queries.size(), base + 64);
    for (std::size_t i = base; i < end; i++) bits[static_cast<std::size_t>(queries[i].first)] |= std::uint64_t{1} << (i - base);
    for (int v : *order) {
      const auto b = bits[static_cast<std::size_t>(v)];
      if (!b) continue;
      for (auto& e : g[v]) bits[static_cast<std::size_t>(e.to)] |= b;
    }
    for (std::size_t i = base; i < end; i++) res[i] = bits[static_cast<std::size_t>(queries[i].second)] >> (i - base) & 1;
  }
  return res;
}

/// 区間から区間へ辺を張れるグラフ（補助頂点つき）
template <typename T = long long>
struct RangeEdgeGraph {
  int n, sz;
  /// 補助頂点込みの Graph（頂点 0..n−1 が元の点）
  Graph<T> g;

  /// n 頂点で作る。O(n)
  explicit RangeEdgeGraph(int n_) : n(n_), sz(1) {
    assert(n_ >= 0);
    while (sz < n_) sz <<= 1;
    g = Graph<T>(n + 2 * sz);
    for (int k = 1; k < sz; k++) {
      for (int c = 2 * k; c <= 2 * k + 1; c++) {
        if (node_out(c) < 0) continue;
        g.add_edge(node_out(k), node_out(c), 0);
        g.add_edge(node_in(c), node_in(k), 0);
      }
    }
  }
  // 区間木の節点 k の頂点番号。範囲外の葉は -1
  int node_out(int k) const { return k >= sz ? (k - sz < n ? k - sz : -1) : n + k; }
  int node_in(int k) const { return k >= sz ? (k - sz < n ? k - sz : -1) : n + sz + k; }
  /// 点 u から点 v へ費用 c の辺を加える。O(1)
  int add_edge(int u, int v, T c) { return g.add_edge(u, v, c); }
  /// [l1, r1) の各点から [l2, r2) の各点へ費用 c の辺を加える。O(log n)
  void add_range_edge(int l1, int r1, int l2, int r2, T c) {
    assert(0 <= l1 && l1 <= r1 && r1 <= n && 0 <= l2 && l2 <= r2 && r2 <= n);
    if (l1 == r1 || l2 == r2) return;
    const int relay = g.size();
    g.adj.emplace_back();
    for (int l = l1 + sz, r = r1 + sz; l < r; l >>= 1, r >>= 1) {
      if (l & 1) g.add_edge(node_in(l++), relay, c);
      if (r & 1) g.add_edge(node_in(--r), relay, c);
    }
    for (int l = l2 + sz, r = r2 + sz; l < r; l >>= 1, r >>= 1) {
      if (l & 1) g.add_edge(relay, node_out(l++), 0);
      if (r & 1) g.add_edge(relay, node_out(--r), 0);
    }
  }
};

/// 補グラフの連結成分（count、id）
struct ComplementComponents {
  int count = 0;
  std::vector<int> id;
};

/// 無向グラフの補グラフの連結成分を返す。O(n + m)
template <typename T>
ComplementComponents complement_components(const Graph<T>& g) {
  const int n = g.size();
  ComplementComponents res;
  res.id.assign(static_cast<std::size_t>(n), -1);
  // 未訪問頂点の双方向リスト（昇順）。番兵 n
  std::vector<int> nxt(static_cast<std::size_t>(n) + 1), prv(static_cast<std::size_t>(n) + 1);
  for (int v = 0; v <= n; v++) {
    nxt[static_cast<std::size_t>(v)] = v == n ? 0 : v + 1;
    prv[static_cast<std::size_t>(v)] = v == 0 ? n : v - 1;
  }
  if (n > 0) prv[static_cast<std::size_t>(n)] = n - 1;
  nxt[static_cast<std::size_t>(n)] = n > 0 ? 0 : n;
  auto erase = [&](int v) {
    nxt[static_cast<std::size_t>(prv[static_cast<std::size_t>(v)])] = nxt[static_cast<std::size_t>(v)];
    prv[static_cast<std::size_t>(nxt[static_cast<std::size_t>(v)])] = prv[static_cast<std::size_t>(v)];
  };
  std::vector<int> mark(static_cast<std::size_t>(n), -1), que;
  while (nxt[static_cast<std::size_t>(n)] != n) {
    const int r = nxt[static_cast<std::size_t>(n)];
    erase(r);
    res.id[static_cast<std::size_t>(r)] = res.count;
    que.assign(1, r);
    for (std::size_t qi = 0; qi < que.size(); qi++) {
      const int v = que[qi];
      for (auto& e : g[v]) mark[static_cast<std::size_t>(e.to)] = v;
      for (int u = nxt[static_cast<std::size_t>(n)]; u != n;) {
        const int nu = nxt[static_cast<std::size_t>(u)];
        if (mark[static_cast<std::size_t>(u)] != v) {
          erase(u);
          res.id[static_cast<std::size_t>(u)] = res.count;
          que.push_back(u);
        }
        u = nu;
      }
    }
    res.count++;
  }
  return res;
}

}  // namespace amentorimaru
// END cpp/include/graph/graph_extra.hpp
