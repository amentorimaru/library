#pragma once
// BEGIN https://github.com/amentorimaru/library/blob/main/cpp/include/graph/dsu_extra.hpp

// UF-04 部分永続 DSU / UF-05 永続 DSU / UF-06 区間並列 Union-Find / UF-07 Union-Find 木
// UF-08 オフライン動的連結性
//
// - PartiallyPersistentDSU d(n)  merge(a, b) は時刻を 1 進める（同じ成分でも進む）。now() は現在の時刻（初期 0）。
//   same(a, b, t)・leader(v, t)・size(v, t) は t 回目の merge の後（0 <= t <= now()）の状態。
//   経路圧縮なしのサイズ併合で O(log n)（size は ＋ 二分探索）
// - PersistentDSU d(n)  版 0 は単点集合 n 個。merge(ver, a, b) は新しい版番号（同じ成分なら変化のない新版）。
//   same(ver, a, b)、size(ver, v)、leader(ver, v)。永続配列（完全二分木の経路複製）で各 O(log² n)、
//   merge ごとに O(log n) の節点を追加
// - RangeParallelDSU d(n)  merge(a, b, len, f) は全 i < len について a+i と b+i を併合する。f(x, y) は
//   別の成分だった x と y が併合される直前に呼ばれる（x, y は代表元とは限らない頂点）。
//   leader / same / size / count は 0 段の DSU。全体で O((n log n + q) α(n))
// - UnionFindTree t(n, edges)  edges[i] = {u, v} を i の順に併合した併合木。first_time(u, v) は u と v が初めて
//   同じ成分になった辺の添字（u == v なら -1、最後まで別なら -2）。構築 O(n log n + m α(n))、質問 O(log n)
// - offline_dynamic_connectivity(n, ops, on_query)  ops[i] = {type, u, v}。type 0 は辺の追加、1 は削除（存在する辺）、
//   2 は質問で on_query(i, dsu) を呼ぶ（dsu は RollbackDSU で、その時点の辺がすべて併合済み）。
//   同じ辺の多重追加も可。時間軸 Segment Tree で O(q log q log n)

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <map>
#include <tuple>
#include <utility>
#include <vector>

#include "dsu.hpp"
#include "rollback_dsu.hpp"

namespace amentorimaru {

/// 部分永続 Union-Find（過去の時刻の状態を問い合わせる）
struct PartiallyPersistentDSU {
  int t = 0;
  std::vector<int> par, link_time;                       // link_time[v] は v が親を持った時刻（根は大きな値）
  std::vector<std::vector<std::pair<int, int>>> sizes;  // 根であった間の {時刻, サイズ}

  /// n 個の単点集合で作る。O(n)
  explicit PartiallyPersistentDSU(int n)
      : par(static_cast<std::size_t>(n), -1), link_time(static_cast<std::size_t>(n), 1 << 30),
        sizes(static_cast<std::size_t>(n), std::vector<std::pair<int, int>>{{0, 1}}) {}
  /// 現在の時刻（merge の回数）を返す。O(1)
  int now() const { return t; }
  /// 時刻 time の代表元を返す。O(log n)
  int leader(int v, int time) const {
    while (link_time[static_cast<std::size_t>(v)] <= time) v = par[static_cast<std::size_t>(v)];
    return v;
  }
  /// 現在の代表元を返す。O(log n)
  int leader(int v) const { return leader(v, t); }
  /// 時刻 time に同じ成分か。O(log n)
  bool same(int a, int b, int time) const { return leader(a, time) == leader(b, time); }
  /// 時刻 time の成分の大きさを返す。O(log n)
  int size(int v, int time) const {
    v = leader(v, time);
    const auto& h = sizes[static_cast<std::size_t>(v)];
    auto it = std::upper_bound(h.begin(), h.end(), std::make_pair(time, 1 << 30));
    return std::prev(it)->second;
  }
  /// 併合して時刻を 1 進め、新しい時刻を返す。O(log n)
  int merge(int a, int b) {
    t++;
    a = leader(a), b = leader(b);
    if (a == b) return t;
    const int sa = sizes[static_cast<std::size_t>(a)].back().second, sb = sizes[static_cast<std::size_t>(b)].back().second;
    if (sa < sb) std::swap(a, b);
    par[static_cast<std::size_t>(b)] = a;
    link_time[static_cast<std::size_t>(b)] = t;
    sizes[static_cast<std::size_t>(a)].push_back({t, sa + sb});
    return t;
  }
};

/// 永続 Union-Find（版ごとの状態を残す）
struct PersistentDSU {
  // 永続配列: 葉が値（親、根なら -サイズ）の完全二分木。節点は {左, 右, 値}
  struct Node {
    int l, r, val;
  };
  int n, sz = 1;
  std::vector<Node> pool;
  std::vector<int> roots;

  /// n 個の単点集合を版 0 として作る。O(n)
  explicit PersistentDSU(int n_) : n(n_) {
    while (sz < n) sz <<= 1;
    roots.push_back(build(0, sz));
  }
  int build(int l, int r) {
    if (r - l == 1) {
      pool.push_back({-1, -1, -1});
      return static_cast<int>(pool.size()) - 1;
    }
    const int m = (l + r) / 2;
    const int a = build(l, m), b = build(m, r);
    pool.push_back({a, b, 0});
    return static_cast<int>(pool.size()) - 1;
  }
  int get(int root, int i) const {
    int x = root, l = 0, r = sz;
    while (r - l > 1) {
      const int m = (l + r) / 2;
      if (i < m) x = pool[static_cast<std::size_t>(x)].l, r = m;
      else x = pool[static_cast<std::size_t>(x)].r, l = m;
    }
    return pool[static_cast<std::size_t>(x)].val;
  }
  int set(int root, int i, int v) {
    // 経路を複製
    std::vector<int> path;
    int x = root, l = 0, r = sz;
    while (r - l > 1) {
      path.push_back(x);
      const int m = (l + r) / 2;
      if (i < m) x = pool[static_cast<std::size_t>(x)].l, r = m;
      else x = pool[static_cast<std::size_t>(x)].r, l = m;
    }
    pool.push_back({-1, -1, v});
    int cur = static_cast<int>(pool.size()) - 1;
    l = 0, r = sz;
    std::vector<char> right;
    for (std::size_t k = 0; k < path.size(); k++) {
      const int m = (l + r) / 2;
      right.push_back(i >= m);
      if (i < m) r = m;
      else l = m;
    }
    for (std::size_t k = path.size(); k-- > 0;) {
      Node nd = pool[static_cast<std::size_t>(path[k])];
      if (right[k]) nd.r = cur;
      else nd.l = cur;
      pool.push_back(nd);
      cur = static_cast<int>(pool.size()) - 1;
    }
    return cur;
  }
  /// 版の数を返す。O(1)
  int versions() const { return static_cast<int>(roots.size()); }
  /// 版 ver の代表元を返す。O(log² n)
  int leader(int ver, int v) const {
    const int root = roots[static_cast<std::size_t>(ver)];
    while (true) {
      const int p = get(root, v);
      if (p < 0) return v;
      v = p;
    }
  }
  /// 版 ver で同じ成分か。O(log² n)
  bool same(int ver, int a, int b) const { return leader(ver, a) == leader(ver, b); }
  /// 版 ver の成分の大きさを返す。O(log² n)
  int size(int ver, int v) const { return -get(roots[static_cast<std::size_t>(ver)], leader(ver, v)); }
  /// 版 ver で a, b を併合した新しい版の番号を返す。O(log² n)
  int merge(int ver, int a, int b) {
    int root = roots[static_cast<std::size_t>(ver)];
    a = leader(ver, a), b = leader(ver, b);
    if (a != b) {
      int sa = -get(root, a), sb = -get(root, b);
      if (sa < sb) std::swap(a, b), std::swap(sa, sb);
      root = set(root, a, -(sa + sb));
      root = set(root, b, a);
    }
    roots.push_back(root);
    return static_cast<int>(roots.size()) - 1;
  }
};

/// 区間どうしをまとめて併合する Union-Find
struct RangeParallelDSU {
  int n;
  std::vector<DSU> lv;  // lv[k] は [i, i + 2^k) 同士の対応

  /// n 個の単点集合で作る。O(n log n)
  explicit RangeParallelDSU(int n_) : n(n_) {
    int k = 1;
    while ((1 << k) <= n) k++;
    for (int i = 0; i < k; i++) lv.emplace_back(n);
  }
  template <typename F>
  void merge_level(int k, int a, int b, F& f) {
    // 段 k で [a, a+2^k) と [b, b+2^k) を併合。新しく併合されたときだけ下の段へ
    std::vector<std::tuple<int, int, int>> st{{k, a, b}};
    while (!st.empty()) {
      auto [d, x, y] = st.back();
      st.pop_back();
      DSU& u = lv[static_cast<std::size_t>(d)];
      if (u.same(x, y)) continue;
      if (d == 0) f(x, y);
      u.merge(x, y);
      if (d > 0) {
        st.push_back({d - 1, x, y});
        st.push_back({d - 1, x + (1 << (d - 1)), y + (1 << (d - 1))});
      }
    }
  }
  /// 全 i < len で a+i と b+i を併合し、別成分だった組ごとに f(x, y) を呼ぶ。全体 O((n log n + q) α(n))
  template <typename F>
  void merge(int a, int b, int len, F f) {
    assert(0 <= len && 0 <= a && a + len <= n && 0 <= b && b + len <= n);
    if (len == 0) return;
    int k = 0;
    while ((2 << k) <= len) k++;
    merge_level(k, a, b, f);
    merge_level(k, a + len - (1 << k), b + len - (1 << k), f);
  }
  /// 全 i < len で a+i と b+i を併合する
  void merge(int a, int b, int len) {
    merge(a, b, len, [](int, int) {});
  }
  /// 代表元を返す。償却 O(α(n))
  int leader(int v) { return lv[0].leader(v); }
  /// 同じ成分か。償却 O(α(n))
  bool same(int a, int b) { return lv[0].same(a, b); }
  /// 成分の大きさを返す。償却 O(α(n))
  int size(int v) { return lv[0].size(v); }
  /// 成分の数を返す。O(1)
  int count() const { return lv[0].count(); }
};

/// 辺を順に併合したときの併合木（Union-Find 木）
struct UnionFindTree {
  int n;
  std::vector<int> parent, time, depth;  // 併合木（葉 0..n-1、内部節点 n..）。time は内部節点を作った辺の添字
  std::vector<std::vector<int>> up;

  /// edges を順に併合して作る。O(n log n + m α(n))
  UnionFindTree(int n_, const std::vector<std::pair<int, int>>& edges) : n(n_) {
    const std::size_t N = static_cast<std::size_t>(n);
    DSU d(n);
    std::vector<int> node(N);  // 代表元 → 併合木の節点
    for (std::size_t v = 0; v < N; v++) node[v] = static_cast<int>(v);
    parent.assign(N, -1);
    time.assign(N, -1);
    for (std::size_t i = 0; i < edges.size(); i++) {
      int a = d.leader(edges[i].first), b = d.leader(edges[i].second);
      if (a == b) continue;
      const int id = static_cast<int>(parent.size());
      parent.push_back(-1);
      time.push_back(static_cast<int>(i));
      parent[static_cast<std::size_t>(node[static_cast<std::size_t>(a)])] = id;
      parent[static_cast<std::size_t>(node[static_cast<std::size_t>(b)])] = id;
      const int c = d.merge(a, b);
      node[static_cast<std::size_t>(c)] = id;
    }
    const std::size_t M = parent.size();
    depth.assign(M, 0);
    for (std::size_t v = M; v-- > 0;) {  // 親は子より番号が大きい
      if (parent[v] >= 0) depth[v] = depth[static_cast<std::size_t>(parent[v])] + 1;
    }
    up.assign(1, parent);
    for (std::size_t k = 1; (std::size_t{1} << k) < M + 1; k++) {
      std::vector<int> nx(M);
      for (std::size_t v = 0; v < M; v++) nx[v] = up[k - 1][v] < 0 ? -1 : up[k - 1][static_cast<std::size_t>(up[k - 1][v])];
      up.push_back(std::move(nx));
    }
  }
  /// u と v が初めて同じ成分になった辺の添字を返す（u == v は −1、別のままなら −2）。O(log n)
  int first_time(int u, int v) const {
    if (u == v) return -1;
    if (depth[static_cast<std::size_t>(u)] < depth[static_cast<std::size_t>(v)]) std::swap(u, v);
    int diff = depth[static_cast<std::size_t>(u)] - depth[static_cast<std::size_t>(v)];
    for (std::size_t k = 0; diff; k++, diff >>= 1) {
      if (diff & 1) u = up[k][static_cast<std::size_t>(u)];
    }
    if (u == v) return time[static_cast<std::size_t>(u)];
    for (std::size_t k = up.size(); k-- > 0;) {
      const int a = up[k][static_cast<std::size_t>(u)], b = up[k][static_cast<std::size_t>(v)];
      if (a != b) u = a, v = b;
    }
    const int p = parent[static_cast<std::size_t>(u)];
    if (p < 0 || p != parent[static_cast<std::size_t>(v)]) return -2;
    return time[static_cast<std::size_t>(p)];
  }
};

/// 辺の追加・削除と連結性の質問をオフラインで処理する（質問で on_query(i, dsu)）。O(q log q log n)
template <typename F>
void offline_dynamic_connectivity(int n, const std::vector<std::tuple<int, int, int>>& ops, F on_query) {
  const int q = static_cast<int>(ops.size());
  int sz = 1;
  while (sz < q) sz <<= 1;
  std::vector<std::vector<std::pair<int, int>>> seg(2 * static_cast<std::size_t>(sz));
  auto add = [&](int l, int r, std::pair<int, int> e) {
    for (l += sz, r += sz; l < r; l >>= 1, r >>= 1) {
      if (l & 1) seg[static_cast<std::size_t>(l++)].push_back(e);
      if (r & 1) seg[static_cast<std::size_t>(--r)].push_back(e);
    }
  };
  std::map<std::pair<int, int>, std::vector<int>> open;  // 辺 → 追加時刻の列
  for (int i = 0; i < q; i++) {
    auto [type, u, v] = ops[static_cast<std::size_t>(i)];
    if (u > v) std::swap(u, v);
    if (type == 0) {
      open[{u, v}].push_back(i);
    } else if (type == 1) {
      auto it = open.find({u, v});
      assert(it != open.end() && !it->second.empty());
      add(it->second.back(), i, {u, v});
      it->second.pop_back();
      if (it->second.empty()) open.erase(it);
    }
  }
  for (auto& [e, ts] : open) {
    for (int t0 : ts) add(t0, q, e);
  }
  RollbackDSU d(n);
  // 再帰なしの DFS（入るときに辺を併合し、出るときに戻す）
  std::vector<std::pair<int, int>> st{{1, 0}};
  std::vector<int> snap(2 * static_cast<std::size_t>(sz));
  while (!st.empty()) {
    auto [k, phase] = st.back();
    st.pop_back();
    if (phase == 1) {
      d.rollback(snap[static_cast<std::size_t>(k)]);
      continue;
    }
    snap[static_cast<std::size_t>(k)] = d.snapshot();
    for (auto [u, v] : seg[static_cast<std::size_t>(k)]) d.merge(u, v);
    st.push_back({k, 1});
    if (k >= sz) {
      const int i = k - sz;
      if (i < q && std::get<0>(ops[static_cast<std::size_t>(i)]) == 2) on_query(i, d);
    } else {
      st.push_back({2 * k + 1, 0});
      st.push_back({2 * k, 0});
    }
  }
}

}  // namespace amentorimaru
// END cpp/include/graph/dsu_extra.hpp
