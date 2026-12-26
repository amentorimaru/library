#pragma once
// BEGIN https://github.com/amentorimaru/library/blob/main/cpp/include/graph/graph_search.hpp

// MST-08 最小頂点被覆の小サイズ探索 / MST-09 最大独立集合 / MST-10 最大クリーク / MST-11 極大クリーク列挙
// MST-12 彩色数 / MST-13 三角形列挙 / MST-14 4 サイクル検出
//
// 無向グラフは Graph（add_undirected_edge）で渡す。MST-09〜11 は n <= 64（ビット集合）、MST-12 は n <= 30（2^n 配列）。
// - vertex_cover_at_most(g, k)  大きさ k 以下の頂点被覆（昇順）、無ければ std::nullopt。自己ループの端点は必ず含む。
//   未被覆の辺の端点で分岐し O(2^k (n + m))
// - maximum_independent_set(g)  最大独立集合（昇順）。次数 0・1 の点を先に取り、最大次数の点で分岐。
//   自己ループを持つ点は選ばない。n = 40 程度まで
// - maximum_clique(g)  補グラフの最大独立集合（昇順）
// - maximal_cliques(g, f)  全極大クリークについて f(頂点の昇順列) を呼ぶ（Bron–Kerbosch、軸選択付き）。
//   自己ループは無視
// - chromatic_number(g)  最小彩色数（n = 0 なら 0、自己ループがあれば -1）。独立集合の数え上げと包除で O(2^n n)。
//   法 2^61-1 で計算するため誤判定の確率はごく小さい
// - for_each_triangle(g, f)  単純グラフの三角形 {a, b, c} ごとに f(a, b, c) を 1 回呼ぶ。次数順の向き付けで O(n + m√m)
// - four_cycle(g)  単純グラフの長さ 4 の閉路 {a, b, c, d}（a-b-c-d-a）を 1 つ、無ければ std::nullopt。
//   中間点の表（n²）を使い O(n² + Σ deg²) かつ鳩の巣原理で O(n²) で止まる

#include <algorithm>
#include <array>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <optional>
#include <utility>
#include <vector>

#include "graph.hpp"

namespace amentorimaru {

/// 大きさ k 以下の頂点被覆を返す（無ければ nullopt）。O(2^k (n + m))
template <typename T>
std::optional<std::vector<int>> vertex_cover_at_most(const Graph<T>& g, int k) {
  std::vector<std::pair<int, int>> es;
  for (auto& e : g.edges) es.push_back({e.from, e.to});
  std::vector<int> chosen;
  std::vector<char> in(static_cast<std::size_t>(g.size()), 0);
  std::function<bool(int)> rec = [&](int budget) -> bool {
    const std::pair<int, int>* un = nullptr;
    for (auto& e : es) {
      if (!in[static_cast<std::size_t>(e.first)] && !in[static_cast<std::size_t>(e.second)]) {
        un = &e;
        break;
      }
    }
    if (!un) return true;
    if (budget == 0) return false;
    const int a = un->first, b = un->second;
    for (int v : {a, b}) {
      in[static_cast<std::size_t>(v)] = 1;
      chosen.push_back(v);
      if (rec(budget - 1)) return true;
      chosen.pop_back();
      in[static_cast<std::size_t>(v)] = 0;
      if (a == b) break;
    }
    return false;
  };
  if (!rec(k)) return std::nullopt;
  std::sort(chosen.begin(), chosen.end());
  return chosen;
}

namespace detail {
inline std::vector<std::uint64_t> adjacency_bits(const std::vector<std::vector<int>>& adj, std::vector<char>& loop) {
  const std::size_t n = adj.size();
  assert(n <= 64);
  std::vector<std::uint64_t> a(n, 0);
  loop.assign(n, 0);
  for (std::size_t v = 0; v < n; v++) {
    for (int u : adj[v]) {
      if (static_cast<std::size_t>(u) == v) loop[v] = 1;
      else a[v] |= std::uint64_t{1} << u;
    }
  }
  return a;
}
template <typename T>
std::vector<std::vector<int>> neighbor_lists(const Graph<T>& g) {
  std::vector<std::vector<int>> adj(static_cast<std::size_t>(g.size()));
  for (int v = 0; v < g.size(); v++)
    for (auto& e : g[v]) adj[static_cast<std::size_t>(v)].push_back(e.to);
  return adj;
}
inline int popcnt(std::uint64_t x) { return __builtin_popcountll(x); }
inline int lowbit(std::uint64_t x) { return __builtin_ctzll(x); }

inline std::uint64_t mis_bits(const std::vector<std::uint64_t>& a, std::uint64_t cand) {
  // cand の中の最大独立集合
  std::uint64_t best = 0;
  std::function<void(std::uint64_t, std::uint64_t)> rec = [&](std::uint64_t c, std::uint64_t cur) {
    if (popcnt(cur) + popcnt(c) <= popcnt(best)) return;
    // 次数 0・1 の点は取ってよい
    bool changed = true;
    while (changed) {
      changed = false;
      for (std::uint64_t s = c; s; s &= s - 1) {
        const int v = lowbit(s);
        const std::uint64_t nb = a[static_cast<std::size_t>(v)] & c;
        if (popcnt(nb) <= 1) {
          cur |= std::uint64_t{1} << v;
          c &= ~(nb | (std::uint64_t{1} << v));
          changed = true;
          break;
        }
      }
    }
    if (!c) {
      if (popcnt(cur) > popcnt(best)) best = cur;
      return;
    }
    if (popcnt(cur) + popcnt(c) <= popcnt(best)) return;
    int v = -1, dmax = -1;
    for (std::uint64_t s = c; s; s &= s - 1) {
      const int u = lowbit(s);
      const int d = popcnt(a[static_cast<std::size_t>(u)] & c);
      if (d > dmax) dmax = d, v = u;
    }
    const std::uint64_t bv = std::uint64_t{1} << v;
    rec(c & ~(a[static_cast<std::size_t>(v)] | bv), cur | bv);  // v を取る
    rec(c & ~bv, cur);                                          // v を取らない
  };
  rec(cand, 0);
  return best;
}
inline std::vector<int> bits_to_list(std::uint64_t x) {
  std::vector<int> r;
  for (; x; x &= x - 1) r.push_back(lowbit(x));
  return r;
}
}  // namespace detail

/// 最大独立集合を返す（n <= 64、40 程度まで実用）。指数時間
template <typename T>
std::vector<int> maximum_independent_set(const Graph<T>& g) {
  std::vector<char> loop;
  auto a = detail::adjacency_bits(detail::neighbor_lists(g), loop);
  const std::size_t n = a.size();
  std::uint64_t cand = n == 64 ? ~std::uint64_t{0} : (std::uint64_t{1} << n) - 1;
  for (std::size_t v = 0; v < n; v++) {
    if (loop[v]) cand &= ~(std::uint64_t{1} << v);
  }
  return detail::bits_to_list(detail::mis_bits(a, cand));
}

/// 最大クリークを返す（n <= 64）。指数時間
template <typename T>
std::vector<int> maximum_clique(const Graph<T>& g) {
  std::vector<char> loop;
  auto a = detail::adjacency_bits(detail::neighbor_lists(g), loop);
  const std::size_t n = a.size();
  const std::uint64_t all = n == 64 ? ~std::uint64_t{0} : (std::uint64_t{1} << n) - 1;
  for (std::size_t v = 0; v < n; v++) a[v] = ~a[v] & all & ~(std::uint64_t{1} << v);
  return detail::bits_to_list(detail::mis_bits(a, all));
}

/// 全極大クリークについて f(頂点の昇順列) を呼ぶ（n <= 64）。指数時間
template <typename T, typename F>
void maximal_cliques(const Graph<T>& g, F f) {
  std::vector<char> loop;
  auto a = detail::adjacency_bits(detail::neighbor_lists(g), loop);
  const std::size_t n = a.size();
  if (n == 0) return;
  const std::uint64_t all = n == 64 ? ~std::uint64_t{0} : (std::uint64_t{1} << n) - 1;
  std::function<void(std::uint64_t, std::uint64_t, std::uint64_t)> rec = [&](std::uint64_t r, std::uint64_t p, std::uint64_t x) {
    if (!p && !x) {
      f(detail::bits_to_list(r));
      return;
    }
    // 軸 u: p ∪ x のうち p の近傍が最大の点
    int u = -1, best = -1;
    for (std::uint64_t s = p | x; s; s &= s - 1) {
      const int v = detail::lowbit(s);
      const int c = detail::popcnt(p & a[static_cast<std::size_t>(v)]);
      if (c > best) best = c, u = v;
    }
    for (std::uint64_t s = p & ~a[static_cast<std::size_t>(u)]; s; s &= s - 1) {
      const int v = detail::lowbit(s);
      const std::uint64_t bv = std::uint64_t{1} << v;
      rec(r | bv, p & a[static_cast<std::size_t>(v)], x & a[static_cast<std::size_t>(v)]);
      p &= ~bv;
      x |= bv;
    }
  };
  rec(0, all, 0);
}

/// 彩色数を返す（n <= 30、自己ループがあれば −1）。O(2^n n)
template <typename T>
int chromatic_number(const Graph<T>& g) {
  std::vector<char> loop;
  auto a = detail::adjacency_bits(detail::neighbor_lists(g), loop);
  const std::size_t n = a.size();
  if (n == 0) return 0;
  for (char c : loop) {
    if (c) return -1;
  }
  assert(n <= 30);
  using u64 = std::uint64_t;
  const u64 MOD = (u64{1} << 61) - 1;
  auto mul = [&](u64 x, u64 y) {
    const unsigned __int128 p = static_cast<unsigned __int128>(x) * y;
    u64 r = static_cast<u64>(p >> 61) + static_cast<u64>(p & MOD);
    return r >= MOD ? r - MOD : r;
  };
  const std::size_t N = std::size_t{1} << n;
  // ind[S] = S に含まれる独立集合（空集合を含む）の数
  std::vector<u64> ind(N);
  ind[0] = 1;
  for (std::size_t s = 1; s < N; s++) {
    const int v = detail::lowbit(s);
    const std::size_t rest = s & ~(std::size_t{1} << v);
    ind[s] = ind[rest] + ind[rest & ~static_cast<std::size_t>(a[static_cast<std::size_t>(v)])];
  }
  // k 色で塗れる ⇔ Σ_S (-1)^{n-|S|} ind[S]^k > 0
  std::vector<u64> pw(N, 1);
  for (int k = 1; k < static_cast<int>(n); k++) {
    u64 sum = 0;
    for (std::size_t s = 0; s < N; s++) {
      pw[s] = mul(pw[s], ind[s] % MOD);
      const bool neg = ((n - static_cast<std::size_t>(detail::popcnt(s))) & 1) != 0;
      sum = neg ? (sum + MOD - pw[s]) % MOD : (sum + pw[s]) % MOD;
    }
    if (sum != 0) return k;
  }
  return static_cast<int>(n);
}

/// 単純グラフの三角形ごとに f(a, b, c) を呼ぶ。O(n + m√m)
template <typename T, typename F>
void for_each_triangle(const Graph<T>& g, F f) {
  const std::size_t n = static_cast<std::size_t>(g.size());
  std::vector<int> deg(n);
  for (std::size_t v = 0; v < n; v++) deg[v] = static_cast<int>(g.adj[v].size());
  auto before = [&](int u, int v) {
    return deg[static_cast<std::size_t>(u)] < deg[static_cast<std::size_t>(v)] ||
           (deg[static_cast<std::size_t>(u)] == deg[static_cast<std::size_t>(v)] && u < v);
  };
  std::vector<std::vector<int>> out(n);
  for (auto& e : g.edges) {
    if (e.from == e.to) continue;
    if (before(e.from, e.to)) out[static_cast<std::size_t>(e.from)].push_back(e.to);
    else out[static_cast<std::size_t>(e.to)].push_back(e.from);
  }
  std::vector<int> mark(n, -1);
  for (std::size_t a = 0; a < n; a++) {
    for (int b : out[a]) mark[static_cast<std::size_t>(b)] = static_cast<int>(a);
    for (int b : out[a]) {
      for (int c : out[static_cast<std::size_t>(b)]) {
        if (mark[static_cast<std::size_t>(c)] == static_cast<int>(a)) f(static_cast<int>(a), b, c);
      }
    }
  }
}

/// 長さ 4 の閉路を 1 つ返す（無ければ nullopt）。O(n² + m)
template <typename T>
std::optional<std::array<int, 4>> four_cycle(const Graph<T>& g) {
  const std::size_t n = static_cast<std::size_t>(g.size());
  std::vector<int> mid(n * n, -1);  // mid[v * n + w] = v と w に共に隣接する点
  for (std::size_t u = 0; u < n; u++) {
    const auto& adj = g.adj[u];
    for (std::size_t i = 0; i < adj.size(); i++) {
      for (std::size_t j = i + 1; j < adj.size(); j++) {
        int v = adj[i].to, w = adj[j].to;
        if (v == w || v == static_cast<int>(u) || w == static_cast<int>(u)) continue;
        if (v > w) std::swap(v, w);
        int& m = mid[static_cast<std::size_t>(v) * n + static_cast<std::size_t>(w)];
        if (m >= 0 && m != static_cast<int>(u)) return std::array<int, 4>{v, m, w, static_cast<int>(u)};
        m = static_cast<int>(u);
      }
    }
  }
  return std::nullopt;
}

}  // namespace amentorimaru
// END cpp/include/graph/graph_search.hpp
