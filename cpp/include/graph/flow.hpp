#pragma once
// BEGIN https://github.com/amentorimaru/library/blob/main/cpp/include/graph/flow.hpp

// FLOW-01 最大流と最小カット / FLOW-02 最小費用流と slope / FLOW-03 上下限制約付きフロー
// FLOW-04 負費用辺を持つ最小費用流 / FLOW-05 燃やす埋める問題 / FLOW-06 無向大域最小カット / FLOW-07 Gomory-Hu 木
// AtCoder Library（CC0）の maxflow・mincostflow の設計を参考にした。
//
// - MaxFlow<Cap> f(n)  add_edge(u, v, cap) は辺 ID、flow(s, t, limit = 上限なし) は追加で流した量（Dinic）。
//   get_edge(i) = {from, to, cap, flow}、edges()、change_edge(i, cap, flow)。
//   min_cut(s) は直前の flow の後の残余グラフで s から届く点（最小カットの s 側）。O(n² m)
// - MinCostFlow<Cap, Cost> f(n)  add_edge(u, v, cap, cost)。slope(s, t, limit) は流量と費用の折れ点列
//   （先頭 {0, 0}、単価が変わる点だけ）、flow(s, t, limit) は {流量, 費用}。
//   負の費用の辺があれば最初に Bellman-Ford で初期ポテンシャルを作る（FLOW-04。負閉路があれば assert）。
//   exact(s, t, F) は流量ちょうど F の最小費用、流せなければ std::nullopt。
//   O(F (n + m) log m)（負辺ありは ＋ O(nm)）
// - BoundedFlow<Cap> f(n)  add_edge(u, v, lo, hi)（0 <= lo <= hi）。circulation() は全辺が下限・上限を満たす循環流が
//   あるか、max_flow(s, t) はその条件下での s→t 最大流量（s・t 以外で流量保存。負もあり得る。不可能なら std::nullopt）。flow_of(i) は辺 i の流量。
//   最大流 2 回 ＋ O(n + m)
// - ProjectSelection ps(n)  2 値変数 x_0..x_{n-1} の費用最小化。add_unary(i, c0, c1) は x_i = 0 / 1 のときの費用、
//   add_pair(i, j, c00, c01, c10, c11) は (x_i, x_j) ごとの費用（c01 + c10 >= c00 + c11 の劣モジュラ、assert）、
//   add_if(i, a, j, b, c) は x_i == a かつ x_j == b で c >= 0（a != b のときのみ）。
//   solve() は {最小費用, 割当}。最大流 1 回
// - stoer_wagner(w)  非負対称な重み行列の無向大域最小カット {重み, 片側の頂点}。n >= 2。O(n³)
// - GomoryHuTree<Cap> gh(n, edges)  edges は無向辺 {u, v, cap}。parent[v]・weight[v]（v = 0 が根）で
//   min_cut(u, v) は木の道上の最小辺（u != v）。最大流 n-1 回 ＋ 質問 O(n)
// 型の既定: 容量・費用の型（Cap, Cost）を省略すると long long。MaxFlow g(n)、MinCostFlow g(n) は 64 bit。

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <functional>
#include <limits>
#include <optional>
#include <queue>
#include <tuple>
#include <utility>
#include <vector>

namespace amentorimaru {

/// 最大流（Dinic）
template <typename Cap = long long>
struct MaxFlow {
  struct E {
    int to, rev;
    Cap cap;
  };
  /// 辺の情報 {from, to, cap, flow}
  struct EdgeInfo {
    int from, to;
    Cap cap, flow;
  };
  int n;
  std::vector<std::vector<E>> g;
  std::vector<std::pair<int, int>> pos;
  std::vector<int> level, iter;

  /// n 頂点で作る
  explicit MaxFlow(int n_ = 0) : n(n_), g(static_cast<std::size_t>(n_)) {}
  /// 容量 cap の辺 from → to を加え、辺番号を返す。O(1)
  int add_edge(int from, int to, Cap cap) {
    assert(0 <= from && from < n && 0 <= to && to < n && Cap(0) <= cap);
    const int id = static_cast<int>(pos.size());
    pos.push_back({from, static_cast<int>(g[static_cast<std::size_t>(from)].size())});
    const int fi = static_cast<int>(g[static_cast<std::size_t>(from)].size());
    int ti = static_cast<int>(g[static_cast<std::size_t>(to)].size());
    if (from == to) ti++;
    g[static_cast<std::size_t>(from)].push_back(E{to, ti, cap});
    g[static_cast<std::size_t>(to)].push_back(E{from, fi, Cap(0)});
    return id;
  }
  /// 辺 i の情報を返す。O(1)
  EdgeInfo get_edge(int i) const {
    auto [v, k] = pos[static_cast<std::size_t>(i)];
    const E& e = g[static_cast<std::size_t>(v)][static_cast<std::size_t>(k)];
    const E& r = g[static_cast<std::size_t>(e.to)][static_cast<std::size_t>(e.rev)];
    return EdgeInfo{v, e.to, e.cap + r.cap, r.cap};
  }
  /// 全辺の情報を返す。O(m)
  std::vector<EdgeInfo> edges() const {
    std::vector<EdgeInfo> r;
    for (std::size_t i = 0; i < pos.size(); i++) r.push_back(get_edge(static_cast<int>(i)));
    return r;
  }
  /// 辺 i の容量と流量を変える。O(1)
  void change_edge(int i, Cap cap, Cap flow) {
    assert(Cap(0) <= flow && flow <= cap);
    auto [v, k] = pos[static_cast<std::size_t>(i)];
    E& e = g[static_cast<std::size_t>(v)][static_cast<std::size_t>(k)];
    E& r = g[static_cast<std::size_t>(e.to)][static_cast<std::size_t>(e.rev)];
    e.cap = cap - flow;
    r.cap = flow;
  }

  bool bfs(int s, int t) {
    level.assign(static_cast<std::size_t>(n), -1);
    std::vector<int> q{s};
    level[static_cast<std::size_t>(s)] = 0;
    for (std::size_t i = 0; i < q.size(); i++) {
      const int v = q[i];
      for (auto& e : g[static_cast<std::size_t>(v)]) {
        if (e.cap == Cap(0) || level[static_cast<std::size_t>(e.to)] >= 0) continue;
        level[static_cast<std::size_t>(e.to)] = level[static_cast<std::size_t>(v)] + 1;
        if (e.to == t) return true;
        q.push_back(e.to);
      }
    }
    return false;
  }
  // t から逆辺を辿って s へ（ACL と同じ向き）
  Cap dfs(int v, int s, Cap up) {
    if (v == s) return up;
    Cap res(0);
    const int lv = level[static_cast<std::size_t>(v)];
    auto& adj = g[static_cast<std::size_t>(v)];
    for (int& i = iter[static_cast<std::size_t>(v)]; i < static_cast<int>(adj.size()); i++) {
      E& e = adj[static_cast<std::size_t>(i)];
      E& r = g[static_cast<std::size_t>(e.to)][static_cast<std::size_t>(e.rev)];
      if (lv <= level[static_cast<std::size_t>(e.to)] || r.cap == Cap(0)) continue;
      const Cap d = dfs(e.to, s, std::min(up - res, r.cap));
      if (d <= Cap(0)) continue;
      e.cap += d;
      r.cap -= d;
      res += d;
      if (res == up) return res;
    }
    level[static_cast<std::size_t>(v)] = n;
    return res;
  }
  /// s から t へ（limit まで）流し、追加で流した量を返す。O(n² m)
  Cap flow(int s, int t, Cap limit = std::numeric_limits<Cap>::max()) {
    assert(0 <= s && s < n && 0 <= t && t < n && s != t);
    Cap total(0);
    while (total < limit && bfs(s, t)) {
      iter.assign(static_cast<std::size_t>(n), 0);
      while (total < limit) {
        const Cap f = dfs(t, s, limit - total);
        if (f == Cap(0)) break;
        total += f;
      }
    }
    return total;
  }
  /// 直前の flow の後に s から残余グラフで届く頂点（最小カットの s 側）を返す。O(n + m)
  std::vector<bool> min_cut(int s) const {
    std::vector<bool> vis(static_cast<std::size_t>(n), false);
    std::vector<int> q{s};
    vis[static_cast<std::size_t>(s)] = true;
    for (std::size_t i = 0; i < q.size(); i++) {
      for (auto& e : g[static_cast<std::size_t>(q[i])]) {
        if (e.cap != Cap(0) && !vis[static_cast<std::size_t>(e.to)]) {
          vis[static_cast<std::size_t>(e.to)] = true;
          q.push_back(e.to);
        }
      }
    }
    return vis;
  }
};

/// 最小費用流（負の費用の辺も可）
template <typename Cap = long long, typename Cost = long long>
struct MinCostFlow {
  struct E {
    int to, rev;
    Cap cap;
    Cost cost;
  };
  /// 辺の情報 {from, to, cap, flow, cost}
  struct EdgeInfo {
    int from, to;
    Cap cap, flow;
    Cost cost;
  };
  int n;
  std::vector<std::vector<E>> g;
  std::vector<std::pair<int, int>> pos;
  bool negative = false;

  /// n 頂点で作る
  explicit MinCostFlow(int n_ = 0) : n(n_), g(static_cast<std::size_t>(n_)) {}
  /// 容量 cap・単価 cost の辺 from → to を加え、辺番号を返す。O(1)
  int add_edge(int from, int to, Cap cap, Cost cost) {
    assert(0 <= from && from < n && 0 <= to && to < n && Cap(0) <= cap);
    if (cost < Cost(0)) negative = true;
    const int id = static_cast<int>(pos.size());
    pos.push_back({from, static_cast<int>(g[static_cast<std::size_t>(from)].size())});
    const int fi = static_cast<int>(g[static_cast<std::size_t>(from)].size());
    int ti = static_cast<int>(g[static_cast<std::size_t>(to)].size());
    if (from == to) ti++;
    g[static_cast<std::size_t>(from)].push_back(E{to, ti, cap, cost});
    g[static_cast<std::size_t>(to)].push_back(E{from, fi, Cap(0), -cost});
    return id;
  }
  /// 辺 i の情報を返す。O(1)
  EdgeInfo get_edge(int i) const {
    auto [v, k] = pos[static_cast<std::size_t>(i)];
    const E& e = g[static_cast<std::size_t>(v)][static_cast<std::size_t>(k)];
    const E& r = g[static_cast<std::size_t>(e.to)][static_cast<std::size_t>(e.rev)];
    return EdgeInfo{v, e.to, e.cap + r.cap, r.cap, e.cost};
  }
  /// 全辺の情報を返す。O(m)
  std::vector<EdgeInfo> edges() const {
    std::vector<EdgeInfo> r;
    for (std::size_t i = 0; i < pos.size(); i++) r.push_back(get_edge(static_cast<int>(i)));
    return r;
  }

  /// 流量と費用の折れ点列（先頭 {0, 0}）を返す。O(F (n + m) log m)
  std::vector<std::pair<Cap, Cost>> slope(int s, int t, Cap limit = std::numeric_limits<Cap>::max()) {
    assert(0 <= s && s < n && 0 <= t && t < n && s != t);
    const std::size_t N = static_cast<std::size_t>(n);
    const Cost INF = std::numeric_limits<Cost>::max();
    std::vector<Cost> dual(N, Cost(0)), dist(N);
    std::vector<int> pv(N), pe(N);
    std::vector<char> vis(N);
    if (negative) {  // 正の容量の辺だけで s からの最短距離（負閉路なし）
      std::vector<Cost> d(N, INF);
      d[static_cast<std::size_t>(s)] = Cost(0);
      for (int it = 0;; it++) {
        bool upd = false;
        for (int v = 0; v < n; v++) {
          if (d[static_cast<std::size_t>(v)] == INF) continue;
          for (auto& e : g[static_cast<std::size_t>(v)]) {
            if (e.cap == Cap(0)) continue;
            const Cost nd = d[static_cast<std::size_t>(v)] + e.cost;
            if (nd < d[static_cast<std::size_t>(e.to)]) d[static_cast<std::size_t>(e.to)] = nd, upd = true;
          }
        }
        if (!upd) break;
        assert(it < n);  // 負閉路
      }
      for (std::size_t v = 0; v < N; v++) dual[v] = d[v] == INF ? Cost(0) : d[v];  // 被約費用 cost - dual[to] + dual[from] >= 0
    }
    using P = std::pair<Cost, int>;
    auto dual_ref = [&]() {
      std::fill(dist.begin(), dist.end(), INF);
      std::fill(vis.begin(), vis.end(), 0);
      std::priority_queue<P, std::vector<P>, std::greater<P>> pq;
      dist[static_cast<std::size_t>(s)] = Cost(0);
      pq.push({Cost(0), s});
      while (!pq.empty()) {
        const int v = pq.top().second;
        pq.pop();
        if (vis[static_cast<std::size_t>(v)]) continue;
        vis[static_cast<std::size_t>(v)] = 1;
        if (v == t) break;
        const auto& adj = g[static_cast<std::size_t>(v)];
        for (std::size_t i = 0; i < adj.size(); i++) {
          const E& e = adj[i];
          if (e.cap == Cap(0) || vis[static_cast<std::size_t>(e.to)]) continue;
          const Cost c = e.cost - dual[static_cast<std::size_t>(e.to)] + dual[static_cast<std::size_t>(v)];
          if (dist[static_cast<std::size_t>(e.to)] - dist[static_cast<std::size_t>(v)] > c) {
            dist[static_cast<std::size_t>(e.to)] = dist[static_cast<std::size_t>(v)] + c;
            pv[static_cast<std::size_t>(e.to)] = v;
            pe[static_cast<std::size_t>(e.to)] = static_cast<int>(i);
            pq.push({dist[static_cast<std::size_t>(e.to)], e.to});
          }
        }
      }
      if (!vis[static_cast<std::size_t>(t)]) return false;
      for (std::size_t v = 0; v < N; v++) {
        if (vis[v]) dual[v] -= dist[static_cast<std::size_t>(t)] - dist[v];
      }
      return true;
    };
    Cap flow(0);
    Cost cost(0);
    std::optional<Cost> prev;
    std::vector<std::pair<Cap, Cost>> res{{Cap(0), Cost(0)}};
    while (flow < limit) {
      if (!dual_ref()) break;
      Cap c = limit - flow;
      for (int v = t; v != s; v = pv[static_cast<std::size_t>(v)]) {
        c = std::min(c, g[static_cast<std::size_t>(pv[static_cast<std::size_t>(v)])][static_cast<std::size_t>(pe[static_cast<std::size_t>(v)])].cap);
      }
      for (int v = t; v != s; v = pv[static_cast<std::size_t>(v)]) {
        E& e = g[static_cast<std::size_t>(pv[static_cast<std::size_t>(v)])][static_cast<std::size_t>(pe[static_cast<std::size_t>(v)])];
        e.cap -= c;
        g[static_cast<std::size_t>(v)][static_cast<std::size_t>(e.rev)].cap += c;
      }
      const Cost d = dual[static_cast<std::size_t>(t)] - dual[static_cast<std::size_t>(s)];
      flow += c;
      cost += static_cast<Cost>(c) * d;
      if (prev && *prev == d) res.pop_back();
      res.push_back({flow, cost});
      prev = d;
    }
    return res;
  }
  /// s から t へ limit まで流し {流量, 費用} を返す。O(F (n + m) log m)
  std::pair<Cap, Cost> flow(int s, int t, Cap limit = std::numeric_limits<Cap>::max()) { return slope(s, t, limit).back(); }
  /// 流量ちょうど f の最小費用を返す（流せなければ nullopt）。O(F (n + m) log m)
  std::optional<Cost> exact(int s, int t, Cap f) {
    auto r = flow(s, t, f);
    if (r.first < f) return std::nullopt;
    return r.second;
  }
};

/// 流量の下限・上限つきフロー
template <typename Cap = long long>
struct BoundedFlow {
  int n;
  std::vector<std::tuple<int, int, Cap, Cap>> es;  // {u, v, lo, hi}
  std::vector<Cap> flows;

  /// n 頂点で作る
  explicit BoundedFlow(int n_) : n(n_) {}
  /// 流量が [lo, hi] の辺 u → v を加え、辺番号を返す。O(1)
  int add_edge(int u, int v, Cap lo, Cap hi) {
    assert(Cap(0) <= lo && lo <= hi);
    es.push_back({u, v, lo, hi});
    return static_cast<int>(es.size()) - 1;
  }
  /// 辺 i の流量を返す。O(1)
  Cap flow_of(int i) const { return flows[static_cast<std::size_t>(i)]; }

  // s, t >= 0 なら t→s に容量無限の辺を足して循環として判定し、その後 s→t に増やす
  std::optional<Cap> run(int s, int t) {
    MaxFlow<Cap> f(n + 2);
    const int S = n, T = n + 1;
    std::vector<Cap> excess(static_cast<std::size_t>(n), Cap(0));
    std::vector<int> ids;
    for (auto& [u, v, lo, hi] : es) {
      ids.push_back(f.add_edge(u, v, hi - lo));
      excess[static_cast<std::size_t>(v)] += lo;
      excess[static_cast<std::size_t>(u)] -= lo;
    }
    Cap need(0);
    for (int v = 0; v < n; v++) {
      const Cap x = excess[static_cast<std::size_t>(v)];
      if (x > Cap(0)) f.add_edge(S, v, x), need += x;
      if (x < Cap(0)) f.add_edge(v, T, -x);
    }
    int back = -1, fwd = -1;
    if (s >= 0) {  // 正負どちらの流量も許すよう両向きに容量無限の辺を置く
      back = f.add_edge(t, s, std::numeric_limits<Cap>::max() / 4);
      fwd = f.add_edge(s, t, std::numeric_limits<Cap>::max() / 4);
    }
    if (f.flow(S, T) != need) return std::nullopt;
    Cap res(0);
    if (s >= 0) {
      res = f.get_edge(back).flow - f.get_edge(fwd).flow;
      f.change_edge(back, Cap(0), Cap(0));
      f.change_edge(fwd, Cap(0), Cap(0));
      res += f.flow(s, t);
    }
    flows.assign(es.size(), Cap(0));
    for (std::size_t i = 0; i < es.size(); i++) flows[i] = std::get<2>(es[i]) + f.get_edge(ids[i]).flow;
    return res;
  }
  /// 全辺の制約を満たす循環流があるか。最大流 1 回
  bool circulation() { return run(-1, -1).has_value(); }
  /// 制約を満たす s → t 最大流量を返す（不可能なら nullopt）。最大流 2 回
  std::optional<Cap> max_flow(int s, int t) {
    assert(0 <= s && s < n && 0 <= t && t < n && s != t);
    return run(s, t);
  }
};

/// 燃やす埋める問題（2 値変数の費用最小化を最小カットで解く）
struct ProjectSelection {
  int n;
  long long base = 0;
  std::vector<std::tuple<int, int, long long>> es;  // {from, to, cap}。n が始点、n+1 が終点

  /// 変数 n 個で作る
  explicit ProjectSelection(int n_) : n(n_) {}
  // x_i = 1 なら費用 a（a は負でもよい）
  /// x_i = 1 のとき費用 a を加える。O(1)
  void add_linear(int i, long long a) {
    if (a >= 0) {
      es.push_back({n, i, a});  // i が終点側（x_i = 1）で切れる
    } else {
      base += a;
      es.push_back({i, n + 1, -a});  // x_i = 0 で -a
    }
  }
  /// x_i = 0 なら c0、1 なら c1 の費用を加える。O(1)
  void add_unary(int i, long long c0, long long c1) {
    base += c0;
    add_linear(i, c1 - c0);
  }
  /// x_i == a かつ x_j == b なら費用 c（>= 0、a != b）を加える。O(1)
  void add_if(int i, int a, int j, int b, long long c) {
    assert(a != b && c >= 0);
    if (a == 0) es.push_back({i, j, c});
    else es.push_back({j, i, c});
  }
  /// (x_i, x_j) ごとの費用を加える（c01 + c10 >= c00 + c11）。O(1)
  void add_pair(int i, int j, long long c00, long long c01, long long c10, long long c11) {
    const long long w = c01 + c10 - c00 - c11;
    assert(w >= 0);
    base += c00;
    add_linear(i, c10 - c00);
    add_linear(j, c11 - c10);
    if (w > 0) es.push_back({i, j, w});
  }
  /// {最小費用, 割当} を返す。最大流 1 回
  std::pair<long long, std::vector<int>> solve() const {
    MaxFlow<long long> f(n + 2);
    for (auto& [u, v, c] : es) f.add_edge(u, v, c);
    const long long cut = f.flow(n, n + 1);
    auto side = f.min_cut(n);
    std::vector<int> x(static_cast<std::size_t>(n));
    for (int i = 0; i < n; i++) x[static_cast<std::size_t>(i)] = side[static_cast<std::size_t>(i)] ? 0 : 1;
    return {base + cut, x};
  }
};

/// 重み行列の無向大域最小カット {重み, 片側の頂点} を返す。O(n³)
template <typename T>
std::pair<T, std::vector<int>> stoer_wagner(std::vector<std::vector<T>> w) {
  const std::size_t n = w.size();
  assert(n >= 2);
  std::vector<std::vector<int>> members(n);
  for (std::size_t i = 0; i < n; i++) members[i] = {static_cast<int>(i)};
  std::vector<std::size_t> alive(n);
  for (std::size_t i = 0; i < n; i++) alive[i] = i;
  std::optional<T> best;
  std::vector<int> best_side;
  while (alive.size() > 1) {
    const std::size_t k = alive.size();
    std::vector<T> key(k, T(0));
    std::vector<char> used(k, 0);
    std::size_t prev = 0, last = 0;
    for (std::size_t it = 0; it < k; it++) {
      std::size_t sel = k;
      for (std::size_t i = 0; i < k; i++) {
        if (!used[i] && (sel == k || key[sel] < key[i])) sel = i;
      }
      used[sel] = 1;
      prev = last;
      last = sel;
      if (it + 1 == k) {
        if (!best || key[sel] < *best) {
          best = key[sel];
          best_side = members[alive[sel]];
        }
        break;
      }
      for (std::size_t i = 0; i < k; i++) {
        if (!used[i]) key[i] += w[alive[sel]][alive[i]];
      }
    }
    // last を prev に併合
    const std::size_t a = alive[prev], b = alive[last];
    for (std::size_t i = 0; i < n; i++) {
      w[a][i] += w[b][i];
      w[i][a] = w[a][i];
    }
    members[a].insert(members[a].end(), members[b].begin(), members[b].end());
    alive.erase(alive.begin() + static_cast<std::ptrdiff_t>(last));
  }
  std::sort(best_side.begin(), best_side.end());
  return {*best, best_side};
}

/// Gomory-Hu 木（全点対の最小カット）
template <typename Cap = long long>
struct GomoryHuTree {
  int n;
  std::vector<int> parent;
  std::vector<Cap> weight;

  /// n 頂点と無向辺 {u, v, cap} から作る。最大流 n − 1 回
  GomoryHuTree(int n_, const std::vector<std::tuple<int, int, Cap>>& edges)
      : n(n_), parent(static_cast<std::size_t>(n_), 0), weight(static_cast<std::size_t>(n_), Cap(0)) {
    if (n > 0) parent[0] = -1;
    for (int s = 1; s < n; s++) {
      MaxFlow<Cap> f(n);
      for (auto& [u, v, c] : edges) {
        f.add_edge(u, v, c);
        f.add_edge(v, u, c);
      }
      const int t = parent[static_cast<std::size_t>(s)];
      weight[static_cast<std::size_t>(s)] = f.flow(s, t);
      auto side = f.min_cut(s);
      for (int v = s + 1; v < n; v++) {
        if (side[static_cast<std::size_t>(v)] && parent[static_cast<std::size_t>(v)] == t) parent[static_cast<std::size_t>(v)] = s;
      }
    }
  }
  /// u と v の最小カットの値を返す。O(n)
  Cap min_cut(int u, int v) const {
    assert(u != v);
    auto dep = [&](int x) {
      int d = 0;
      for (int y = x; parent[static_cast<std::size_t>(y)] >= 0; y = parent[static_cast<std::size_t>(y)]) d++;
      return d;
    };
    int du = dep(u), dv = dep(v);
    std::optional<Cap> res;
    auto take = [&](int x) {
      const Cap w = weight[static_cast<std::size_t>(x)];
      if (!res || w < *res) res = w;
    };
    while (du > dv) take(u), u = parent[static_cast<std::size_t>(u)], du--;
    while (dv > du) take(v), v = parent[static_cast<std::size_t>(v)], dv--;
    while (u != v) {
      take(u), take(v);
      u = parent[static_cast<std::size_t>(u)];
      v = parent[static_cast<std::size_t>(v)];
    }
    return *res;
  }
};

}  // namespace amentorimaru
// END cpp/include/graph/flow.hpp
