#pragma once
// BEGIN https://github.com/amentorimaru/library/blob/main/cpp/include/graph/mst_extra.hpp

// MST-02 Prim 法 / MST-03 Borůvka 法 / MST-04 Manhattan MST / MST-05 有向最小全域木
// MST-06 全域木の個数 / MST-07 Steiner 木
//
// - prim(w)  連結な無向グラフの重み行列 w（w[i][j] = w[j][i]、辺が無ければ infinity<T>()）。
//   {cost, parent（根 0 は -1）}。O(n²)
// - boruvka(n, edges)  kruskal と同じ入出力（SpanningForest、edges は採用辺の ID。費用が同じ辺は ID の小さい方を優先）。
//   O((n + m) log n)
// - manhattan_mst(xs, ys)  平面上の点の L1 距離での最小全域木。{cost, edges（点の番号の組 n-1 個）}。O(n log n)
// - directed_mst(n, edges, root)  有向辺 Edge{from, to, cost, id} で root から全点へ届く最小費用の有向全域木。
//   {cost, parent（各頂点の親、root は -1）, parent_edge（採用辺 ID、root は -1）}。届かない点があれば std::nullopt。
//   skew heap と巻き戻し可能 union-find による Tarjan 法で O(m log n)
// - count_spanning_trees(n, edges, mod)  無向多重グラフ（自己ループは無視）の全域木の個数 mod 素数 mod。
//   count_arborescences(n, edges, root, mod)  root から各点へ向かう有向全域木の個数。
//   edges は {u, v} の組。行列木定理と mod 上の行列式で O(n³ + m)
// - steiner_tree(g, terminals)  非負費用の無向グラフで terminals（k 個）を全てつなぐ最小費用。つなげなければ -1。
//   O(3^k n + 2^k (n + m) log m)
// 型の既定: PrimResult・DirectedMst の型を省略すると long long。count_spanning_trees・count_arborescences の mod を省略すると 998244353。

#include <algorithm>
#include <array>
#include <cassert>
#include <cstddef>
#include <functional>
#include <map>
#include <numeric>
#include <optional>
#include <queue>
#include <utility>
#include <vector>

#include "../base/base.hpp"
#include "dsu.hpp"
#include "graph.hpp"
#include "mst.hpp"

namespace amentorimaru {

/// Prim 法の結果（cost と親 parent）
template <typename T = long long>
struct PrimResult {
  T cost{};
  std::vector<int> parent;
};

/// 重み行列の最小全域木を返す（Prim 法）。O(n²)
template <typename T>
PrimResult<T> prim(const std::vector<std::vector<T>>& w) {
  const std::size_t n = w.size();
  PrimResult<T> r;
  r.parent.assign(n, -1);
  if (n == 0) return r;
  std::vector<T> best(n, infinity<T>());
  std::vector<char> used(n, 0);
  best[0] = T{};
  for (std::size_t it = 0; it < n; it++) {
    std::size_t v = n;
    for (std::size_t i = 0; i < n; i++) {
      if (!used[i] && (v == n || best[i] < best[v])) v = i;
    }
    assert(best[v] != infinity<T>());  // 連結
    used[v] = 1;
    r.cost += best[v];
    for (std::size_t u = 0; u < n; u++) {
      if (!used[u] && w[v][u] < best[u]) {
        best[u] = w[v][u];
        r.parent[u] = static_cast<int>(v);
      }
    }
  }
  return r;
}

/// 最小全域森を返す（Borůvka 法）。O((n + m) log n)
template <typename T>
SpanningForest<T> boruvka(int n, const std::vector<Edge<T>>& edges) {
  DSU d(n);
  SpanningForest<T> res;
  const std::size_t un = static_cast<std::size_t>(n);
  // (費用, 位置) の辞書順で比べる
  auto better = [&](int a, int b) {
    const auto& x = edges[static_cast<std::size_t>(a)];
    const auto& y = edges[static_cast<std::size_t>(b)];
    return x.cost < y.cost || (!(y.cost < x.cost) && a < b);
  };
  while (true) {
    std::vector<int> cheapest(un, -1);
    for (std::size_t i = 0; i < edges.size(); i++) {
      const int a = d.leader(edges[i].from), b = d.leader(edges[i].to);
      if (a == b) continue;
      for (int c : {a, b}) {
        int& cur = cheapest[static_cast<std::size_t>(c)];
        if (cur < 0 || better(static_cast<int>(i), cur)) cur = static_cast<int>(i);
      }
    }
    bool any = false;
    for (std::size_t c = 0; c < un; c++) {
      const int i = cheapest[c];
      if (i < 0) continue;
      const auto& e = edges[static_cast<std::size_t>(i)];
      if (!d.same(e.from, e.to)) {
        d.merge(e.from, e.to);
        res.cost += e.cost;
        res.edges.push_back(e.id);
        any = true;
      }
    }
    if (!any) break;
  }
  return res;
}

/// 平面上の点の L1 距離での最小全域木 {費用, 辺} を返す。O(n log n)
template <typename T>
std::pair<T, std::vector<std::pair<int, int>>> manhattan_mst(const std::vector<T>& xs, const std::vector<T>& ys) {
  const std::size_t n = xs.size();
  assert(ys.size() == n);
  std::vector<T> x(xs), y(ys);
  std::vector<int> id(n);
  std::vector<Edge<T>> cand;
  // 4 通りの座標変換それぞれで、各点から一方の 45° 領域で最も近い点だけを候補にする
  for (int k = 0; k < 4; k++) {
    std::iota(id.begin(), id.end(), 0);
    std::sort(id.begin(), id.end(), [&](int i, int j) {
      return x[static_cast<std::size_t>(i)] + y[static_cast<std::size_t>(i)] < x[static_cast<std::size_t>(j)] + y[static_cast<std::size_t>(j)];
    });
    std::map<T, int> sweep;  // キーは -y
    for (int i : id) {
      const std::size_t a = static_cast<std::size_t>(i);
      for (auto it = sweep.lower_bound(-y[a]); it != sweep.end(); sweep.erase(it++)) {
        const std::size_t b = static_cast<std::size_t>(it->second);
        const T dx = x[a] - x[b], dy = y[a] - y[b];
        if (dy > dx) break;
        cand.push_back(Edge<T>{i, it->second, dx + dy, static_cast<int>(cand.size())});
      }
      sweep[-y[a]] = i;
    }
    for (std::size_t i = 0; i < n; i++) {
      if (k & 1) x[i] = -x[i];
      else std::swap(x[i], y[i]);
    }
  }
  auto f = kruskal(static_cast<int>(n), cand);
  std::vector<std::pair<int, int>> es;
  for (int e : f.edges) es.push_back({cand[static_cast<std::size_t>(e)].from, cand[static_cast<std::size_t>(e)].to});
  return {f.cost, es};
}

/// 有向最小全域木の結果（cost、親 parent、採用辺 parent_edge）
template <typename T = long long>
struct DirectedMst {
  T cost{};
  std::vector<int> parent, parent_edge;
};

/// root からの有向最小全域木を返す（届かない点があれば nullopt）。O(m log n)
template <typename T>
std::optional<DirectedMst<T>> directed_mst(int n, const std::vector<Edge<T>>& edges, int root) {
  assert(0 <= root && root < n);
  const std::size_t un = static_cast<std::size_t>(n);
  // 遅延加算付き skew heap（節点は辺の位置）
  struct Node {
    int l = -1, r = -1;
    T key{}, lazy{};
    std::size_t e = 0;
  };
  std::vector<Node> h(edges.size());
  auto push = [&](int x) {
    Node& a = h[static_cast<std::size_t>(x)];
    if (a.lazy == T{}) return;
    if (a.l >= 0) h[static_cast<std::size_t>(a.l)].key += a.lazy, h[static_cast<std::size_t>(a.l)].lazy += a.lazy;
    if (a.r >= 0) h[static_cast<std::size_t>(a.r)].key += a.lazy, h[static_cast<std::size_t>(a.r)].lazy += a.lazy;
    a.lazy = T{};
  };
  std::function<int(int, int)> meld = [&](int a, int b) -> int {
    if (a < 0) return b;
    if (b < 0) return a;
    if (h[static_cast<std::size_t>(b)].key < h[static_cast<std::size_t>(a)].key) std::swap(a, b);
    push(a);
    h[static_cast<std::size_t>(a)].r = meld(h[static_cast<std::size_t>(a)].r, b);
    std::swap(h[static_cast<std::size_t>(a)].l, h[static_cast<std::size_t>(a)].r);
    return a;
  };
  std::vector<int> heap(un, -1);
  for (std::size_t i = 0; i < edges.size(); i++) {
    h[i].key = edges[i].cost;
    h[i].e = i;
    heap[static_cast<std::size_t>(edges[i].to)] = meld(heap[static_cast<std::size_t>(edges[i].to)], static_cast<int>(i));
  }
  // 巻き戻し可能 union-find（経路圧縮なし）
  std::vector<int> uf(un, -1);
  std::vector<std::pair<int, int>> hist;
  auto find = [&](int v) {
    while (uf[static_cast<std::size_t>(v)] >= 0) v = uf[static_cast<std::size_t>(v)];
    return v;
  };
  auto join = [&](int a, int b) {
    a = find(a), b = find(b);
    if (a == b) return false;
    if (uf[static_cast<std::size_t>(a)] > uf[static_cast<std::size_t>(b)]) std::swap(a, b);
    hist.push_back({a, uf[static_cast<std::size_t>(a)]});
    hist.push_back({b, uf[static_cast<std::size_t>(b)]});
    uf[static_cast<std::size_t>(a)] += uf[static_cast<std::size_t>(b)];
    uf[static_cast<std::size_t>(b)] = a;
    return true;
  };
  auto rollback = [&](std::size_t t) {
    while (hist.size() > t) {
      uf[static_cast<std::size_t>(hist.back().first)] = hist.back().second;
      hist.pop_back();
    }
  };
  DirectedMst<T> res;
  std::vector<int> seen(un, -1), path(un), in(un, -1);  // in は採用辺の位置
  std::vector<std::size_t> q(un);
  seen[static_cast<std::size_t>(root)] = root;
  struct Cycle {
    int u;
    std::size_t time;
    std::vector<std::size_t> comp;
  };
  std::vector<Cycle> cycs;
  for (int s = 0; s < n; s++) {
    int u = s;
    std::size_t qi = 0;
    while (seen[static_cast<std::size_t>(u)] < 0) {
      int& hp = heap[static_cast<std::size_t>(u)];
      if (hp < 0) return std::nullopt;
      push(hp);
      const std::size_t ei = h[static_cast<std::size_t>(hp)].e;
      const T w = h[static_cast<std::size_t>(hp)].key;
      // 残りの辺の費用から w を引く（この辺を採用した前提での差額）
      const int rest = meld(h[static_cast<std::size_t>(hp)].l, h[static_cast<std::size_t>(hp)].r);
      if (rest >= 0) h[static_cast<std::size_t>(rest)].key -= w, h[static_cast<std::size_t>(rest)].lazy -= w;
      hp = rest;
      q[qi] = ei;
      path[qi++] = u;
      seen[static_cast<std::size_t>(u)] = s;
      res.cost += w;
      u = find(edges[ei].from);
      if (seen[static_cast<std::size_t>(u)] == s) {  // 閉路を縮約
        int cyc = -1;
        const std::size_t end = qi, time = hist.size();
        int x;
        do {
          x = path[--qi];
          cyc = meld(cyc, heap[static_cast<std::size_t>(x)]);
        } while (join(u, x));
        u = find(u);
        heap[static_cast<std::size_t>(u)] = cyc;
        seen[static_cast<std::size_t>(u)] = -1;
        cycs.push_back(Cycle{u, time, std::vector<std::size_t>(q.begin() + static_cast<std::ptrdiff_t>(qi), q.begin() + static_cast<std::ptrdiff_t>(end))});
      }
    }
    for (std::size_t i = 0; i < qi; i++) in[static_cast<std::size_t>(find(edges[q[i]].to))] = static_cast<int>(q[i]);
  }
  for (std::size_t c = cycs.size(); c-- > 0;) {  // 後で作った閉路から順に戻す
    auto& cy = cycs[c];
    rollback(cy.time);
    const int in_edge = in[static_cast<std::size_t>(cy.u)];
    for (std::size_t e : cy.comp) in[static_cast<std::size_t>(find(edges[e].to))] = static_cast<int>(e);
    in[static_cast<std::size_t>(find(edges[static_cast<std::size_t>(in_edge)].to))] = in_edge;
  }
  res.parent.assign(un, -1);
  res.parent_edge.assign(un, -1);
  for (std::size_t v = 0; v < un; v++) {
    if (static_cast<int>(v) == root) continue;
    const std::size_t e = static_cast<std::size_t>(in[v]);
    res.parent[v] = edges[e].from;
    res.parent_edge[v] = edges[e].id;
  }
  return res;
}

namespace detail {
inline long long mod_pow(long long a, long long e, long long m) {
  long long r = 1 % m;
  a %= m;
  if (a < 0) a += m;
  for (; e > 0; e >>= 1, a = a * a % m) {
    if (e & 1) r = r * a % m;
  }
  return r;
}
// 素数 m を法とする行列式。O(n³)
inline long long det_mod(std::vector<std::vector<long long>> a, long long m) {
  const std::size_t n = a.size();
  long long det = 1 % m;
  for (std::size_t c = 0; c < n; c++) {
    std::size_t piv = c;
    while (piv < n && a[piv][c] % m == 0) piv++;
    if (piv == n) return 0;
    if (piv != c) {
      std::swap(a[piv], a[c]);
      det = (m - det) % m;
    }
    det = det * a[c][c] % m;
    const long long inv = mod_pow(a[c][c], m - 2, m);
    for (std::size_t r = c + 1; r < n; r++) {
      const long long f = a[r][c] * inv % m;
      if (f == 0) continue;
      for (std::size_t k = c; k < n; k++) a[r][k] = ((a[r][k] - f * a[c][k]) % m + m) % m;
    }
  }
  return det;
}
}  // namespace detail

/// 無向グラフの全域木の個数 mod 素数を返す。O(n³ + m)
inline long long count_spanning_trees(int n, const std::vector<std::pair<int, int>>& edges, long long mod = 998244353) {
  assert(n >= 1);
  const std::size_t k = static_cast<std::size_t>(n - 1);
  std::vector<std::vector<long long>> lap(k, std::vector<long long>(k, 0));
  for (auto [u, v] : edges) {
    if (u == v) continue;
    // 頂点 n-1 の行と列を除く
    if (u < n - 1) lap[static_cast<std::size_t>(u)][static_cast<std::size_t>(u)]++;
    if (v < n - 1) lap[static_cast<std::size_t>(v)][static_cast<std::size_t>(v)]++;
    if (u < n - 1 && v < n - 1) {
      lap[static_cast<std::size_t>(u)][static_cast<std::size_t>(v)]--;
      lap[static_cast<std::size_t>(v)][static_cast<std::size_t>(u)]--;
    }
  }
  for (auto& row : lap)
    for (auto& x : row) x = (x % mod + mod) % mod;
  return detail::det_mod(lap, mod);
}

/// root から各点へ向かう有向全域木の個数 mod 素数を返す。O(n³ + m)
inline long long count_arborescences(int n, const std::vector<std::pair<int, int>>& edges, int root, long long mod = 998244353) {
  assert(0 <= root && root < n);
  // 入次数ラプラシアン L = D_in - A から root の行と列を除く
  std::vector<int> idx(static_cast<std::size_t>(n), -1);
  int c = 0;
  for (int v = 0; v < n; v++) {
    if (v != root) idx[static_cast<std::size_t>(v)] = c++;
  }
  std::vector<std::vector<long long>> lap(static_cast<std::size_t>(c), std::vector<long long>(static_cast<std::size_t>(c), 0));
  for (auto [u, v] : edges) {
    if (u == v || v == root) continue;
    const int b = idx[static_cast<std::size_t>(v)], a = idx[static_cast<std::size_t>(u)];
    lap[static_cast<std::size_t>(b)][static_cast<std::size_t>(b)]++;
    if (a >= 0) lap[static_cast<std::size_t>(a)][static_cast<std::size_t>(b)]--;
  }
  for (auto& row : lap)
    for (auto& x : row) x = (x % mod + mod) % mod;
  return detail::det_mod(lap, mod);
}

/// terminals をすべてつなぐ最小費用を返す（つなげなければ −1）。O(3^k n + 2^k (n + m) log m)
template <typename T>
T steiner_tree(const Graph<T>& g, const std::vector<int>& terminals) {
  const std::size_t n = static_cast<std::size_t>(g.size()), k = terminals.size();
  if (k <= 1) return T{};
  const T INF = infinity<T>();
  const std::size_t full = (std::size_t{1} << k) - 1;
  std::vector<std::vector<T>> dp(full + 1, std::vector<T>(n, INF));
  for (std::size_t i = 0; i < k; i++) dp[std::size_t{1} << i][static_cast<std::size_t>(terminals[i])] = T{};
  using P = std::pair<T, int>;
  for (std::size_t s = 1; s <= full; s++) {
    auto& cur = dp[s];
    // 部分集合の併合
    for (std::size_t a = (s - 1) & s; a > 0; a = (a - 1) & s) {
      if (a < (s ^ a)) continue;  // 対称な組は 1 回だけ
      const auto& x = dp[a];
      const auto& y = dp[s ^ a];
      for (std::size_t v = 0; v < n; v++) {
        if (x[v] != INF && y[v] != INF && x[v] + y[v] < cur[v]) cur[v] = x[v] + y[v];
      }
    }
    // Dijkstra で伸ばす
    std::priority_queue<P, std::vector<P>, std::greater<P>> pq;
    for (std::size_t v = 0; v < n; v++) {
      if (cur[v] != INF) pq.push({cur[v], static_cast<int>(v)});
    }
    while (!pq.empty()) {
      auto [d, v] = pq.top();
      pq.pop();
      if (d != cur[static_cast<std::size_t>(v)]) continue;
      for (auto& e : g[v]) {
        assert(e.cost >= 0);
        if (d + e.cost < cur[static_cast<std::size_t>(e.to)]) {
          cur[static_cast<std::size_t>(e.to)] = d + e.cost;
          pq.push({d + e.cost, e.to});
        }
      }
    }
  }
  const T r = dp[full][static_cast<std::size_t>(terminals[0])];
  return r == INF ? T(-1) : r;
}

}  // namespace amentorimaru
// END cpp/include/graph/mst_extra.hpp
