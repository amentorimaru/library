#pragma once
// BEGIN https://github.com/amentorimaru/library/blob/main/cpp/include/tree/euler_tour_tree.hpp

// ADV-07 Euler Tour Tree
//
// EulerTourTree<T> t(n or v)  頂点 0..n-1 の森（初期は辺なし）。各木のオイラーツアー（頂点の印と有向辺の列）を
// 親ポインタ付きの乱択 treap で持つ。T は + で足せる値（頂点の値）。
// - link(u, v)  別の木の u と v を結ぶ（assert）。cut(u, v)  辺 u–v を除く（無ければ assert）
// - connected(u, v)、component_size(v)（v の木の頂点数）、component_sum(v)（v の木の頂点値の和）
// - add(v, x)・set(v, x)・get(v)
// - subtree_sum(v, p)  辺 v–p を切ったときの v 側の和（p は v の隣接点、assert）
// 各操作 期待 O(log n)。辺の管理に HashMap を使う

#include <cassert>
#include <cstddef>
#include <cstdint>
#include <utility>
#include <vector>

#include "../data_structure/hash_table.hpp"
#include "../random/random.hpp"

namespace amentorimaru {

/// 辺の追加・削除ができる森の連結性と成分の和（Euler Tour Tree）
template <typename T = long long>
struct EulerTourTree {
  struct Node {
    int l = -1, r = -1, p = -1, sz = 1, cnt = 0;
    std::uint64_t pri = 0;
    T val{}, sum{};
  };
  int n;
  std::vector<Node> t;
  std::vector<int> free_ids;
  HashMap<std::uint64_t, int> arc;  // (u, v) → 辺 u→v の節点

  /// n 頂点・辺なし・値 0 で作る。O(n)
  explicit EulerTourTree(int n_) : EulerTourTree(std::vector<T>(static_cast<std::size_t>(n_), T{})) {}
  /// 頂点値 v・辺なしで作る。O(n)
  explicit EulerTourTree(const std::vector<T>& v) : n(static_cast<int>(v.size())), t(v.size()) {
    for (std::size_t i = 0; i < v.size(); i++) {
      t[i].pri = random::rng();
      t[i].val = t[i].sum = v[i];
      t[i].cnt = 1;
    }
  }

  Node& at(int x) { return t[static_cast<std::size_t>(x)]; }
  int sz(int x) { return x < 0 ? 0 : at(x).sz; }
  void update(int x) {
    Node& a = at(x);
    a.sz = 1;
    a.cnt = x < n ? 1 : 0;
    a.sum = a.val;
    if (a.l >= 0) a.sz += at(a.l).sz, a.cnt += at(a.l).cnt, a.sum = at(a.l).sum + a.sum, at(a.l).p = x;
    if (a.r >= 0) a.sz += at(a.r).sz, a.cnt += at(a.r).cnt, a.sum = a.sum + at(a.r).sum, at(a.r).p = x;
  }
  int merge(int a, int b) {
    if (a < 0) return b;
    if (b < 0) return a;
    if (at(a).pri > at(b).pri) {
      at(a).r = merge(at(a).r, b);
      update(a);
      at(a).p = -1;
      return a;
    }
    at(b).l = merge(a, at(b).l);
    update(b);
    at(b).p = -1;
    return b;
  }
  // 先頭 k 個とその残り
  std::pair<int, int> split(int x, int k) {
    if (x < 0) return {-1, -1};
    at(x).p = -1;
    if (sz(at(x).l) >= k) {
      auto [a, b] = split(at(x).l, k);
      at(x).l = b;
      update(x);
      if (a >= 0) at(a).p = -1;
      return {a, x};
    }
    auto [a, b] = split(at(x).r, k - sz(at(x).l) - 1);
    at(x).r = a;
    update(x);
    if (b >= 0) at(b).p = -1;
    return {x, b};
  }
  int root_of(int x) {
    while (at(x).p >= 0) x = at(x).p;
    return x;
  }
  int index(int x) {
    int k = sz(at(x).l);
    while (at(x).p >= 0) {
      const int p = at(x).p;
      if (at(p).r == x) k += sz(at(p).l) + 1;
      x = p;
    }
    return k;
  }
  // v を含むツアーを v の印から始まるように回し、その根を返す
  int reroot(int v) {
    const int r = root_of(v);
    auto [a, b] = split(r, index(v));
    return merge(b, a);
  }
  int new_node() {
    int id;
    if (!free_ids.empty()) {
      id = free_ids.back();
      free_ids.pop_back();
      t[static_cast<std::size_t>(id)] = Node{};
    } else {
      id = static_cast<int>(t.size());
      t.emplace_back();
    }
    at(id).pri = random::rng();
    return id;
  }
  std::uint64_t key(int u, int v) const { return static_cast<std::uint64_t>(u) * static_cast<std::uint64_t>(n) + static_cast<std::uint64_t>(v); }

  /// 同じ木か。期待 O(log n)
  bool connected(int u, int v) { return root_of(u) == root_of(v); }
  /// 別の木の u と v を辺で結ぶ。期待 O(log n)
  void link(int u, int v) {
    assert(!connected(u, v));
    const int ru = reroot(u), rv = reroot(v);
    const int uv = new_node(), vu = new_node();
    arc.insert(key(u, v), uv);
    arc.insert(key(v, u), vu);
    merge(merge(merge(ru, uv), rv), vu);
  }
  /// 辺 u–v を除く。期待 O(log n)
  void cut(int u, int v) {
    int* pa = arc.find(key(u, v));
    int* pb = arc.find(key(v, u));
    assert(pa && pb);
    int a = *pa, b = *pb;
    arc.erase(key(u, v));
    arc.erase(key(v, u));
    int i = index(a), j = index(b);
    if (i > j) std::swap(i, j), std::swap(a, b);
    // 列 X a B b C を X C と B に分ける（a, b は単独の節点になる）
    auto [x, rest] = split(root_of(a), i);
    auto [mid, c] = split(rest, j - i + 1);
    auto [a_only, bb] = split(mid, 1);
    split(bb, sz(bb) - 1);
    (void)a_only;
    merge(x, c);
    free_ids.push_back(a);
    free_ids.push_back(b);
  }
  /// v の木の頂点数を返す。期待 O(log n)
  int component_size(int v) { return at(root_of(v)).cnt; }
  /// v の木の頂点値の和を返す。期待 O(log n)
  T component_sum(int v) { return at(root_of(v)).sum; }
  /// v の値を返す。期待 O(log n)
  T get(int v) { return at(v).val; }
  /// v の値を x にする。期待 O(log n)
  void set(int v, T x) {
    at(v).val = x;
    for (int y = v; y >= 0; y = at(y).p) update(y);
  }
  /// v の値に x を加える。期待 O(log n)
  void add(int v, T x) { set(v, at(v).val + x); }
  /// 辺 v–p を切ったときの v 側の和を返す。期待 O(log n)
  T subtree_sum(int v, int p) {
    cut(v, p);
    T res = component_sum(v);
    link(v, p);
    return res;
  }
};

}  // namespace amentorimaru
// END cpp/include/tree/euler_tour_tree.hpp
