#pragma once
// BEGIN https://github.com/amentorimaru/library/blob/main/cpp/include/graph/matching.hpp

// FLOW-08 二部最大マッチング / FLOW-09 二部グラフの最小頂点被覆 / FLOW-10 一般グラフ最大マッチング
// FLOW-11 重み付き一般マッチング / FLOW-12 割当問題（Hungarian 法） / FLOW-13 安定マッチング
// FLOW-14 DAG 最小パス被覆 / FLOW-15 二部辺彩色
//
// - BipartiteMatching bm(L, R)  add_edge(l, r)。solve() は最大マッチングの大きさ（Hopcroft–Karp、O(m √n)）。
//   match_l[l]・match_r[r]（無ければ -1）、pairs() は {l, r} の列。
//   min_vertex_cover() は solve() 後の最小頂点被覆 {左の頂点, 右の頂点}（König の定理、O(n + m)）
// - general_matching(n, edges)  一般グラフの最大マッチング（Edmonds の花、O(n³)）。mate[v]（無ければ -1）
// - WeightedMatching wm(n)  add_edge(u, v, w)（w は正の整数、多重辺は最大のみ）。solve() は最大重みマッチングの
//   {重みの和, mate}（大きさ最大とは限らない）。重み付き花アルゴリズム O(n³)、表は (2n)² 個
// - hungarian(a)  n 行 m 列（n <= m）の費用表で各行に相異なる列を割り当てる最小費用 {費用, 行ごとの列}。O(n² m)
// - stable_matching(pa, pb)  pa[i] は左 i の右への希望順（全員）、pb[j] は右 j の左への希望順。
//   左から申し込む Gale–Shapley で左に最適な安定マッチング（左 i の相手）。O(n²)
// - dag_path_cover(g)  DAG の頂点を最小個数の頂点素な道に分ける。道ごとの頂点列。二部マッチング O(m √n)
// - bipartite_edge_coloring(L, R, edges)  二部グラフ（多重辺可）の辺を最大次数 Δ 色で塗る。辺ごとの色 0..Δ-1。
//   交互道の付け替えで O(m (n + Δ))

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <deque>
#include <limits>
#include <utility>
#include <vector>

#include "../data_structure/hash_table.hpp"
#include "graph.hpp"

namespace amentorimaru {

/// 二部グラフの最大マッチング（Hopcroft–Karp）
struct BipartiteMatching {
  int L, R;
  std::vector<std::vector<int>> g;
  /// 左の相手 match_l・右の相手 match_r（無ければ −1）
  std::vector<int> match_l, match_r, dist;

  /// 左 l 頂点・右 r 頂点で作る
  BipartiteMatching(int l, int r)
      : L(l), R(r), g(static_cast<std::size_t>(l)), match_l(static_cast<std::size_t>(l), -1), match_r(static_cast<std::size_t>(r), -1) {}
  /// 辺 (l, r) を加える。O(1)
  void add_edge(int l, int r) {
    assert(0 <= l && l < L && 0 <= r && r < R);
    g[static_cast<std::size_t>(l)].push_back(r);
  }
  bool bfs() {
    dist.assign(static_cast<std::size_t>(L), -1);
    std::vector<int> q;
    for (int l = 0; l < L; l++) {
      if (match_l[static_cast<std::size_t>(l)] < 0) dist[static_cast<std::size_t>(l)] = 0, q.push_back(l);
    }
    bool found = false;
    for (std::size_t i = 0; i < q.size(); i++) {
      const int l = q[i];
      for (int r : g[static_cast<std::size_t>(l)]) {
        const int m = match_r[static_cast<std::size_t>(r)];
        if (m < 0) {
          found = true;
        } else if (dist[static_cast<std::size_t>(m)] < 0) {
          dist[static_cast<std::size_t>(m)] = dist[static_cast<std::size_t>(l)] + 1;
          q.push_back(m);
        }
      }
    }
    return found;
  }
  bool dfs(int l, std::vector<std::size_t>& it) {
    auto& adj = g[static_cast<std::size_t>(l)];
    for (std::size_t& i = it[static_cast<std::size_t>(l)]; i < adj.size(); i++) {
      const int r = adj[i];
      const int m = match_r[static_cast<std::size_t>(r)];
      if (m < 0 || (dist[static_cast<std::size_t>(m)] == dist[static_cast<std::size_t>(l)] + 1 && dfs(m, it))) {
        match_l[static_cast<std::size_t>(l)] = r;
        match_r[static_cast<std::size_t>(r)] = l;
        i++;
        return true;
      }
    }
    dist[static_cast<std::size_t>(l)] = -1;
    return false;
  }
  /// 最大マッチングの大きさを返す。O(m √n)
  int solve() {
    int res = 0;
    for (int l = 0; l < L; l++) res += match_l[static_cast<std::size_t>(l)] >= 0;
    while (bfs()) {
      std::vector<std::size_t> it(static_cast<std::size_t>(L), 0);
      for (int l = 0; l < L; l++) {
        if (match_l[static_cast<std::size_t>(l)] < 0 && dfs(l, it)) res++;
      }
    }
    return res;
  }
  /// マッチした {l, r} の列を返す。O(L)
  std::vector<std::pair<int, int>> pairs() const {
    std::vector<std::pair<int, int>> r;
    for (int l = 0; l < L; l++) {
      if (match_l[static_cast<std::size_t>(l)] >= 0) r.push_back({l, match_l[static_cast<std::size_t>(l)]});
    }
    return r;
  }
  /// solve() 後の最小頂点被覆 {左の頂点, 右の頂点} を返す。O(n + m)
  std::pair<std::vector<int>, std::vector<int>> min_vertex_cover() const {
    // 未マッチの左から交互道で届く集合 Z。被覆は (左 \ Z) ∪ (右 ∩ Z)
    std::vector<char> zl(static_cast<std::size_t>(L), 0), zr(static_cast<std::size_t>(R), 0);
    std::vector<int> q;
    for (int l = 0; l < L; l++) {
      if (match_l[static_cast<std::size_t>(l)] < 0) zl[static_cast<std::size_t>(l)] = 1, q.push_back(l);
    }
    for (std::size_t i = 0; i < q.size(); i++) {
      for (int r : g[static_cast<std::size_t>(q[i])]) {
        if (zr[static_cast<std::size_t>(r)]) continue;
        zr[static_cast<std::size_t>(r)] = 1;
        const int m = match_r[static_cast<std::size_t>(r)];
        if (m >= 0 && !zl[static_cast<std::size_t>(m)]) zl[static_cast<std::size_t>(m)] = 1, q.push_back(m);
      }
    }
    std::pair<std::vector<int>, std::vector<int>> res;
    for (int l = 0; l < L; l++) {
      if (!zl[static_cast<std::size_t>(l)]) res.first.push_back(l);
    }
    for (int r = 0; r < R; r++) {
      if (zr[static_cast<std::size_t>(r)]) res.second.push_back(r);
    }
    return res;
  }
};

/// 一般グラフの最大マッチングの相手 mate を返す（無ければ −1）。O(n³)
inline std::vector<int> general_matching(int n, const std::vector<std::pair<int, int>>& edges) {
  const std::size_t N = static_cast<std::size_t>(n);
  std::vector<std::vector<int>> g(N);
  for (auto [u, v] : edges) {
    if (u == v) continue;
    g[static_cast<std::size_t>(u)].push_back(v);
    g[static_cast<std::size_t>(v)].push_back(u);
  }
  std::vector<int> match(N, -1), p(N), base(N);
  std::vector<char> used(N), blossom(N);
  // 貪欲な初期解
  for (std::size_t v = 0; v < N; v++) {
    if (match[v] >= 0) continue;
    for (int u : g[v]) {
      if (match[static_cast<std::size_t>(u)] < 0) {
        match[v] = u;
        match[static_cast<std::size_t>(u)] = static_cast<int>(v);
        break;
      }
    }
  }
  auto lca = [&](int a, int b) {
    std::vector<char> seen(N, 0);
    while (true) {
      a = base[static_cast<std::size_t>(a)];
      seen[static_cast<std::size_t>(a)] = 1;
      if (match[static_cast<std::size_t>(a)] < 0) break;
      a = p[static_cast<std::size_t>(match[static_cast<std::size_t>(a)])];
    }
    while (true) {
      b = base[static_cast<std::size_t>(b)];
      if (seen[static_cast<std::size_t>(b)]) return b;
      b = p[static_cast<std::size_t>(match[static_cast<std::size_t>(b)])];
    }
  };
  auto mark_path = [&](int v, int b, int child) {
    while (base[static_cast<std::size_t>(v)] != b) {
      blossom[static_cast<std::size_t>(base[static_cast<std::size_t>(v)])] = 1;
      blossom[static_cast<std::size_t>(base[static_cast<std::size_t>(match[static_cast<std::size_t>(v)])])] = 1;
      p[static_cast<std::size_t>(v)] = child;
      child = match[static_cast<std::size_t>(v)];
      v = p[static_cast<std::size_t>(match[static_cast<std::size_t>(v)])];
    }
  };
  auto find_path = [&](int root) {
    std::fill(used.begin(), used.end(), 0);
    std::fill(p.begin(), p.end(), -1);
    for (std::size_t i = 0; i < N; i++) base[i] = static_cast<int>(i);
    used[static_cast<std::size_t>(root)] = 1;
    std::deque<int> q{root};
    while (!q.empty()) {
      const int v = q.front();
      q.pop_front();
      for (int to : g[static_cast<std::size_t>(v)]) {
        if (base[static_cast<std::size_t>(v)] == base[static_cast<std::size_t>(to)] || match[static_cast<std::size_t>(v)] == to) continue;
        if (to == root || (match[static_cast<std::size_t>(to)] >= 0 && p[static_cast<std::size_t>(match[static_cast<std::size_t>(to)])] >= 0)) {
          const int cur = lca(v, to);
          std::fill(blossom.begin(), blossom.end(), 0);
          mark_path(v, cur, to);
          mark_path(to, cur, v);
          for (std::size_t i = 0; i < N; i++) {
            if (blossom[static_cast<std::size_t>(base[i])]) {
              base[i] = cur;
              if (!used[i]) used[i] = 1, q.push_back(static_cast<int>(i));
            }
          }
        } else if (p[static_cast<std::size_t>(to)] < 0) {
          p[static_cast<std::size_t>(to)] = v;
          if (match[static_cast<std::size_t>(to)] < 0) return to;
          const int to2 = match[static_cast<std::size_t>(to)];
          used[static_cast<std::size_t>(to2)] = 1;
          q.push_back(to2);
        }
      }
    }
    return -1;
  };
  for (int v = 0; v < n; v++) {
    if (match[static_cast<std::size_t>(v)] >= 0) continue;
    int u = find_path(v);
    while (u >= 0) {
      const int pv = p[static_cast<std::size_t>(u)], ppv = match[static_cast<std::size_t>(pv)];
      match[static_cast<std::size_t>(u)] = pv;
      match[static_cast<std::size_t>(pv)] = u;
      u = ppv;
    }
  }
  return match;
}

/// 一般グラフの最大重みマッチング
struct WeightedMatching {
  // 頂点は内部で 1..n、花は n+1..2n。g[u][v] = {u, v, w}（w = 0 は辺なし）
  struct E {
    int u, v;
    long long w;
  };
  int n, nx = 0;
  std::vector<std::vector<E>> g;
  std::vector<long long> lab;
  std::vector<int> match, slack, st, pa, S, vis;
  std::vector<std::vector<int>> flower_from, flower;
  std::deque<int> q;
  int vis_t = 0;

  /// n 頂点で作る。O(n²)
  explicit WeightedMatching(int n_) : n(n_) {
    const std::size_t M = 2 * static_cast<std::size_t>(n) + 1;
    g.assign(M, std::vector<E>(M));
    for (std::size_t u = 0; u < M; u++)
      for (std::size_t v = 0; v < M; v++) g[u][v] = E{static_cast<int>(u), static_cast<int>(v), 0};
    lab.assign(M, 0);
    match.assign(M, 0);
    slack.assign(M, 0);
    st.assign(M, 0);
    pa.assign(M, 0);
    S.assign(M, 0);
    vis.assign(M, 0);
    flower_from.assign(M, std::vector<int>(static_cast<std::size_t>(n) + 1, 0));
    flower.assign(M, {});
  }
  /// 重み w（正の整数）の辺を加える。O(1)
  void add_edge(int u, int v, long long w) {
    assert(0 <= u && u < n && 0 <= v && v < n);
    if (u == v || w <= 0) return;
    auto& e = g[static_cast<std::size_t>(u + 1)][static_cast<std::size_t>(v + 1)];
    if (w > e.w) {
      e.w = w;
      g[static_cast<std::size_t>(v + 1)][static_cast<std::size_t>(u + 1)].w = w;
    }
  }
  E& ge(int u, int v) { return g[static_cast<std::size_t>(u)][static_cast<std::size_t>(v)]; }
  long long dist(const E& e) const {
    return lab[static_cast<std::size_t>(e.u)] + lab[static_cast<std::size_t>(e.v)] - g[static_cast<std::size_t>(e.u)][static_cast<std::size_t>(e.v)].w * 2;
  }
  int& at(std::vector<int>& a, int i) { return a[static_cast<std::size_t>(i)]; }
  void update_slack(int u, int x) {
    if (!at(slack, x) || dist(ge(u, x)) < dist(ge(at(slack, x), x))) at(slack, x) = u;
  }
  void set_slack(int x) {
    at(slack, x) = 0;
    for (int u = 1; u <= n; u++) {
      if (ge(u, x).w > 0 && at(st, u) != x && at(S, at(st, u)) == 0) update_slack(u, x);
    }
  }
  void q_push(int x) {
    if (x <= n) {
      q.push_back(x);
    } else {
      for (int y : flower[static_cast<std::size_t>(x)]) q_push(y);
    }
  }
  void set_st(int x, int b) {
    at(st, x) = b;
    if (x > n) {
      for (int y : flower[static_cast<std::size_t>(x)]) set_st(y, b);
    }
  }
  int get_pr(int b, int xr) {
    auto& f = flower[static_cast<std::size_t>(b)];
    const int pr = static_cast<int>(std::find(f.begin(), f.end(), xr) - f.begin());
    if (pr % 2 == 1) {
      std::reverse(f.begin() + 1, f.end());
      return static_cast<int>(f.size()) - pr;
    }
    return pr;
  }
  void set_match(int u, int v) {
    at(match, u) = ge(u, v).v;
    if (u > n) {
      const E e = ge(u, v);
      const int xr = flower_from[static_cast<std::size_t>(u)][static_cast<std::size_t>(e.u)], pr = get_pr(u, xr);
      auto& f = flower[static_cast<std::size_t>(u)];
      for (int i = 0; i < pr; i++) set_match(f[static_cast<std::size_t>(i)], f[static_cast<std::size_t>(i ^ 1)]);
      set_match(xr, v);
      std::rotate(f.begin(), f.begin() + pr, f.end());
    }
  }
  void augment(int u, int v) {
    while (true) {
      const int xnv = at(st, at(match, u));
      set_match(u, v);
      if (!xnv) return;
      set_match(xnv, at(st, at(pa, xnv)));
      u = at(st, at(pa, xnv));
      v = xnv;
    }
  }
  int get_lca(int u, int v) {
    for (++vis_t; u || v; std::swap(u, v)) {
      if (u == 0) continue;
      if (at(vis, u) == vis_t) return u;
      at(vis, u) = vis_t;
      u = at(st, at(match, u));
      if (u) u = at(st, at(pa, u));
    }
    return 0;
  }
  void add_blossom(int u, int lca, int v) {
    int b = n + 1;
    while (b <= nx && at(st, b)) b++;
    if (b > nx) nx++;
    lab[static_cast<std::size_t>(b)] = 0;
    at(S, b) = 0;
    at(match, b) = at(match, lca);
    auto& f = flower[static_cast<std::size_t>(b)];
    f.clear();
    f.push_back(lca);
    for (int x = u, y; x != lca; x = at(st, at(pa, y))) {
      f.push_back(x);
      f.push_back(y = at(st, at(match, x)));
      q_push(y);
    }
    std::reverse(f.begin() + 1, f.end());
    for (int x = v, y; x != lca; x = at(st, at(pa, y))) {
      f.push_back(x);
      f.push_back(y = at(st, at(match, x)));
      q_push(y);
    }
    set_st(b, b);
    for (int x = 1; x <= nx; x++) ge(b, x).w = ge(x, b).w = 0;
    for (int x = 1; x <= n; x++) flower_from[static_cast<std::size_t>(b)][static_cast<std::size_t>(x)] = 0;
    for (int xs : f) {
      for (int x = 1; x <= nx; x++) {
        if (ge(b, x).w == 0 || dist(ge(xs, x)) < dist(ge(b, x))) {
          ge(b, x) = ge(xs, x);
          ge(x, b) = ge(x, xs);
        }
      }
      for (int x = 1; x <= n; x++) {
        if (flower_from[static_cast<std::size_t>(xs)][static_cast<std::size_t>(x)]) flower_from[static_cast<std::size_t>(b)][static_cast<std::size_t>(x)] = xs;
      }
    }
    set_slack(b);
  }
  void expand_blossom(int b) {
    auto& f = flower[static_cast<std::size_t>(b)];
    for (int x : f) set_st(x, x);
    const int xr = flower_from[static_cast<std::size_t>(b)][static_cast<std::size_t>(ge(b, at(pa, b)).u)], pr = get_pr(b, xr);
    for (int i = 0; i < pr; i += 2) {
      const int xs = f[static_cast<std::size_t>(i)], xns = f[static_cast<std::size_t>(i + 1)];
      at(pa, xs) = ge(xns, xs).u;
      at(S, xs) = 1;
      at(S, xns) = 0;
      at(slack, xs) = 0;
      set_slack(xns);
      q_push(xns);
    }
    at(S, xr) = 1;
    at(pa, xr) = at(pa, b);
    for (std::size_t i = static_cast<std::size_t>(pr) + 1; i < f.size(); i++) {
      const int xs = f[i];
      at(S, xs) = -1;
      set_slack(xs);
    }
    at(st, b) = 0;
  }
  bool on_found_edge(const E& e) {
    const int u = at(st, e.u), v = at(st, e.v);
    if (at(S, v) == -1) {
      at(pa, v) = e.u;
      at(S, v) = 1;
      const int nu = at(st, at(match, v));
      at(slack, v) = at(slack, nu) = 0;
      at(S, nu) = 0;
      q_push(nu);
    } else if (at(S, v) == 0) {
      const int lca = get_lca(u, v);
      if (!lca) {
        augment(u, v);
        augment(v, u);
        return true;
      }
      add_blossom(u, lca, v);
    }
    return false;
  }
  bool matching() {
    for (int x = 1; x <= nx; x++) at(S, x) = -1, at(slack, x) = 0;
    q.clear();
    for (int x = 1; x <= nx; x++) {
      if (at(st, x) == x && !at(match, x)) at(pa, x) = 0, at(S, x) = 0, q_push(x);
    }
    if (q.empty()) return false;
    while (true) {
      while (!q.empty()) {
        const int u = q.front();
        q.pop_front();
        if (at(S, at(st, u)) == 1) continue;
        for (int v = 1; v <= n; v++) {
          if (ge(u, v).w > 0 && at(st, u) != at(st, v)) {
            if (dist(ge(u, v)) == 0) {
              if (on_found_edge(ge(u, v))) return true;
            } else {
              update_slack(u, at(st, v));
            }
          }
        }
      }
      long long d = std::numeric_limits<long long>::max() / 4;  // 制約が無いときは次の更新で終了する
      for (int b = n + 1; b <= nx; b++) {
        if (at(st, b) == b && at(S, b) == 1) d = std::min(d, lab[static_cast<std::size_t>(b)] / 2);
      }
      for (int x = 1; x <= nx; x++) {
        if (at(st, x) == x && at(slack, x)) {
          if (at(S, x) == -1) d = std::min(d, dist(ge(at(slack, x), x)));
          else if (at(S, x) == 0) d = std::min(d, dist(ge(at(slack, x), x)) / 2);
        }
      }
      for (int u = 1; u <= n; u++) {
        if (at(S, at(st, u)) == 0) {
          if (lab[static_cast<std::size_t>(u)] <= d) return false;
          lab[static_cast<std::size_t>(u)] -= d;
        } else if (at(S, at(st, u)) == 1) {
          lab[static_cast<std::size_t>(u)] += d;
        }
      }
      for (int b = n + 1; b <= nx; b++) {
        if (at(st, b) == b) {
          if (at(S, at(st, b)) == 0) lab[static_cast<std::size_t>(b)] += d * 2;
          else if (at(S, at(st, b)) == 1) lab[static_cast<std::size_t>(b)] -= d * 2;
        }
      }
      q.clear();
      for (int x = 1; x <= nx; x++) {
        if (at(st, x) == x && at(slack, x) && at(st, at(slack, x)) != x && dist(ge(at(slack, x), x)) == 0) {
          if (on_found_edge(ge(at(slack, x), x))) return true;
        }
      }
      for (int b = n + 1; b <= nx; b++) {
        if (at(st, b) == b && at(S, b) == 1 && lab[static_cast<std::size_t>(b)] == 0) expand_blossom(b);
      }
    }
  }
  /// {重みの和, 相手 mate} を返す。O(n³)
  std::pair<long long, std::vector<int>> solve() {
    for (int u = 1; u <= n; u++) at(match, u) = 0;
    nx = n;
    for (int u = 0; u <= 2 * n; u++) at(st, u) = u <= n ? u : 0, flower[static_cast<std::size_t>(u)].clear();
    long long wmax = 0;
    for (int u = 1; u <= n; u++) {
      for (int v = 1; v <= n; v++) {
        flower_from[static_cast<std::size_t>(u)][static_cast<std::size_t>(v)] = u == v ? u : 0;
        wmax = std::max(wmax, ge(u, v).w);
      }
    }
    for (int u = 1; u <= n; u++) lab[static_cast<std::size_t>(u)] = wmax;
    while (matching()) {
    }
    long long total = 0;
    std::vector<int> mate(static_cast<std::size_t>(n), -1);
    for (int u = 1; u <= n; u++) {
      const int m = at(match, u);
      if (m) {
        mate[static_cast<std::size_t>(u - 1)] = m - 1;
        if (m < u) total += ge(u, m).w;
      }
    }
    return {total, mate};
  }
};

/// n × m（n <= m）の費用表で行ごとに相異なる列を割り当てる最小費用 {費用, 列} を返す。O(n² m)
template <typename T>
std::pair<T, std::vector<int>> hungarian(const std::vector<std::vector<T>>& a) {
  const std::size_t n = a.size();
  if (n == 0) return {T(0), {}};
  const std::size_t m = a[0].size();
  assert(n <= m);
  const T INF = std::numeric_limits<T>::max() / 4;
  // 1 始まり。u・v はポテンシャル、p[j] は列 j に割り当てた行
  std::vector<T> u(n + 1, T(0)), v(m + 1, T(0));
  std::vector<std::size_t> p(m + 1, 0), way(m + 1, 0);
  for (std::size_t i = 1; i <= n; i++) {
    p[0] = i;
    std::size_t j0 = 0;
    std::vector<T> minv(m + 1, INF);
    std::vector<char> used(m + 1, 0);
    do {
      used[j0] = 1;
      const std::size_t i0 = p[j0];
      T delta = INF;
      std::size_t j1 = 0;
      for (std::size_t j = 1; j <= m; j++) {
        if (used[j]) continue;
        const T cur = a[i0 - 1][j - 1] - u[i0] - v[j];
        if (cur < minv[j]) minv[j] = cur, way[j] = j0;
        if (minv[j] < delta) delta = minv[j], j1 = j;
      }
      for (std::size_t j = 0; j <= m; j++) {
        if (used[j]) {
          u[p[j]] += delta;
          v[j] -= delta;
        } else {
          minv[j] -= delta;
        }
      }
      j0 = j1;
    } while (p[j0] != 0);
    do {
      const std::size_t j1 = way[j0];
      p[j0] = p[j1];
      j0 = j1;
    } while (j0);
  }
  std::vector<int> ans(n, -1);
  T cost(0);
  for (std::size_t j = 1; j <= m; j++) {
    if (p[j]) {
      ans[p[j] - 1] = static_cast<int>(j - 1);
      cost += a[p[j] - 1][j - 1];
    }
  }
  return {cost, ans};
}

/// 左に最適な安定マッチング（左 i の相手）を返す。O(n²)
inline std::vector<int> stable_matching(const std::vector<std::vector<int>>& pa, const std::vector<std::vector<int>>& pb) {
  const std::size_t n = pa.size();
  assert(pb.size() == n);
  std::vector<std::vector<int>> rank(n, std::vector<int>(n));
  for (std::size_t j = 0; j < n; j++)
    for (std::size_t k = 0; k < n; k++) rank[j][static_cast<std::size_t>(pb[j][k])] = static_cast<int>(k);
  std::vector<int> ma(n, -1), mb(n, -1);
  std::vector<std::size_t> next(n, 0);
  std::vector<int> free_a;
  for (std::size_t i = n; i-- > 0;) free_a.push_back(static_cast<int>(i));
  while (!free_a.empty()) {
    const int a = free_a.back();
    free_a.pop_back();
    const int b = pa[static_cast<std::size_t>(a)][next[static_cast<std::size_t>(a)]++];
    const int cur = mb[static_cast<std::size_t>(b)];
    if (cur < 0) {
      mb[static_cast<std::size_t>(b)] = a;
      ma[static_cast<std::size_t>(a)] = b;
    } else if (rank[static_cast<std::size_t>(b)][static_cast<std::size_t>(a)] < rank[static_cast<std::size_t>(b)][static_cast<std::size_t>(cur)]) {
      mb[static_cast<std::size_t>(b)] = a;
      ma[static_cast<std::size_t>(a)] = b;
      ma[static_cast<std::size_t>(cur)] = -1;
      free_a.push_back(cur);
    } else {
      free_a.push_back(a);
    }
  }
  return ma;
}

/// DAG の最小パス被覆（道ごとの頂点列）を返す。O(m √n)
template <typename T>
std::vector<std::vector<int>> dag_path_cover(const Graph<T>& g) {
  const int n = g.size();
  BipartiteMatching bm(n, n);
  for (auto& e : g.edges) {
    assert(e.from != e.to);
    bm.add_edge(e.from, e.to);
  }
  bm.solve();
  std::vector<std::vector<int>> res;
  for (int v = 0; v < n; v++) {
    if (bm.match_r[static_cast<std::size_t>(v)] >= 0) continue;  // 道の先頭
    std::vector<int> path;
    for (int x = v; x >= 0; x = bm.match_l[static_cast<std::size_t>(x)]) path.push_back(x);
    res.push_back(std::move(path));
  }
  return res;
}

/// 二部グラフの辺を最大次数 Δ 色で塗り、辺ごとの色を返す。O(m (n + Δ))
inline std::vector<int> bipartite_edge_coloring(int L, int R, const std::vector<std::pair<int, int>>& edges) {
  const std::size_t n = static_cast<std::size_t>(L + R);
  std::vector<int> deg(n, 0);
  for (auto [l, r] : edges) deg[static_cast<std::size_t>(l)]++, deg[static_cast<std::size_t>(L + r)]++;
  std::vector<HashMap<int, int>> at(n);  // 頂点 → 色 → 辺
  std::vector<int> color(edges.size(), -1);
  auto other = [&](std::size_t e, int v) {
    const int a = edges[e].first, b = L + edges[e].second;
    return v == a ? b : a;
  };
  auto free_color = [&](int v) {
    int c = 0;
    while (at[static_cast<std::size_t>(v)].contains(c)) c++;
    return c;
  };
  for (std::size_t e = 0; e < edges.size(); e++) {
    const int u = edges[e].first, v = L + edges[e].second;
    const int a = free_color(u), b = free_color(v);
    if (!at[static_cast<std::size_t>(v)].contains(a)) {
      color[e] = a;
    } else {
      // v から色 a, b の交互道を辿って入れ替える（二部なので u には届かない）
      std::vector<std::size_t> path;
      int x = v, c = a;
      while (true) {
        const int* p = at[static_cast<std::size_t>(x)].find(c);
        if (!p) break;
        const std::size_t f = static_cast<std::size_t>(*p);
        path.push_back(f);
        x = other(f, x);
        c = c == a ? b : a;
      }
      for (std::size_t f : path) {
        const int s = edges[f].first, t = L + edges[f].second;
        at[static_cast<std::size_t>(s)].erase(color[f]);
        at[static_cast<std::size_t>(t)].erase(color[f]);
      }
      for (std::size_t f : path) {
        const int s = edges[f].first, t = L + edges[f].second;
        color[f] = color[f] == a ? b : a;
        at[static_cast<std::size_t>(s)][color[f]] = static_cast<int>(f);
        at[static_cast<std::size_t>(t)][color[f]] = static_cast<int>(f);
      }
      color[e] = a;
    }
    at[static_cast<std::size_t>(u)][color[e]] = static_cast<int>(e);
    at[static_cast<std::size_t>(v)][color[e]] = static_cast<int>(e);
  }
  return color;
}

}  // namespace amentorimaru
// END cpp/include/graph/matching.hpp
