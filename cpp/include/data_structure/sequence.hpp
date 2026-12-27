#pragma once
// BEGIN https://github.com/amentorimaru/library/blob/main/cpp/include/data_structure/sequence.hpp

// SEQ-01 暗黙 Treap / SEQ-02 反転・遅延伝播付き列 / SEQ-03 Splay Tree / SEQ-04 永続配列 / SEQ-05 永続スタック
// SEQ-06 永続キュー / SEQ-07 動的 bitset / SEQ-08 Binary Trie と全体 xor / SEQ-10 挿入順を保つ集合
//
// - ImplicitTreap<S, F, Op, Mapping, Composition> t(op, e, mapping, composition, id)  列を乱択 treap で持つ。
//   演算は LazySegTree と同じ約束（mapping(f, x)、composition(f, g) は g の後に f）。非可換な op でも reverse できるよう
//   逆順の積も持つ。insert(i, x)、erase(i)、get(i)、set(i, x)、prod(l, r)、apply(l, r, f)、reverse(l, r)、size()、
//   to_vector()。各 期待 O(log n)。make_treap(v, …) で列から構築（O(n)）
// - SplayMap<K, V> m  キーの順序付き辞書（splay 木）。触った節点を根に寄せる。set(k, v)、find(k)（V* か nullptr）、
//   erase(k)、lower_bound(k)（K* か nullptr）、size。各 償却 O(log n)
// - PersistentArray<T> a(v)  版 0 が v。get(ver, i)、set(ver, i, x) は新しい版番号。O(log n)、set ごとに O(log n) 節点
// - PersistentStack<T> s  版 0 は空。push(ver, x)・pop(ver) は新しい版、top(ver)、empty(ver)、size(ver)。O(1)
// - PersistentQueue<T> q  版 0 は空。push(ver, x)・pop(ver) は新しい版、front(ver)、size(ver)。
//   追加の木と祖先表で O(log q)
// - DynamicBitset b(n)  test / set / reset / flip、b[i]（非 const は 1 ビットの reference、const は bool）、&= |= ^= <<= >>=、~、count、any、find_first、find_next(i)（i より後）、
//   resize。演算 O(⌈n / 64⌉)（長さが異なる二項演算は assert）
// - BinaryTrie<B = 30> t  [0, 2^B) の多重集合。insert(x, k = 1)、erase(x, k = 1)、count(x)、size()、
//   xor_all(v)（全要素を x ^ v に置き換える、O(1)）、min_xor(v)・max_xor(v)（min / max (a ^ v)、非空）、kth(k)（0 始まり）、
//   count_less(x)。各 O(B)
// - InsertionOrderedSet<K> s  整数キー。insert（新規なら真）、erase（あれば真）、contains、size、
//   for_each(f) と to_vector() は残っている要素を登録順に。更新 期待 O(1)、列挙 O(n)
// 型の既定: SplayMap<K, V>・PersistentArray・PersistentStack・PersistentQueue・InsertionOrderedSet の型を省略すると long long。

#include <algorithm>
#include <array>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <utility>
#include <vector>

#include "../random/random.hpp"
#include "hash_table.hpp"

namespace amentorimaru {

/// 列を乱択 treap で持ち、挿入・削除・区間作用・区間積・区間反転をする（演算は LazySegTree と同じ約束）
template <typename S, typename F, typename Op, typename Mapping, typename Composition>
struct ImplicitTreap {
  struct Node {
    S val, sum, rsum;
    F lz;
    std::uint64_t pri;
    int l = -1, r = -1, sz = 1;
    bool rev = false, has_lz = false;
  };
  std::vector<Node> t;
  int root = -1;
  Op op;
  S e;
  Mapping mapping;
  Composition composition;
  F id;

  /// 空の列を作る
  ImplicitTreap(Op op_, S e_, Mapping m_, Composition c_, F id_) : op(op_), e(e_), mapping(m_), composition(c_), id(id_) {}

  Node& at(int x) { return t[static_cast<std::size_t>(x)]; }
  int sz(int x) const { return x < 0 ? 0 : t[static_cast<std::size_t>(x)].sz; }
  S sum(int x) const { return x < 0 ? e : t[static_cast<std::size_t>(x)].sum; }
  S rsum(int x) const { return x < 0 ? e : t[static_cast<std::size_t>(x)].rsum; }
  int make(const S& x) {
    t.push_back(Node{x, x, x, id, random::rng(), -1, -1, 1, false, false});
    return static_cast<int>(t.size()) - 1;
  }
  void update(int x) {
    Node& n = at(x);
    n.sz = 1 + sz(n.l) + sz(n.r);
    n.sum = op(op(sum(n.l), n.val), sum(n.r));
    n.rsum = op(op(rsum(n.r), n.val), rsum(n.l));
  }
  void all_apply(int x, const F& f) {
    if (x < 0) return;
    Node& n = at(x);
    n.val = mapping(f, n.val);
    n.sum = mapping(f, n.sum);
    n.rsum = mapping(f, n.rsum);
    n.lz = n.has_lz ? composition(f, n.lz) : f;
    n.has_lz = true;
  }
  void toggle(int x) {
    if (x < 0) return;
    Node& n = at(x);
    std::swap(n.l, n.r);
    std::swap(n.sum, n.rsum);
    n.rev ^= true;
  }
  void push(int x) {
    Node& n = at(x);
    if (n.has_lz) {
      const F f = n.lz;
      all_apply(n.l, f);
      all_apply(at(x).r, f);
      at(x).has_lz = false;
      at(x).lz = id;
    }
    if (at(x).rev) {
      toggle(at(x).l);
      toggle(at(x).r);
      at(x).rev = false;
    }
  }
  std::pair<int, int> split(int x, int k) {  // 先頭 k 個とその残り
    if (x < 0) return {-1, -1};
    push(x);
    if (sz(at(x).l) >= k) {
      auto [a, b] = split(at(x).l, k);
      at(x).l = b;
      update(x);
      return {a, x};
    }
    auto [a, b] = split(at(x).r, k - sz(at(x).l) - 1);
    at(x).r = a;
    update(x);
    return {x, b};
  }
  int merge(int a, int b) {
    if (a < 0) return b;
    if (b < 0) return a;
    if (at(a).pri > at(b).pri) {
      push(a);
      const int r = merge(at(a).r, b);
      at(a).r = r;
      update(a);
      return a;
    }
    push(b);
    const int l = merge(a, at(b).l);
    at(b).l = l;
    update(b);
    return b;
  }
  /// 長さを返す。O(1)
  int size() const { return sz(root); }
  /// 位置 i に x を挿入する。期待 O(log n)
  void insert(int i, const S& x) {
    assert(0 <= i && i <= size());
    const int nd = make(x);
    auto [a, b] = split(root, i);
    root = merge(merge(a, nd), b);
  }
  /// 位置 i を削除する。期待 O(log n)
  void erase(int i) {
    assert(0 <= i && i < size());
    auto [a, bc] = split(root, i);
    auto [b, c] = split(bc, 1);
    (void)b;
    root = merge(a, c);
  }
  // [l, r) を取り出して g(部分木の根) を適用し戻す
  template <typename G>
  void with_range(int l, int r, G g) {
    assert(0 <= l && l <= r && r <= size());
    auto [a, bc] = split(root, l);
    auto [b, c] = split(bc, r - l);
    g(b);
    root = merge(merge(a, b), c);
  }
  /// [l, r) の積を返す。期待 O(log n)
  S prod(int l, int r) {
    S res = e;
    with_range(l, r, [&](int b) { res = sum(b); });
    return res;
  }
  /// [l, r) に作用 f をかける。期待 O(log n)
  void apply(int l, int r, const F& f) {
    with_range(l, r, [&](int b) { all_apply(b, f); });
  }
  /// [l, r) を反転する。期待 O(log n)
  void reverse(int l, int r) {
    with_range(l, r, [&](int b) { toggle(b); });
  }
  /// 位置 i の値を返す。期待 O(log n)
  S get(int i) { return prod(i, i + 1); }
  /// 位置 i の値を x にする。期待 O(log n)
  void set(int i, const S& x) {
    with_range(i, i + 1, [&](int b) {
      at(b).val = x;
      at(b).has_lz = false;
      at(b).lz = id;
      update(b);
    });
  }
  /// 列全体を vector で返す。O(n)
  std::vector<S> to_vector() {
    std::vector<S> res;
    std::vector<std::pair<int, bool>> st;  // {節点, 左を処理済みか}
    if (root >= 0) st.push_back({root, false});
    while (!st.empty()) {
      auto [x, done] = st.back();
      st.pop_back();
      if (!done) {
        push(x);
        if (at(x).r >= 0) st.push_back({at(x).r, false});
        st.push_back({x, true});
        if (at(x).l >= 0) st.push_back({at(x).l, false});
      } else {
        res.push_back(at(x).val);
      }
    }
    return res;
  }
};

/// 列 v から ImplicitTreap を作る。O(n)
template <typename S, typename F, typename Op, typename Mapping, typename Composition>
ImplicitTreap<S, F, Op, Mapping, Composition> make_treap(const std::vector<S>& v, Op op, S e, Mapping m, Composition c, F id) {
  ImplicitTreap<S, F, Op, Mapping, Composition> t(op, e, m, c, id);
  // 優先度の降順に並べた直交木（Cartesian tree）を線形で作る
  std::vector<int> st;
  for (const S& x : v) {
    const int nd = t.make(x);
    int last = -1;
    while (!st.empty() && t.at(st.back()).pri < t.at(nd).pri) {
      last = st.back();
      st.pop_back();
    }
    t.at(nd).l = last;
    if (!st.empty()) t.at(st.back()).r = nd;
    st.push_back(nd);
  }
  if (!st.empty()) t.root = st[0];
  // 帰りがけ順で集約を更新
  std::vector<std::pair<int, bool>> s2;
  if (t.root >= 0) s2.push_back({t.root, false});
  while (!s2.empty()) {
    auto [x, done] = s2.back();
    s2.pop_back();
    if (done) {
      t.update(x);
      continue;
    }
    s2.push_back({x, true});
    if (t.at(x).l >= 0) s2.push_back({t.at(x).l, false});
    if (t.at(x).r >= 0) s2.push_back({t.at(x).r, false});
  }
  return t;
}

/// 順序付き辞書（splay 木）
template <typename K = long long, typename V = long long>
struct SplayMap {
  struct Node {
    K key;
    V val;
    int l = -1, r = -1, p = -1;
  };
  std::vector<Node> t;
  std::vector<int> free_ids;
  int root = -1, cnt = 0;

  Node& at(int x) { return t[static_cast<std::size_t>(x)]; }
  void rotate(int x) {
    const int p = at(x).p, g = at(p).p;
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
    if (g >= 0) {
      if (at(g).l == p) at(g).l = x;
      else at(g).r = x;
    }
  }
  void splay(int x) {
    while (at(x).p >= 0) {
      const int p = at(x).p, g = at(p).p;
      if (g >= 0) rotate((at(g).l == p) == (at(p).l == x) ? p : x);
      rotate(x);
    }
    root = x;
  }
  // k 以上の最小の節点（無ければ最後に触った節点を根にして -1）
  int lower(const K& k) {
    int x = root, last = -1, res = -1;
    while (x >= 0) {
      last = x;
      if (at(x).key < k) {
        x = at(x).r;
      } else {
        res = x;
        x = at(x).l;
      }
    }
    if (res >= 0) splay(res);
    else if (last >= 0) splay(last);
    return res;
  }
  /// 要素数を返す。O(1)
  std::size_t size() const { return static_cast<std::size_t>(cnt); }
  /// k の値へのポインタを返す（無ければ nullptr）。償却 O(log n)
  V* find(const K& k) {
    const int x = lower(k);
    if (x < 0 || k < at(x).key) return nullptr;
    return &at(x).val;
  }
  /// k 以上の最小のキーへのポインタを返す（無ければ nullptr）。償却 O(log n)
  const K* lower_bound(const K& k) {
    const int x = lower(k);
    return x < 0 ? nullptr : &at(x).key;
  }
  /// k の値を v にする（無ければ追加）。償却 O(log n)
  void set(const K& k, const V& v) {
    if (V* p = find(k)) {
      *p = v;
      return;
    }
    int id;
    if (!free_ids.empty()) {
      id = free_ids.back();
      free_ids.pop_back();
      at(id) = Node{k, v, -1, -1, -1};
    } else {
      id = static_cast<int>(t.size());
      t.push_back(Node{k, v, -1, -1, -1});
    }
    cnt++;
    if (root < 0) {
      root = id;
      return;
    }
    // 根は k より大きい最小（lower の結果）か、全て k 未満なら最大付近の節点
    const int r = root;
    if (k < at(r).key) {
      at(id).l = at(r).l;
      if (at(r).l >= 0) at(at(r).l).p = id;
      at(r).l = -1;
      at(id).r = r;
      at(r).p = id;
    } else {
      at(id).r = at(r).r;
      if (at(r).r >= 0) at(at(r).r).p = id;
      at(r).r = -1;
      at(id).l = r;
      at(r).p = id;
    }
    root = id;
  }
  /// k を削除し、あれば true。償却 O(log n)
  bool erase(const K& k) {
    const int x = lower(k);
    if (x < 0 || k < at(x).key) return false;
    // x は根
    const int l = at(x).l, r = at(x).r;
    if (l >= 0) at(l).p = -1;
    if (r >= 0) at(r).p = -1;
    if (l < 0) {
      root = r;
    } else {
      int m = l;
      while (at(m).r >= 0) m = at(m).r;
      root = l;
      splay(m);
      at(m).r = r;
      if (r >= 0) at(r).p = m;
    }
    free_ids.push_back(x);
    cnt--;
    return true;
  }
};

/// 永続配列（版ごとの値を残す）
template <typename T = long long>
struct PersistentArray {
  struct Node {
    T val;
    int l, r;
  };
  int n;
  std::vector<Node> t;
  std::vector<int> roots;

  /// 列 v を版 0 として作る。O(n)
  explicit PersistentArray(const std::vector<T>& v) : n(static_cast<int>(v.size())) {
    assert(n >= 1);
    roots.push_back(build(v, 0, n));
  }
  int build(const std::vector<T>& v, int l, int r) {
    if (r - l == 1) {
      t.push_back(Node{v[static_cast<std::size_t>(l)], -1, -1});
      return static_cast<int>(t.size()) - 1;
    }
    const int m = (l + r) / 2;
    const int a = build(v, l, m), b = build(v, m, r);
    t.push_back(Node{T{}, a, b});
    return static_cast<int>(t.size()) - 1;
  }
  /// 版の数を返す。O(1)
  int versions() const { return static_cast<int>(roots.size()); }
  /// 版 ver の a[i] を返す。O(log n)
  const T& get(int ver, int i) const {
    assert(0 <= i && i < n);
    int x = roots[static_cast<std::size_t>(ver)], l = 0, r = n;
    while (r - l > 1) {
      const int m = (l + r) / 2;
      if (i < m) x = t[static_cast<std::size_t>(x)].l, r = m;
      else x = t[static_cast<std::size_t>(x)].r, l = m;
    }
    return t[static_cast<std::size_t>(x)].val;
  }
  /// 版 ver の a[i] を v にした新しい版の番号を返す。O(log n)
  int set(int ver, int i, const T& v) {
    assert(0 <= i && i < n);
    std::vector<std::pair<int, bool>> path;
    int x = roots[static_cast<std::size_t>(ver)], l = 0, r = n;
    while (r - l > 1) {
      const int m = (l + r) / 2;
      path.push_back({x, i >= m});
      if (i < m) x = t[static_cast<std::size_t>(x)].l, r = m;
      else x = t[static_cast<std::size_t>(x)].r, l = m;
    }
    t.push_back(Node{v, -1, -1});
    int cur = static_cast<int>(t.size()) - 1;
    for (std::size_t k = path.size(); k-- > 0;) {
      Node nd = t[static_cast<std::size_t>(path[k].first)];
      if (path[k].second) nd.r = cur;
      else nd.l = cur;
      t.push_back(nd);
      cur = static_cast<int>(t.size()) - 1;
    }
    roots.push_back(cur);
    return static_cast<int>(roots.size()) - 1;
  }
};

/// 永続スタック（版 0 は空）
template <typename T = long long>
struct PersistentStack {
  struct Node {
    T val;
    int next, size;
  };
  std::vector<Node> t;
  std::vector<int> head{-1};  // 版 → 先頭節点

  /// 版 ver に x を積んだ新しい版の番号を返す。O(1)
  int push(int ver, const T& x) {
    const int h = head[static_cast<std::size_t>(ver)];
    t.push_back(Node{x, h, h < 0 ? 1 : t[static_cast<std::size_t>(h)].size + 1});
    head.push_back(static_cast<int>(t.size()) - 1);
    return static_cast<int>(head.size()) - 1;
  }
  /// 版 ver から 1 個取り除いた新しい版の番号を返す。O(1)
  int pop(int ver) {
    const int h = head[static_cast<std::size_t>(ver)];
    assert(h >= 0);
    head.push_back(t[static_cast<std::size_t>(h)].next);
    return static_cast<int>(head.size()) - 1;
  }
  /// 版 ver が空か。O(1)
  bool empty(int ver) const { return head[static_cast<std::size_t>(ver)] < 0; }
  /// 版 ver の要素数を返す。O(1)
  int size(int ver) const {
    const int h = head[static_cast<std::size_t>(ver)];
    return h < 0 ? 0 : t[static_cast<std::size_t>(h)].size;
  }
  /// 版 ver の先頭を返す。O(1)
  const T& top(int ver) const { return t[static_cast<std::size_t>(head[static_cast<std::size_t>(ver)])].val; }
};

/// 永続キュー（版 0 は空）
template <typename T = long long>
struct PersistentQueue {
  // 追加した要素を木で持つ（親が 1 つ前の要素）。版は {末尾の節点, 大きさ}
  std::vector<T> val;
  std::vector<int> depth;
  std::vector<std::vector<int>> up;  // up[v][k] は 2^k 個上
  std::vector<std::pair<int, int>> ver{{-1, 0}};

  int ancestor(int v, int k) const {
    for (std::size_t i = 0; k > 0; i++, k >>= 1) {
      if (k & 1) v = up[static_cast<std::size_t>(v)][i];
    }
    return v;
  }
  /// 版 vr の末尾に x を加えた新しい版の番号を返す。O(log q)
  int push(int vr, const T& x) {
    auto [back, sz] = ver[static_cast<std::size_t>(vr)];
    const int id = static_cast<int>(val.size());
    val.push_back(x);
    depth.push_back(back < 0 ? 0 : depth[static_cast<std::size_t>(back)] + 1);
    std::vector<int> u;
    if (back >= 0) {
      u.push_back(back);
      for (std::size_t k = 0;; k++) {
        const auto& pu = up[static_cast<std::size_t>(u[k])];
        if (k >= pu.size()) break;
        u.push_back(pu[k]);
      }
    }
    up.push_back(std::move(u));
    ver.push_back({id, sz + 1});
    return static_cast<int>(ver.size()) - 1;
  }
  /// 版 vr の先頭を除いた新しい版の番号を返す。O(1)
  int pop(int vr) {
    auto [back, sz] = ver[static_cast<std::size_t>(vr)];
    assert(sz > 0);
    ver.push_back({sz == 1 ? -1 : back, sz - 1});
    return static_cast<int>(ver.size()) - 1;
  }
  /// 版 vr の要素数を返す。O(1)
  int size(int vr) const { return ver[static_cast<std::size_t>(vr)].second; }
  /// 版 vr が空か。O(1)
  bool empty(int vr) const { return size(vr) == 0; }
  /// 版 vr の先頭を返す。O(log q)
  const T& front(int vr) const {
    auto [back, sz] = ver[static_cast<std::size_t>(vr)];
    assert(sz > 0);
    return val[static_cast<std::size_t>(ancestor(back, sz - 1))];
  }
};

/// 長さを実行時に決める bitset
struct DynamicBitset {
  std::size_t n = 0;
  std::vector<std::uint64_t> w;

  /// 長さ n の全 0 で作る。O(n / 64)
  explicit DynamicBitset(std::size_t n_ = 0) : n(n_), w((n_ + 63) / 64, 0) {}
  void trim() {
    if (n % 64 && !w.empty()) w.back() &= (std::uint64_t{1} << (n % 64)) - 1;
  }
  /// 長さを返す。O(1)
  std::size_t size() const { return n; }
  /// 長さを m に変える。O(m / 64)
  void resize(std::size_t m) {
    n = m;
    w.resize((m + 63) / 64, 0);
    trim();
  }
  /// ビット i を返す。O(1)
  bool test(std::size_t i) const { return w[i >> 6] >> (i & 63) & 1; }
  /// ビット i を v にする。O(1)
  void set(std::size_t i, bool v = true) {
    if (v) w[i >> 6] |= std::uint64_t{1} << (i & 63);
    else w[i >> 6] &= ~(std::uint64_t{1} << (i & 63));
  }
  /// ビット i を 0 にする。O(1)
  void reset(std::size_t i) { set(i, false); }
  /// ビット i を反転する。O(1)
  void flip(std::size_t i) { w[i >> 6] ^= std::uint64_t{1} << (i & 63); }

  /// 1 ビットを参照する代理オブジェクト（bool へ変換でき、bool や別のビットを代入できる）
  class reference {
    std::uint64_t* p;
    std::uint64_t m;

   public:
    reference(std::uint64_t* p_, std::size_t i) : p(p_ + (i >> 6)), m(std::uint64_t{1} << (i & 63)) {}
    reference(const reference&) = default;
    /// 参照先のビットを返す。O(1)
    operator bool() const { return (*p & m) != 0; }  // NOLINT（bool への暗黙変換）
    /// 参照先のビットを v にする。O(1)
    reference& operator=(bool v) {
      if (v) *p |= m;
      else *p &= ~m;
      return *this;
    }
    // 右辺のビットの値を書く（参照先は付け替えない）
    reference& operator=(const reference& o) { return *this = static_cast<bool>(o); }
    reference& operator^=(bool v) { return *this = static_cast<bool>(*this) != v; }
    reference& operator|=(bool v) { return *this = static_cast<bool>(*this) || v; }
    reference& operator&=(bool v) { return *this = static_cast<bool>(*this) && v; }
    /// 参照先のビットを反転する。O(1)
    reference& flip() {
      *p ^= m;
      return *this;
    }
    bool operator~() const { return !static_cast<bool>(*this); }
  };
  /// ビット i を読み書きする（0 ≤ i < size()）。非 const は reference、const は bool を返す。O(1)
  reference operator[](std::size_t i) {
    assert(i < n);
    return reference(w.data(), i);
  }
  bool operator[](std::size_t i) const {
    assert(i < n);
    return test(i);
  }
  /// ビットごとの演算 & | ^ ~ << >>（と複合代入）。O(n / 64)
  DynamicBitset& operator&=(const DynamicBitset& o) {
    assert(n == o.n);
    for (std::size_t i = 0; i < w.size(); i++) w[i] &= o.w[i];
    return *this;
  }
  DynamicBitset& operator|=(const DynamicBitset& o) {
    assert(n == o.n);
    for (std::size_t i = 0; i < w.size(); i++) w[i] |= o.w[i];
    return *this;
  }
  DynamicBitset& operator^=(const DynamicBitset& o) {
    assert(n == o.n);
    for (std::size_t i = 0; i < w.size(); i++) w[i] ^= o.w[i];
    return *this;
  }
  DynamicBitset operator~() const {
    DynamicBitset r = *this;
    for (auto& x : r.w) x = ~x;
    r.trim();
    return r;
  }
  DynamicBitset& operator<<=(std::size_t s) {  // 添字が大きい方へ
    if (s >= n) {
      std::fill(w.begin(), w.end(), 0);
      return *this;
    }
    const std::size_t q = s / 64, r = s % 64;
    for (std::size_t i = w.size(); i-- > 0;) {
      std::uint64_t x = i >= q ? w[i - q] << r : 0;
      if (r && i >= q + 1) x |= w[i - q - 1] >> (64 - r);
      w[i] = x;
    }
    trim();
    return *this;
  }
  DynamicBitset& operator>>=(std::size_t s) {
    if (s >= n) {
      std::fill(w.begin(), w.end(), 0);
      return *this;
    }
    const std::size_t q = s / 64, r = s % 64;
    for (std::size_t i = 0; i < w.size(); i++) {
      std::uint64_t x = i + q < w.size() ? w[i + q] >> r : 0;
      if (r && i + q + 1 < w.size()) x |= w[i + q + 1] << (64 - r);
      w[i] = x;
    }
    return *this;
  }
  friend DynamicBitset operator&(DynamicBitset a, const DynamicBitset& b) { return a &= b; }
  friend DynamicBitset operator|(DynamicBitset a, const DynamicBitset& b) { return a |= b; }
  friend DynamicBitset operator^(DynamicBitset a, const DynamicBitset& b) { return a ^= b; }
  friend DynamicBitset operator<<(DynamicBitset a, std::size_t s) { return a <<= s; }
  friend DynamicBitset operator>>(DynamicBitset a, std::size_t s) { return a >>= s; }
  /// 等しいか。O(n / 64)
  bool operator==(const DynamicBitset& o) const { return n == o.n && w == o.w; }
  /// 1 の個数を返す。O(n / 64)
  std::size_t count() const {
    std::size_t c = 0;
    for (auto x : w) c += static_cast<std::size_t>(__builtin_popcountll(x));
    return c;
  }
  /// 1 があるか。O(n / 64)
  bool any() const {
    for (auto x : w) {
      if (x) return true;
    }
    return false;
  }
  // i 以上で最初の 1（無ければ n）
  std::size_t find_from(std::size_t i) const {
    if (i >= n) return n;
    std::size_t b = i >> 6;
    std::uint64_t x = w[b] & (~std::uint64_t{0} << (i & 63));
    while (!x) {
      if (++b == w.size()) return n;
      x = w[b];
    }
    return b * 64 + static_cast<std::size_t>(__builtin_ctzll(x));
  }
  /// 最初の 1 の位置を返す（無ければ n）。O(n / 64)
  std::size_t find_first() const { return find_from(0); }
  /// i より後の最初の 1 の位置を返す（無ければ n）。O(n / 64)
  std::size_t find_next(std::size_t i) const { return find_from(i + 1); }
};

/// [0, 2^B) の整数の多重集合（Binary Trie、全体 xor つき）
template <int B = 30>
struct BinaryTrie {
  struct Node {
    std::array<int, 2> ch{-1, -1};
    int cnt = 0;
  };
  std::vector<Node> t{Node{}};
  std::uint64_t lazy = 0;  // 全要素に xor する値

  /// 要素数を返す。O(1)
  int size() const { return t[0].cnt; }
  /// 全要素を x ^ v に置き換える。O(1)
  void xor_all(std::uint64_t v) { lazy ^= v; }
  /// x を k 個追加する。O(B)
  void insert(std::uint64_t x, int k = 1) {
    assert(x >> B == 0);
    x ^= lazy;
    int v = 0;
    t[0].cnt += k;
    for (int b = B - 1; b >= 0; b--) {
      const std::size_t c = x >> b & 1;
      if (t[static_cast<std::size_t>(v)].ch[c] < 0) {
        t[static_cast<std::size_t>(v)].ch[c] = static_cast<int>(t.size());
        t.emplace_back();
      }
      v = t[static_cast<std::size_t>(v)].ch[c];
      t[static_cast<std::size_t>(v)].cnt += k;
    }
  }
  /// x の個数を返す。O(B)
  int count(std::uint64_t x) const {
    x ^= lazy;
    int v = 0;
    for (int b = B - 1; b >= 0 && v >= 0; b--) v = t[static_cast<std::size_t>(v)].ch[x >> b & 1];
    return v < 0 ? 0 : t[static_cast<std::size_t>(v)].cnt;
  }
  /// x を k 個削除する。O(B)
  void erase(std::uint64_t x, int k = 1) {
    assert(count(x) >= k);
    x ^= lazy;
    int v = 0;
    t[0].cnt -= k;
    for (int b = B - 1; b >= 0; b--) {
      v = t[static_cast<std::size_t>(v)].ch[x >> b & 1];
      t[static_cast<std::size_t>(v)].cnt -= k;
    }
  }
  int cnt(int v) const { return v < 0 ? 0 : t[static_cast<std::size_t>(v)].cnt; }
  // min (a ^ v)。want = 0 なら最小、1 なら最大
  std::uint64_t extreme(std::uint64_t v, int want) const {
    assert(size() > 0);
    v ^= lazy;
    int x = 0;
    std::uint64_t res = 0;
    for (int b = B - 1; b >= 0; b--) {
      std::size_t c = (v >> b & 1) ^ static_cast<std::size_t>(want);
      if (cnt(t[static_cast<std::size_t>(x)].ch[c]) == 0) c ^= 1;
      if ((v >> b & 1) != c) res |= std::uint64_t{1} << b;
      x = t[static_cast<std::size_t>(x)].ch[c];
    }
    return res;
  }
  /// min (a ^ v) を返す（非空）。O(B)
  std::uint64_t min_xor(std::uint64_t v) const { return extreme(v, 0); }
  /// max (a ^ v) を返す（非空）。O(B)
  std::uint64_t max_xor(std::uint64_t v) const { return extreme(v, 1); }
  /// 小さい方から k 番目（0 始まり）を返す。O(B)
  std::uint64_t kth(int k) const {  // xor_all を反映した値の小さい方から k 番目
    assert(0 <= k && k < size());
    int x = 0;
    std::uint64_t res = 0;
    for (int b = B - 1; b >= 0; b--) {
      const std::size_t lo = lazy >> b & 1;  // 値のビットが 0 になる子
      const int c0 = t[static_cast<std::size_t>(x)].ch[lo];
      if (k < cnt(c0)) {
        x = c0;
      } else {
        k -= cnt(c0);
        x = t[static_cast<std::size_t>(x)].ch[lo ^ 1];
        res |= std::uint64_t{1} << b;
      }
    }
    return res;
  }
  /// y 未満の個数を返す。O(B)
  int count_less(std::uint64_t y) const {
    int x = 0, res = 0;
    for (int b = B - 1; b >= 0 && x >= 0; b--) {
      const std::size_t lo = lazy >> b & 1;
      if (y >> b & 1) {
        res += cnt(t[static_cast<std::size_t>(x)].ch[lo]);
        x = t[static_cast<std::size_t>(x)].ch[lo ^ 1];
      } else {
        x = t[static_cast<std::size_t>(x)].ch[lo];
      }
    }
    return res;
  }
};

/// 挿入順を保つ整数キーの集合
template <typename K = long long>
struct InsertionOrderedSet {
  struct Node {
    K key;
    int prev, next;
  };
  std::vector<Node> t;
  std::vector<int> free_ids;
  HashMap<K, int> where;
  int head = -1, tail = -1;

  /// 要素数を返す。O(1)
  std::size_t size() const { return where.size(); }
  /// k を含むか。期待 O(1)
  bool contains(K k) const { return where.contains(k); }
  /// k を末尾に追加し、新規なら true。期待 O(1)
  bool insert(K k) {
    if (where.contains(k)) return false;
    int id;
    if (!free_ids.empty()) {
      id = free_ids.back();
      free_ids.pop_back();
      t[static_cast<std::size_t>(id)] = Node{k, tail, -1};
    } else {
      id = static_cast<int>(t.size());
      t.push_back(Node{k, tail, -1});
    }
    if (tail >= 0) t[static_cast<std::size_t>(tail)].next = id;
    else head = id;
    tail = id;
    where.insert(k, id);
    return true;
  }
  /// k を削除し、あれば true。期待 O(1)
  bool erase(K k) {
    int* p = where.find(k);
    if (!p) return false;
    const int id = *p;
    where.erase(k);
    const Node nd = t[static_cast<std::size_t>(id)];
    if (nd.prev >= 0) t[static_cast<std::size_t>(nd.prev)].next = nd.next;
    else head = nd.next;
    if (nd.next >= 0) t[static_cast<std::size_t>(nd.next)].prev = nd.prev;
    else tail = nd.prev;
    free_ids.push_back(id);
    return true;
  }
  /// 残っている要素を登録順に f へ渡す。O(n)
  template <typename F>
  void for_each(F f) const {
    for (int x = head; x >= 0; x = t[static_cast<std::size_t>(x)].next) f(t[static_cast<std::size_t>(x)].key);
  }
  /// 残っている要素を登録順に返す。O(n)
  std::vector<K> to_vector() const {
    std::vector<K> r;
    for_each([&](K k) { r.push_back(k); });
    return r;
  }
};

}  // namespace amentorimaru
// END cpp/include/data_structure/sequence.hpp
