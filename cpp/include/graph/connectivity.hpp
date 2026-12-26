#pragma once
// BEGIN https://github.com/amentorimaru/library/blob/main/cpp/include/graph/connectivity.hpp

// CONN-01 強連結成分分解と縮約 DAG / CONN-02 Lowlink・橋・関節点 / CONN-03 二辺連結成分分解
// CONN-04 二重連結成分分解と Block-Cut Tree / CONN-05 Dominator Tree / CONN-06 2-SAT
// CONN-07 Functional Graph の周期と木の分解 / CONN-08 Functional Graph 上の移動距離
// CONN-09 なもりグラフ分解 / CONN-10 サボテングラフ分解
//
// 無向グラフは add_undirected_edge で作ったもの（多重辺・自己ループ可、辺 ID で区別）。DFS はすべて再帰なし。
// - scc(g)  有向グラフ。count、id[v]（縮約 DAG のトポロジカル順、辺 u→v なら id[u] <= id[v]）、
//   groups[c]（成分 c の頂点、昇順）、dag（成分間の辺を (from, to) ごとに 1 本、費用は最小値）。O(n + m log m)
// - lowlink(g)  ord、low、bridges（橋の辺 ID、昇順）、articulation（関節点、昇順）。O(n + m)
// - two_edge_connected_components(g)  橋を除いた連結成分。count、id、groups、
//   tree（成分を頂点、橋を辺にした森。辺の費用は元の辺 ID）。O(n + m)
// - biconnected_components(g)  blocks[b] はブロック b の辺 ID、block_vertices[b] はその頂点（昇順）。
//   辺の無い孤立点も頂点 1 個のブロック（辺は空）。自己ループは単独のブロック。
//   block_cut_tree は頂点 0..n-1 が元の頂点、n + b がブロック b の森（頂点とそれを含むブロックを結ぶ）。O(n + m log)
// - dominator_tree(g, root)  idom[v] は v の直近支配点。idom[root] = root、root から到達できない点は -1。
//   半支配点を経路圧縮付き union-find で求める Lengauer–Tarjan。O((n + m) log n)
// - TwoSat ts(n)  add_clause(i, f, j, g) は「x_i == f または x_j == g」、add_unit(i, f) は x_i == f。
//   satisfiable() の後 answer() が割当。O(n + 節数)
// - FunctionalGraph fg(to)  to[v] は v の行き先（0..n-1）。cycles[c] は閉路 c の頂点を辿る順に、
//   cycle_id[v] は v から辿り着く閉路、entry[v] は最初に入る閉路上の点、depth[v] は entry までの手数（閉路上は 0）、
//   pos[v] は閉路上の点の cycles 内の位置（それ以外 -1）。構築 O(n)
//   distance(u, v) は u から v への最小手数、到達不可なら -1。O(1)
//   jump(v, k) は k 手先（k >= 0）。最初の呼び出しで O(n log n) の表を作り、以後 O(log n)
// - namori(g)  連結で辺数 = 頂点数の無向グラフ。cycle（閉路の頂点を辿る順）、cycle_edges（cycle[i] と cycle[i+1] を結ぶ辺）、
//   on_cycle[v]、root[v]（v を含む付属木の閉路上の根）、parent[v]（付属木での親、閉路上は -1）。O(n)
// - cactus(g)  各辺が高々 1 つの単純閉路に属する無向グラフ。bridges（閉路に属さない辺 ID）、
//   cycles[k] は閉路の辺 ID を辿る順に、cycle_vertices[k] はその頂点（cycle_vertices[k][i] から辺 cycles[k][i] で次へ）。O(n + m)
// 型の既定: SccResult の型引数を省略すると long long。

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <utility>
#include <vector>

#include "graph.hpp"

namespace amentorimaru {

/// 強連結成分分解の結果（成分数 count、成分番号 id、成分の頂点 groups、縮約 DAG dag）
template <typename T = long long>
struct SccResult {
  int count = 0;
  std::vector<int> id;
  std::vector<std::vector<int>> groups;
  Graph<T> dag;
};

/// 有向グラフを強連結成分分解する（id はトポロジカル順）。O(n + m log m)
template <typename T>
SccResult<T> scc(const Graph<T>& g) {
  const std::size_t n = static_cast<std::size_t>(g.size());
  SccResult<T> r;
  r.id.assign(n, -1);
  std::vector<int> ord(n, -1), low(n), st, call;
  std::vector<std::size_t> it(n, 0);
  int now = 0;
  for (std::size_t s = 0; s < n; s++) {
    if (ord[s] >= 0) continue;
    call.push_back(static_cast<int>(s));
    ord[s] = low[s] = now++;
    st.push_back(static_cast<int>(s));
    while (!call.empty()) {
      const std::size_t v = static_cast<std::size_t>(call.back());
      if (it[v] < g.adj[v].size()) {
        const std::size_t u = static_cast<std::size_t>(g.adj[v][it[v]++].to);
        if (ord[u] < 0) {
          ord[u] = low[u] = now++;
          st.push_back(static_cast<int>(u));
          call.push_back(static_cast<int>(u));
        } else if (r.id[u] < 0) {
          low[v] = std::min(low[v], ord[u]);
        }
        continue;
      }
      call.pop_back();
      if (!call.empty()) {
        const std::size_t p = static_cast<std::size_t>(call.back());
        low[p] = std::min(low[p], low[v]);
      }
      if (low[v] == ord[v]) {
        while (true) {
          const int u = st.back();
          st.pop_back();
          r.id[static_cast<std::size_t>(u)] = r.count;
          if (static_cast<std::size_t>(u) == v) break;
        }
        r.count++;
      }
    }
  }
  for (auto& x : r.id) x = r.count - 1 - x;  // Tarjan は逆トポロジカル順に番号を付ける
  r.groups.assign(static_cast<std::size_t>(r.count), {});
  for (std::size_t v = 0; v < n; v++) r.groups[static_cast<std::size_t>(r.id[v])].push_back(static_cast<int>(v));
  std::vector<std::pair<std::pair<int, int>, T>> es;
  for (auto& e : g.edges) {
    const int a = r.id[static_cast<std::size_t>(e.from)], b = r.id[static_cast<std::size_t>(e.to)];
    if (a != b) es.push_back({{a, b}, e.cost});
  }
  std::sort(es.begin(), es.end());
  r.dag = Graph<T>(r.count);
  for (std::size_t i = 0; i < es.size(); i++) {
    if (i == 0 || es[i].first != es[i - 1].first) r.dag.add_edge(es[i].first.first, es[i].first.second, es[i].second);
  }
  return r;
}

/// lowlink の結果（ord、low、橋 bridges、関節点 articulation）
struct LowLink {
  std::vector<int> ord, low, bridges, articulation;
  std::vector<int> parent_edge;  // DFS 木で親から来た辺（根は -1）
  std::vector<int> order;        // 訪問順
};

/// 無向グラフの橋と関節点を求める。O(n + m)
template <typename T>
LowLink lowlink(const Graph<T>& g) {
  const std::size_t n = static_cast<std::size_t>(g.size());
  LowLink r;
  r.ord.assign(n, -1);
  r.low.assign(n, 0);
  r.parent_edge.assign(n, -1);
  std::vector<std::size_t> it(n, 0);
  std::vector<int> call, children(n, 0);
  std::vector<char> art(n, 0);
  int now = 0;
  for (std::size_t s = 0; s < n; s++) {
    if (r.ord[s] >= 0) continue;
    r.ord[s] = r.low[s] = now++;
    r.order.push_back(static_cast<int>(s));
    call.push_back(static_cast<int>(s));
    while (!call.empty()) {
      const std::size_t v = static_cast<std::size_t>(call.back());
      if (it[v] < g.adj[v].size()) {
        const auto& e = g.adj[v][it[v]++];
        if (e.id == r.parent_edge[v]) continue;
        const std::size_t u = static_cast<std::size_t>(e.to);
        if (r.ord[u] < 0) {
          r.ord[u] = r.low[u] = now++;
          r.order.push_back(e.to);
          r.parent_edge[u] = e.id;
          children[v]++;
          call.push_back(e.to);
        } else {
          r.low[v] = std::min(r.low[v], r.ord[u]);
        }
        continue;
      }
      call.pop_back();
      if (call.empty()) continue;
      const std::size_t p = static_cast<std::size_t>(call.back());
      r.low[p] = std::min(r.low[p], r.low[v]);
      if (r.low[v] > r.ord[p]) r.bridges.push_back(r.parent_edge[v]);
      if (r.parent_edge[p] >= 0 && r.low[v] >= r.ord[p]) art[p] = 1;
    }
    if (children[s] >= 2) art[s] = 1;
  }
  std::sort(r.bridges.begin(), r.bridges.end());
  for (std::size_t v = 0; v < n; v++) {
    if (art[v]) r.articulation.push_back(static_cast<int>(v));
  }
  return r;
}

/// 二辺連結成分の結果（count、id、groups、橋でつないだ森 tree）
struct TwoEdgeCC {
  int count = 0;
  std::vector<int> id;
  std::vector<std::vector<int>> groups;
  Graph<int> tree;
};

/// 無向グラフを二辺連結成分に分解する。O(n + m)
template <typename T>
TwoEdgeCC two_edge_connected_components(const Graph<T>& g) {
  const std::size_t n = static_cast<std::size_t>(g.size());
  auto link = lowlink(g);
  std::vector<char> is_bridge(g.edges.size(), 0);
  for (int e : link.bridges) is_bridge[static_cast<std::size_t>(e)] = 1;
  TwoEdgeCC r;
  r.id.assign(n, -1);
  // 訪問順に見れば親が先に番号を持つ。木辺が橋でなければ親と同じ成分
  for (int v : link.order) {
    const std::size_t vi = static_cast<std::size_t>(v);
    const int pe = link.parent_edge[vi];
    if (pe < 0 || is_bridge[static_cast<std::size_t>(pe)]) {
      r.id[vi] = r.count++;
    } else {
      const auto& e = g.edges[static_cast<std::size_t>(pe)];
      r.id[vi] = r.id[static_cast<std::size_t>(e.from == v ? e.to : e.from)];
    }
  }
  r.groups.assign(static_cast<std::size_t>(r.count), {});
  for (std::size_t v = 0; v < n; v++) r.groups[static_cast<std::size_t>(r.id[v])].push_back(static_cast<int>(v));
  r.tree = Graph<int>(r.count);
  for (int b : link.bridges) {
    const auto& e = g.edges[static_cast<std::size_t>(b)];
    r.tree.add_undirected_edge(r.id[static_cast<std::size_t>(e.from)], r.id[static_cast<std::size_t>(e.to)], b);
  }
  return r;
}

/// 二重連結成分の結果（各ブロックの辺 blocks・頂点 block_vertices、Block-Cut Tree）
struct BiconnectedComponents {
  std::vector<std::vector<int>> blocks, block_vertices;
  Graph<int> block_cut_tree;
};

/// 無向グラフを二重連結成分に分解し Block-Cut Tree を作る。O(n + m log m)
template <typename T>
BiconnectedComponents biconnected_components(const Graph<T>& g) {
  const std::size_t n = static_cast<std::size_t>(g.size());
  BiconnectedComponents r;
  std::vector<int> ord(n, -1), low(n, 0), pe(n, -1), call, est;  // est は辺のスタック
  std::vector<std::size_t> it(n, 0);
  std::vector<char> seen_edge(g.edges.size(), 0);
  int now = 0;
  for (std::size_t s = 0; s < n; s++) {
    if (ord[s] >= 0) continue;
    ord[s] = low[s] = now++;
    call.push_back(static_cast<int>(s));
    if (g.adj[s].empty()) {
      r.blocks.push_back({});
      r.block_vertices.push_back({static_cast<int>(s)});
    }
    while (!call.empty()) {
      const std::size_t v = static_cast<std::size_t>(call.back());
      if (it[v] < g.adj[v].size()) {
        const auto& e = g.adj[v][it[v]++];
        if (seen_edge[static_cast<std::size_t>(e.id)]) continue;
        seen_edge[static_cast<std::size_t>(e.id)] = 1;
        const std::size_t u = static_cast<std::size_t>(e.to);
        if (u == v) {  // 自己ループは単独のブロック
          r.blocks.push_back({e.id});
          r.block_vertices.push_back({e.to});
          continue;
        }
        est.push_back(e.id);
        if (ord[u] < 0) {
          ord[u] = low[u] = now++;
          pe[u] = e.id;
          call.push_back(e.to);
        } else {
          low[v] = std::min(low[v], ord[u]);
        }
        continue;
      }
      call.pop_back();
      if (call.empty()) continue;
      const std::size_t p = static_cast<std::size_t>(call.back());
      low[p] = std::min(low[p], low[v]);
      if (low[v] >= ord[p]) {
        std::vector<int> blk, vs;
        while (true) {
          const int id = est.back();
          est.pop_back();
          blk.push_back(id);
          vs.push_back(g.edges[static_cast<std::size_t>(id)].from);
          vs.push_back(g.edges[static_cast<std::size_t>(id)].to);
          if (id == pe[v]) break;
        }
        std::sort(vs.begin(), vs.end());
        vs.erase(std::unique(vs.begin(), vs.end()), vs.end());
        r.blocks.push_back(std::move(blk));
        r.block_vertices.push_back(std::move(vs));
      }
    }
  }
  // 自己ループだけを持つ頂点は他のブロックに属さない限り、そのブロックが唯一のブロックになる
  r.block_cut_tree = Graph<int>(static_cast<int>(n + r.blocks.size()));
  for (std::size_t b = 0; b < r.blocks.size(); b++) {
    for (int v : r.block_vertices[b]) r.block_cut_tree.add_undirected_edge(v, static_cast<int>(n + b));
  }
  return r;
}

/// 各頂点の直近支配点を返す（root は root、到達不可は −1）。O((n + m) log n)
template <typename T>
std::vector<int> dominator_tree(const Graph<T>& g, int root) {
  const int n = g.size();
  const std::size_t un = static_cast<std::size_t>(n);
  std::vector<int> ord(un, -1), vert, par(un, -1);  // ord: DFS 番号、vert: 番号 → 頂点
  std::vector<std::vector<int>> rg(un);
  {
    std::vector<std::size_t> it(un, 0);
    std::vector<int> st{root};
    ord[static_cast<std::size_t>(root)] = 0;
    vert.push_back(root);
    while (!st.empty()) {
      const std::size_t v = static_cast<std::size_t>(st.back());
      if (it[v] == g.adj[v].size()) {
        st.pop_back();
        continue;
      }
      const int u = g.adj[v][it[v]++].to;
      if (ord[static_cast<std::size_t>(u)] < 0) {
        ord[static_cast<std::size_t>(u)] = static_cast<int>(vert.size());
        vert.push_back(u);
        par[static_cast<std::size_t>(ord[static_cast<std::size_t>(u)])] = ord[v];
        st.push_back(u);
      }
    }
  }
  const std::size_t k = vert.size();
  for (auto& e : g.edges) {
    const int a = ord[static_cast<std::size_t>(e.from)], b = ord[static_cast<std::size_t>(e.to)];
    if (a >= 0 && b >= 0) rg[static_cast<std::size_t>(b)].push_back(a);
  }
  // 以下はすべて DFS 番号で扱う
  std::vector<int> semi(k), idom(k, -1), anc(k, -1), best(k), uf_stack;
  std::vector<std::vector<int>> bucket(k);
  for (std::size_t i = 0; i < k; i++) semi[i] = best[i] = static_cast<int>(i);
  auto eval = [&](int v) {
    // anc を辿って根の手前まで圧縮し、経路上で semi 最小の best を返す
    if (anc[static_cast<std::size_t>(v)] < 0) return v;
    uf_stack.clear();
    int x = v;
    while (anc[static_cast<std::size_t>(anc[static_cast<std::size_t>(x)])] >= 0) {
      uf_stack.push_back(x);
      x = anc[static_cast<std::size_t>(x)];
    }
    for (std::size_t i = uf_stack.size(); i-- > 0;) {
      const std::size_t y = static_cast<std::size_t>(uf_stack[i]);
      const std::size_t a = static_cast<std::size_t>(anc[y]);
      if (semi[static_cast<std::size_t>(best[a])] < semi[static_cast<std::size_t>(best[y])]) best[y] = best[a];
      anc[y] = anc[a];
    }
    return best[static_cast<std::size_t>(v)];
  };
  for (std::size_t w = k; w-- > 1;) {
    for (int v : rg[w]) {
      const int u = eval(v);
      semi[w] = std::min(semi[w], semi[static_cast<std::size_t>(u)]);
    }
    bucket[static_cast<std::size_t>(semi[w])].push_back(static_cast<int>(w));
    const std::size_t p = static_cast<std::size_t>(par[w]);
    anc[w] = static_cast<int>(p);
    for (int v : bucket[p]) {
      const int u = eval(v);
      idom[static_cast<std::size_t>(v)] = semi[static_cast<std::size_t>(u)] < semi[static_cast<std::size_t>(v)] ? u : static_cast<int>(p);
    }
    bucket[p].clear();
  }
  for (std::size_t w = 1; w < k; w++) {
    if (idom[w] != semi[w]) idom[w] = idom[static_cast<std::size_t>(idom[w])];
  }
  std::vector<int> res(un, -1);
  res[static_cast<std::size_t>(root)] = root;
  for (std::size_t w = 1; w < k; w++) res[static_cast<std::size_t>(vert[w])] = vert[static_cast<std::size_t>(idom[w])];
  return res;
}

/// 2-SAT
struct TwoSat {
  int n;
  Graph<int> g;
  std::vector<bool> ans;

  /// 変数 n 個で作る
  explicit TwoSat(int n_) : n(n_), g(2 * n_), ans(static_cast<std::size_t>(n_)) {}
  // リテラル x_i == f の頂点番号
  int lit(int i, bool f) const { return 2 * i + (f ? 1 : 0); }
  /// 節「x_i == f または x_j == h」を加える。O(1)
  void add_clause(int i, bool f, int j, bool h) {
    assert(0 <= i && i < n && 0 <= j && j < n);
    g.add_edge(lit(i, !f), lit(j, h));
    g.add_edge(lit(j, !h), lit(i, f));
  }
  /// x_i == f を加える。O(1)
  void add_unit(int i, bool f) { add_clause(i, f, i, f); }
  /// 充足可能か判定する。O(n + 節数)
  bool satisfiable() {
    auto r = scc(g);
    for (int i = 0; i < n; i++) {
      const int a = r.id[static_cast<std::size_t>(lit(i, false))], b = r.id[static_cast<std::size_t>(lit(i, true))];
      if (a == b) return false;
      ans[static_cast<std::size_t>(i)] = a < b;  // トポロジカル順で後ろのリテラルを真にする
    }
    return true;
  }
  /// satisfiable() の後の割当を返す。O(1)
  const std::vector<bool>& answer() const { return ans; }
};

/// Functional Graph（各頂点の行き先が 1 つ）の閉路と木の分解
struct FunctionalGraph {
  /// 行き先 to、行き着く閉路 cycle_id、最初に入る閉路上の点 entry、そこまでの手数 depth、閉路内の位置 pos
  std::vector<int> to, cycle_id, entry, depth, pos;
  /// 各閉路の頂点（辿る順）
  std::vector<std::vector<int>> cycles;
  std::vector<int> tin, tout;          // 閉路上の点を根とし to を親とする森のオイラーツアー
  std::vector<std::vector<int>> up;    // jump 用ダブリング（遅延構築）

  /// 行き先の列 to から作る。O(n)
  explicit FunctionalGraph(const std::vector<int>& to_) : to(to_) {
    const std::size_t n = to.size();
    cycle_id.assign(n, -1);
    entry.assign(n, -1);
    depth.assign(n, 0);
    pos.assign(n, -1);
    std::vector<char> state(n, 0);  // 0 未訪問 1 探索中 2 完了
    std::vector<int> path;
    for (std::size_t s = 0; s < n; s++) {
      if (state[s]) continue;
      path.clear();
      std::size_t v = s;
      while (state[v] == 0) {
        assert(0 <= to[v] && static_cast<std::size_t>(to[v]) < n);
        state[v] = 1;
        path.push_back(static_cast<int>(v));
        v = static_cast<std::size_t>(to[v]);
      }
      if (state[v] == 1) {  // 新しい閉路
        const int c = static_cast<int>(cycles.size());
        cycles.emplace_back();
        std::size_t i = path.size();
        while (static_cast<std::size_t>(path[--i]) != v) {
        }
        for (std::size_t j = i; j < path.size(); j++) {
          const std::size_t u = static_cast<std::size_t>(path[j]);
          pos[u] = static_cast<int>(j - i);
          cycle_id[u] = c;
          entry[u] = static_cast<int>(u);
          depth[u] = 0;
          state[u] = 2;
          cycles.back().push_back(static_cast<int>(u));
        }
        path.resize(i);
      }
      for (std::size_t j = path.size(); j-- > 0;) {
        const std::size_t u = static_cast<std::size_t>(path[j]), nx = static_cast<std::size_t>(to[u]);
        cycle_id[u] = cycle_id[nx];
        entry[u] = entry[nx];
        depth[u] = depth[nx] + 1;
        state[u] = 2;
      }
    }
    // 森のオイラーツアー
    std::vector<std::vector<int>> ch(n);
    for (std::size_t v = 0; v < n; v++) {
      if (pos[v] < 0) ch[static_cast<std::size_t>(to[v])].push_back(static_cast<int>(v));
    }
    tin.assign(n, 0);
    tout.assign(n, 0);
    int t = 0;
    std::vector<std::pair<int, std::size_t>> st;
    for (std::size_t r = 0; r < n; r++) {
      if (pos[r] < 0) continue;
      st.push_back({static_cast<int>(r), 0});
      tin[r] = t++;
      while (!st.empty()) {
        auto& [v, i] = st.back();
        const std::size_t vi = static_cast<std::size_t>(v);
        if (i < ch[vi].size()) {
          const int c = ch[vi][i++];
          tin[static_cast<std::size_t>(c)] = t++;
          st.push_back({c, 0});
        } else {
          tout[vi] = t;
          st.pop_back();
        }
      }
    }
  }
  /// 頂点数を返す。O(1)
  int size() const { return static_cast<int>(to.size()); }

  /// u から v への最小手数を返す（届かなければ −1）。O(1)
  long long distance(int u, int v) const {
    const std::size_t a = static_cast<std::size_t>(u), b = static_cast<std::size_t>(v);
    if (cycle_id[a] != cycle_id[b]) return -1;
    if (pos[b] >= 0) {
      const std::size_t e = static_cast<std::size_t>(entry[a]);
      const long long len = static_cast<long long>(cycles[static_cast<std::size_t>(cycle_id[a])].size());
      return depth[a] + ((pos[b] - pos[e]) % len + len) % len;
    }
    // v が閉路外なら、v は u の祖先（森で）でなければならない
    if (tin[b] <= tin[a] && tin[a] < tout[b]) return depth[a] - depth[b];
    return -1;
  }

  /// v の k 手先を返す。O(log n)（初回 O(n log n)）
  int jump(int v, long long k) {
    assert(k >= 0);
    const std::size_t n = to.size();
    if (up.empty()) {
      up.push_back(to);
      for (std::size_t lv = 1; (std::size_t{1} << lv) <= n; lv++) {
        std::vector<int> nx(n);
        for (std::size_t x = 0; x < n; x++) nx[x] = up[lv - 1][static_cast<std::size_t>(up[lv - 1][x])];
        up.push_back(std::move(nx));
      }
    }
    std::size_t x = static_cast<std::size_t>(v);
    const long long d = depth[x];
    if (k > d) {  // 閉路に入ってから周期で余りを取る
      k -= d;
      x = static_cast<std::size_t>(entry[x]);
      const auto& cyc = cycles[static_cast<std::size_t>(cycle_id[x])];
      const long long len = static_cast<long long>(cyc.size());
      return cyc[static_cast<std::size_t>((pos[x] + k) % len)];
    }
    for (std::size_t lv = 0; k > 0; lv++, k >>= 1) {
      if (k & 1) x = static_cast<std::size_t>(up[lv][x]);
    }
    return static_cast<int>(x);
  }
};

/// なもりグラフの分解結果（閉路 cycle・その辺 cycle_edges、閉路上か on_cycle、付属木の根 root・親 parent）
struct Namori {
  std::vector<int> cycle, cycle_edges, root, parent;
  std::vector<char> on_cycle;
};

/// 連結で辺数 = 頂点数の無向グラフを閉路と付属木に分解する。O(n)
template <typename T>
Namori namori(const Graph<T>& g) {
  const std::size_t n = static_cast<std::size_t>(g.size());
  assert(g.edges.size() == n && n > 0);
  Namori r;
  std::vector<int> deg(n, 0);
  for (std::size_t v = 0; v < n; v++) deg[v] = static_cast<int>(g.adj[v].size());
  r.on_cycle.assign(n, 1);
  std::vector<int> que;
  for (std::size_t v = 0; v < n; v++) {
    if (deg[v] == 1) que.push_back(static_cast<int>(v));
  }
  for (std::size_t i = 0; i < que.size(); i++) {
    const std::size_t v = static_cast<std::size_t>(que[i]);
    r.on_cycle[v] = 0;
    for (auto& e : g.adj[v]) {
      if (--deg[static_cast<std::size_t>(e.to)] == 1) que.push_back(e.to);
    }
  }
  // 閉路を辿る
  std::size_t s = 0;
  while (!r.on_cycle[s]) s++;
  std::size_t v = s;
  int prev_edge = -1;
  do {
    r.cycle.push_back(static_cast<int>(v));
    for (auto& e : g.adj[v]) {
      if (e.id == prev_edge || !r.on_cycle[static_cast<std::size_t>(e.to)]) continue;
      r.cycle_edges.push_back(e.id);
      prev_edge = e.id;
      v = static_cast<std::size_t>(e.to);
      break;
    }
  } while (v != s);
  r.root.assign(n, -1);
  r.parent.assign(n, -1);
  que.clear();
  for (int c : r.cycle) {
    r.root[static_cast<std::size_t>(c)] = c;
    que.push_back(c);
  }
  for (std::size_t i = 0; i < que.size(); i++) {
    const std::size_t x = static_cast<std::size_t>(que[i]);
    for (auto& e : g.adj[x]) {
      const std::size_t u = static_cast<std::size_t>(e.to);
      if (r.root[u] >= 0) continue;
      r.root[u] = r.root[x];
      r.parent[u] = static_cast<int>(x);
      que.push_back(e.to);
    }
  }
  return r;
}

/// サボテングラフの分解結果（橋 bridges、各閉路の辺 cycles・頂点 cycle_vertices）
struct Cactus {
  std::vector<int> bridges;
  std::vector<std::vector<int>> cycles, cycle_vertices;
};

/// サボテングラフを橋と閉路に分解する。O(n + m)
template <typename T>
Cactus cactus(const Graph<T>& g) {
  const std::size_t n = static_cast<std::size_t>(g.size());
  Cactus r;
  std::vector<int> ord(n, -1), pe(n, -1), call;
  std::vector<std::size_t> it(n, 0);
  std::vector<char> in_cycle(g.edges.size(), 0);
  int now = 0;
  for (std::size_t s = 0; s < n; s++) {
    if (ord[s] >= 0) continue;
    ord[s] = now++;
    call.push_back(static_cast<int>(s));
    while (!call.empty()) {
      const std::size_t v = static_cast<std::size_t>(call.back());
      if (it[v] == g.adj[v].size()) {
        call.pop_back();
        continue;
      }
      const auto& e = g.adj[v][it[v]++];
      if (e.id == pe[v]) continue;
      const std::size_t u = static_cast<std::size_t>(e.to);
      if (ord[u] < 0) {
        ord[u] = now++;
        pe[u] = e.id;
        call.push_back(e.to);
      } else if (ord[u] <= ord[v] && !in_cycle[static_cast<std::size_t>(e.id)]) {
        // 後退辺 v → 祖先 u。u から木辺で v へ下り、この辺で戻る
        std::vector<int> es{e.id}, vs{static_cast<int>(v)};
        in_cycle[static_cast<std::size_t>(e.id)] = 1;
        for (std::size_t w = v; w != u;) {
          const int id = pe[w];
          assert(!in_cycle[static_cast<std::size_t>(id)]);  // サボテンでない
          in_cycle[static_cast<std::size_t>(id)] = 1;
          es.push_back(id);
          const auto& f = g.edges[static_cast<std::size_t>(id)];
          w = static_cast<std::size_t>(f.from == static_cast<int>(w) ? f.to : f.from);
          vs.push_back(static_cast<int>(w));
        }
        // vs = v, …, u（木を上る順）、es[0] は v–u。u から始めて木辺を下り、最後に es[0] で戻る順にする
        std::vector<int> cv, ce;
        for (std::size_t i = vs.size(); i-- > 1;) {
          cv.push_back(vs[i]);
          ce.push_back(es[i]);
        }
        cv.push_back(vs[0]);
        ce.push_back(es[0]);
        if (vs.size() == 1) {  // 自己ループ
          cv.assign(1, static_cast<int>(v));
          ce.assign(1, e.id);
        }
        r.cycles.push_back(std::move(ce));
        r.cycle_vertices.push_back(std::move(cv));
      }
    }
  }
  for (std::size_t i = 0; i < g.edges.size(); i++) {
    if (!in_cycle[i]) r.bridges.push_back(static_cast<int>(i));
  }
  return r;
}

}  // namespace amentorimaru
// END cpp/include/graph/connectivity.hpp
