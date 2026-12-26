#pragma once
// BEGIN https://github.com/amentorimaru/library/blob/main/cpp/include/tree/link_cut_tree.hpp

// ADV-06 Link-Cut Tree
//
// LinkCutTree<S, Op> t(n or v, op, e)  頂点 0..n-1 の森（初期は辺なし）。op は結合的（非可換可）、e は単位元。
// - link(u, v)  別の木にある u と v を辺で結ぶ（assert）
// - cut(u, v)   辺 u–v を除く（辺が無ければ assert）
// - evert(v)    v を木の根にする
// - connected(u, v)、root(v)（現在の根）、parent(v)（現在の根から見た親、根は -1）
// - lca(u, v)   現在の根での LCA。非連結なら -1
// - prod(u, v)  u から v への道の頂点値の積（道順）。非連結なら assert。呼んだ後は u が根になる
//   （link・cut も根を変える。lca・parent を使うときは先に evert で根を決める）
// - set(v, x)、get(v)
// 各操作 償却 O(log n)

#include <cassert>
#include <cstddef>
#include <utility>
#include <vector>

namespace amentorimaru {

/// 辺の追加・削除ができる森のパス積（Link-Cut Tree、op は結合的）
template <typename S, typename Op>
struct LinkCutTree {
  struct Node {
    int l = -1, r = -1, p = -1;
    bool rev = false;
    S val, sum, rsum;  // rsum は逆順の積
  };
  std::vector<Node> t;
  Op op;
  S e;

  /// n 頂点・辺なし・値 e で作る。O(n)
  LinkCutTree(int n, Op op_, S e_) : LinkCutTree(std::vector<S>(static_cast<std::size_t>(n), e_), op_, e_) {}
  /// 頂点値 v・辺なしで作る。O(n)
  LinkCutTree(const std::vector<S>& v, Op op_, S e_) : t(v.size()), op(op_), e(e_) {
    for (std::size_t i = 0; i < v.size(); i++) t[i].val = t[i].sum = t[i].rsum = v[i];
  }

  Node& at(int x) { return t[static_cast<std::size_t>(x)]; }
  bool is_root(int x) {  // splay 木の根か
    const int p = at(x).p;
    return p < 0 || (at(p).l != x && at(p).r != x);
  }
  void update(int x) {
    Node& n = at(x);
    S s = n.val, rs = n.val;
    if (n.l >= 0) s = op(at(n.l).sum, s), rs = op(rs, at(n.l).rsum);
    if (n.r >= 0) s = op(s, at(n.r).sum), rs = op(at(n.r).rsum, rs);
    n.sum = s;
    n.rsum = rs;
  }
  void toggle(int x) {
    Node& n = at(x);
    std::swap(n.l, n.r);
    std::swap(n.sum, n.rsum);
    n.rev ^= true;
  }
  void push(int x) {
    if (!at(x).rev) return;
    if (at(x).l >= 0) toggle(at(x).l);
    if (at(x).r >= 0) toggle(at(x).r);
    at(x).rev = false;
  }
  void rotate(int x) {
    const int p = at(x).p, g = at(p).p;
    const bool root_p = is_root(p);
    if (at(p).l == x) {
      at(p).l = at(x).r;
      if (at(x).r >= 0) at(at(x).r).p = p;
      at(x).r = p;
    } else {
      at(p).r = at(x).l;
      if (at(x).l >= 0) at(at(x).l).p = p;
      at(x).l = p;
    }
    at(p).p = x;
    at(x).p = g;
    if (!root_p) {
      if (at(g).l == p) at(g).l = x;
      else at(g).r = x;
    }
    update(p);
    update(x);
  }
  void splay(int x) {
    // 上から順に遅延反転を下ろす
    std::vector<int> path{x};
    for (int y = x; !is_root(y); y = at(y).p) path.push_back(at(y).p);
    for (std::size_t i = path.size(); i-- > 0;) push(path[i]);
    while (!is_root(x)) {
      const int p = at(x).p;
      if (!is_root(p)) {
        const int g = at(p).p;
        rotate((at(g).l == p) == (at(p).l == x) ? p : x);
      }
      rotate(x);
    }
  }
  // 根から x までを 1 本の優先道にし、x を splay 木の根にする。最後に切り替えた点を返す
  int expose(int x) {
    int last = -1;
    for (int y = x; y >= 0; y = at(y).p) {
      splay(y);
      at(y).r = last;
      update(y);
      last = y;
    }
    splay(x);
    return last;
  }

  /// 頂点数を返す。O(1)
  int size() const { return static_cast<int>(t.size()); }
  /// v を木の根にする。償却 O(log n)
  void evert(int v) {
    expose(v);
    toggle(v);
    push(v);
  }
  /// v の木の現在の根を返す。償却 O(log n)
  int root(int v) {
    expose(v);
    int x = v;
    while (true) {
      push(x);
      if (at(x).l < 0) break;
      x = at(x).l;
    }
    splay(x);
    return x;
  }
  /// 同じ木か。償却 O(log n)
  bool connected(int u, int v) { return u == v || root(u) == root(v); }
  /// 別の木の u と v を辺で結ぶ。償却 O(log n)
  void link(int u, int v) {
    assert(!connected(u, v));
    evert(u);
    at(u).p = v;
  }
  /// 辺 u–v を除く。償却 O(log n)
  void cut(int u, int v) {
    evert(u);
    expose(v);
    // v の splay 木は u, v の 2 点だけで、u が左の子
    assert(at(v).l == u && at(u).r < 0 && at(u).l < 0);
    at(v).l = -1;
    at(u).p = -1;
    update(v);
  }
  /// 現在の根から見た v の親を返す（根は −1）。償却 O(log n)
  int parent(int v) {
    expose(v);
    int x = at(v).l;
    if (x < 0) return -1;
    while (true) {
      push(x);
      if (at(x).r < 0) break;
      x = at(x).r;
    }
    splay(x);
    return x;
  }
  /// 現在の根での LCA を返す（非連結なら −1）。償却 O(log n)
  int lca(int u, int v) {
    if (!connected(u, v)) return -1;
    expose(u);
    return expose(v);
  }
  /// u から v への道順の頂点値の積を返す（u が根になる）。償却 O(log n)
  S prod(int u, int v) {
    assert(connected(u, v));
    evert(u);
    expose(v);
    return at(v).sum;
  }
  /// v の値を x にする。償却 O(log n)
  void set(int v, S x) {
    expose(v);
    at(v).val = x;
    update(v);
  }
  /// v の値を返す。償却 O(log n)
  S get(int v) const { return t[static_cast<std::size_t>(v)].val; }
};

}  // namespace amentorimaru
// END cpp/include/tree/link_cut_tree.hpp
