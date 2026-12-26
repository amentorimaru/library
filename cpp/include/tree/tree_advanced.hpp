#pragma once
// BEGIN https://github.com/amentorimaru/library/blob/main/cpp/include/tree/tree_advanced.hpp

// ADV-04 重心分解 / ADV-05 DSU on Tree / ADV-09 木上の距離別ペア数 / ADV-10 Prüfer 列の変換と復元
//
// - centroid_decomposition(g)  {root, parent（分解木での親、根は -1）, level（分解木での深さ）, order（重心を選んだ順）}。
//   level[v] が小さい頂点ほど先に除かれる。各頂点の level は O(log n)。O(n log n)
// - dsu_on_tree(h, add, remove, query)  HLD h（重い子が先頭）で、各頂点 v について v の部分木の頂点だけが
//   追加された状態で query(v) を呼ぶ。add(v)・remove(v) の呼び出しはそれぞれ O(n log n) 回
// - tree_distance_counts(g)  無重み木で、距離 d の非順序対の個数 res[d]（d = 0..n-1、res[0] = n）。
//   重心分解と FFT（double）で O(n log² n)。個数は 2^53 未満を想定
// - prufer_code(g)  n >= 2 の頂点 0..n-1 のラベル付き木の Prüfer 列（長さ n-2）。O(n)
//   prufer_decode(code)  長さ n-2（値は 0..n-1）の列から木の辺 {u, v} の列（n-1 本）。O(n)

#include <algorithm>
#include <cassert>
#include <cmath>
#include <complex>
#include <cstddef>
#include <utility>
#include <vector>

#include "../graph/graph.hpp"
#include "hld.hpp"

namespace amentorimaru {

/// 重心分解の結果（分解木の根 root・親 parent・深さ level、重心を選んだ順 order）
struct CentroidDecomposition {
  int root = -1;
  std::vector<int> parent, level, order;
};

/// 木を重心分解する。O(n log n)
template <typename T>
CentroidDecomposition centroid_decomposition(const Graph<T>& g) {
  const std::size_t n = static_cast<std::size_t>(g.size());
  CentroidDecomposition r;
  r.parent.assign(n, -1);
  r.level.assign(n, -1);
  if (n == 0) return r;
  std::vector<int> sz(n, 0), par(n, -1), comp;
  std::vector<char> removed(n, 0);
  std::vector<std::pair<int, int>> tasks{{0, -1}};  // {成分内の頂点, 分解木の親}
  while (!tasks.empty()) {
    auto [s, cp] = tasks.back();
    tasks.pop_back();
    // 成分を BFS で列挙して部分木サイズを数える
    comp.assign(1, s);
    par[static_cast<std::size_t>(s)] = -1;
    for (std::size_t i = 0; i < comp.size(); i++) {
      const int v = comp[i];
      for (auto& e : g[v]) {
        if (removed[static_cast<std::size_t>(e.to)] || e.to == par[static_cast<std::size_t>(v)]) continue;
        par[static_cast<std::size_t>(e.to)] = v;
        comp.push_back(e.to);
      }
    }
    for (std::size_t i = comp.size(); i-- > 0;) {
      const std::size_t v = static_cast<std::size_t>(comp[i]);
      sz[v] = 1;
      for (auto& e : g.adj[v]) {
        if (!removed[static_cast<std::size_t>(e.to)] && e.to != par[v]) sz[v] += sz[static_cast<std::size_t>(e.to)];
      }
    }
    const int total = static_cast<int>(comp.size());
    int c = s;
    while (true) {  // 重い子へ降りる
      int nxt = -1;
      for (auto& e : g[c]) {
        if (removed[static_cast<std::size_t>(e.to)] || e.to == par[static_cast<std::size_t>(c)]) continue;
        if (2 * sz[static_cast<std::size_t>(e.to)] > total) nxt = e.to;
      }
      if (nxt < 0) break;
      c = nxt;
    }
    const std::size_t ci = static_cast<std::size_t>(c);
    removed[ci] = 1;
    r.parent[ci] = cp;
    r.level[ci] = cp < 0 ? 0 : r.level[static_cast<std::size_t>(cp)] + 1;
    r.order.push_back(c);
    if (cp < 0) r.root = c;
    for (auto& e : g[c]) {
      if (!removed[static_cast<std::size_t>(e.to)]) tasks.push_back({e.to, c});
    }
  }
  return r;
}

/// 各頂点 v で部分木の頂点だけを add した状態で query(v) を呼ぶ（DSU on Tree）。O(n log n) 回の add・remove
template <typename Add, typename Remove, typename Query>
void dsu_on_tree(const HLD& h, Add add, Remove remove, Query query) {
  const int n = h.n;
  // 行きがけ順の位置で処理する。v の部分木は [in, out)、重い子は in + 1
  std::vector<std::vector<int>> light(static_cast<std::size_t>(n));
  for (int v = 0; v < n; v++) {
    const int p = h.parent[static_cast<std::size_t>(v)];
    if (p >= 0 && h.heavy[static_cast<std::size_t>(p)] != v) light[static_cast<std::size_t>(p)].push_back(v);
  }
  // 再帰なし: (v, 段階) のスタック。段階 0: 軽い子を keep=false で処理、1: 重い子を keep=true、2: 自分と軽い子の部分木を追加して query
  struct Frame {
    int v;
    int stage;
    std::size_t i;
    bool keep;
  };
  const int root = h.order[0];
  std::vector<Frame> st{{root, 0, 0, true}};
  while (!st.empty()) {
    Frame& f = st.back();
    const std::size_t v = static_cast<std::size_t>(f.v);
    if (f.stage == 0) {
      if (f.i < light[v].size()) {
        const int c = light[v][f.i++];
        st.push_back({c, 0, 0, false});
        continue;
      }
      f.stage = 1;
      if (h.heavy[v] >= 0) {
        st.push_back({h.heavy[v], 0, 0, true});
        continue;
      }
    }
    if (f.stage == 1) {
      add(f.v);
      for (int c : light[v]) {
        for (int p = h.in[static_cast<std::size_t>(c)]; p < h.out[static_cast<std::size_t>(c)]; p++) add(h.order[static_cast<std::size_t>(p)]);
      }
      query(f.v);
      if (!f.keep) {
        for (int p = h.in[v]; p < h.out[v]; p++) remove(h.order[static_cast<std::size_t>(p)]);
      }
      st.pop_back();
    }
  }
}

namespace detail {
inline void fft(std::vector<std::complex<double>>& a, bool inv) {
  const std::size_t n = a.size();
  for (std::size_t i = 1, j = 0; i < n; i++) {
    std::size_t bit = n >> 1;
    for (; j & bit; bit >>= 1) j ^= bit;
    j ^= bit;
    if (i < j) std::swap(a[i], a[j]);
  }
  const double pi = std::acos(-1.0);
  for (std::size_t len = 2; len <= n; len <<= 1) {
    const double ang = 2 * pi / static_cast<double>(len) * (inv ? -1 : 1);
    std::vector<std::complex<double>> w(len / 2);
    for (std::size_t k = 0; k < len / 2; k++) w[k] = std::polar(1.0, ang * static_cast<double>(k));
    for (std::size_t i = 0; i < n; i += len) {
      for (std::size_t k = 0; k < len / 2; k++) {
        auto x = a[i + k], y = a[i + k + len / 2] * w[k];
        a[i + k] = x + y;
        a[i + k + len / 2] = x - y;
      }
    }
  }
  if (inv) {
    for (auto& x : a) x /= static_cast<double>(n);
  }
}

// 非負整数列 a の自己畳み込み a * a（係数は 2^53 未満を想定）
inline std::vector<long long> self_convolution(const std::vector<long long>& a) {
  if (a.empty()) return {};
  const std::size_t need = 2 * a.size() - 1;
  if (a.size() <= 64) {
    std::vector<long long> r(need, 0);
    for (std::size_t i = 0; i < a.size(); i++)
      for (std::size_t j = 0; j < a.size(); j++) r[i + j] += a[i] * a[j];
    return r;
  }
  std::size_t n = 1;
  while (n < need) n <<= 1;
  std::vector<std::complex<double>> f(n);
  for (std::size_t i = 0; i < a.size(); i++) f[i] = static_cast<double>(a[i]);
  fft(f, false);
  for (auto& x : f) x *= x;
  fft(f, true);
  std::vector<long long> r(need);
  for (std::size_t i = 0; i < need; i++) r[i] = std::llround(f[i].real());
  return r;
}
}  // namespace detail

/// 無重み木で距離 d の頂点対の個数 res[d] を返す。O(n log² n)
template <typename T>
std::vector<long long> tree_distance_counts(const Graph<T>& g) {
  const std::size_t n = static_cast<std::size_t>(g.size());
  std::vector<long long> res(std::max<std::size_t>(n, 1), 0);
  if (n == 0) return res;
  auto cd = centroid_decomposition(g);
  // level の小さい順に重心を処理。重心 c の成分は level > level[c] の頂点のうち c と連結な部分
  std::vector<int> dist(n, -1), bfs;
  auto alive = [&](int v, int lv) { return cd.level[static_cast<std::size_t>(v)] > lv; };
  // 距離の分布（cnt[d] は d の点の数）
  auto depth_counts = [&](int s, int d0, int lv) {
    std::vector<long long> cnt;
    bfs.assign(1, s);
    dist[static_cast<std::size_t>(s)] = d0;
    for (std::size_t i = 0; i < bfs.size(); i++) {
      const int v = bfs[i];
      const std::size_t d = static_cast<std::size_t>(dist[static_cast<std::size_t>(v)]);
      if (cnt.size() <= d) cnt.resize(d + 1, 0);
      cnt[d]++;
      for (auto& e : g[v]) {
        if (!alive(e.to, lv) || dist[static_cast<std::size_t>(e.to)] >= 0) continue;
        dist[static_cast<std::size_t>(e.to)] = dist[static_cast<std::size_t>(v)] + 1;
        bfs.push_back(e.to);
      }
    }
    for (int v : bfs) dist[static_cast<std::size_t>(v)] = -1;
    return cnt;
  };
  for (int c : cd.order) {
    const int lv = cd.level[static_cast<std::size_t>(c)];
    // c を含む成分全体（c は level == lv なので alive に含めるため lv - 1 を渡す）
    auto all = detail::self_convolution(depth_counts(c, 0, lv - 1));
    for (std::size_t d = 0; d < all.size() && d < n; d++) res[d] += all[d];
    dist[static_cast<std::size_t>(c)] = 0;  // 子の BFS が c に戻らないように
    for (auto& e : g[c]) {
      if (!alive(e.to, lv)) continue;
      auto sub = detail::self_convolution(depth_counts(e.to, 1, lv));
      for (std::size_t d = 0; d < sub.size() && d < n; d++) res[d] -= sub[d];
    }
    dist[static_cast<std::size_t>(c)] = -1;
  }
  // 順序対（自身との対を含む）を非順序対に
  res[0] = static_cast<long long>(n);
  for (std::size_t d = 1; d < n; d++) res[d] /= 2;
  return res;
}

/// ラベル付き木の Prüfer 列を返す（n >= 2）。O(n)
template <typename T>
std::vector<int> prufer_code(const Graph<T>& g) {
  const int n = g.size();
  assert(n >= 2 && g.edge_count() == n - 1);
  std::vector<int> deg(static_cast<std::size_t>(n)), par(static_cast<std::size_t>(n), -1);
  // n-1 を根として親を求める
  {
    std::vector<int> st{n - 1};
    std::vector<char> seen(static_cast<std::size_t>(n), 0);
    seen[static_cast<std::size_t>(n - 1)] = 1;
    while (!st.empty()) {
      const int v = st.back();
      st.pop_back();
      for (auto& e : g[v]) {
        if (seen[static_cast<std::size_t>(e.to)]) continue;
        seen[static_cast<std::size_t>(e.to)] = 1;
        par[static_cast<std::size_t>(e.to)] = v;
        st.push_back(e.to);
      }
    }
  }
  for (int v = 0; v < n; v++) deg[static_cast<std::size_t>(v)] = static_cast<int>(g[v].size());
  std::vector<int> code;
  code.reserve(static_cast<std::size_t>(n - 2));
  int ptr = 0;
  while (deg[static_cast<std::size_t>(ptr)] != 1) ptr++;
  int leaf = ptr;
  for (int i = 0; i < n - 2; i++) {
    const int p = par[static_cast<std::size_t>(leaf)];
    code.push_back(p);
    if (--deg[static_cast<std::size_t>(p)] == 1 && p < ptr) {
      leaf = p;
    } else {
      ptr++;
      while (deg[static_cast<std::size_t>(ptr)] != 1) ptr++;
      leaf = ptr;
    }
  }
  return code;
}

/// Prüfer 列から木の辺の列を返す。O(n)
inline std::vector<std::pair<int, int>> prufer_decode(const std::vector<int>& code) {
  const int n = static_cast<int>(code.size()) + 2;
  std::vector<int> deg(static_cast<std::size_t>(n), 1);
  for (int x : code) {
    assert(0 <= x && x < n);
    deg[static_cast<std::size_t>(x)]++;
  }
  std::vector<std::pair<int, int>> edges;
  int ptr = 0;
  while (deg[static_cast<std::size_t>(ptr)] != 1) ptr++;
  int leaf = ptr;
  for (int x : code) {
    edges.push_back({leaf, x});
    if (--deg[static_cast<std::size_t>(x)] == 1 && x < ptr) {
      leaf = x;
    } else {
      ptr++;
      while (deg[static_cast<std::size_t>(ptr)] != 1) ptr++;
      leaf = ptr;
    }
  }
  edges.push_back({leaf, n - 1});
  return edges;
}

}  // namespace amentorimaru
// END cpp/include/tree/tree_advanced.hpp
