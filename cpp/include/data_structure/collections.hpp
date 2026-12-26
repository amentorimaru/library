#pragma once
// BEGIN https://github.com/amentorimaru/library/blob/main/cpp/include/data_structure/collections.hpp

// QUEUE-04 SWAG deque / QUEUE-05 削除可能ヒープ / QUEUE-06 meld 可能ヒープ / QUEUE-07 両端優先度付きキュー
// QUEUE-08 中央値と絶対偏差和 / QUEUE-09 上位 K 個の和 / QUEUE-10 区間集合 / QUEUE-11 区間ラベル管理
// QUEUE-12 動的 mex / QUEUE-13 順序統計木 / QUEUE-14 整数の predecessor 集合
//
// - SWAGDeque<T, Op> d(op, e)  push_front / push_back / pop_front / pop_back / front / back / size / fold()
//   （先頭から順に op で畳んだ値、空なら e）。片側が空になったら残りを半分に分け直す。各 償却 O(1)
// - ErasableHeap<T, Cmp = std::less<T>> h  priority_queue と同じ向き（既定は最大が top）。push / erase（入っている値）/
//   top / pop / size。削除は遅延し 償却 O(log n)
// - LeftistHeap<T, Cmp = std::less<T>> h  複数のヒープを節点番号で表す（-1 が空）。make(x)、meld(a, b)、
//   top(a)（Cmp で最小）、pop(a)（新しい根を返す）、push(a, x)。meld は破壊的。各 O(log n)
// - DoubleEndedPQ<T> q  push、min()・max()、pop_min()・pop_max()、size。参照 O(1)、更新 O(log n)
// - MedianKeeper<T> m  insert / erase（入っている値）/ median()（下側の中央値、非空）/
//   abs_sum()（Σ |x - median|）/ size。更新 O(log n)、参照 O(1)
// - TopKSum<T> s(k)  insert / erase / sum()（大きい方から min(k, 個数) 個の和）/ size。更新 O(log n)
// - IntervalSet<T> s  半開区間 [l, r) の和集合を互いに素な区間で持つ。insert(l, r)、erase(l, r)、contains(x)、
//   covered()（被覆長）、find(x)（x を含む区間、無ければ std::nullopt）、next_free(x)（x 以上で含まれない最小値）、
//   intervals() 一覧。変更で k 個の区間に触れて O((k + 1) log n)
// - IntervalMap<T, V> m(lo, hi, init)  [lo, hi) を色で塗り分ける。assign(l, r, v, f) は [l, r) を v にし、
//   上書きされた各区間について f(l', r', 旧色) を呼ぶ。get(x)、segments(l, r) で [l, r) 内の {l', r', 色} の列。
//   隣接する同色区間は併合する。O((k + 1) log n)
// - DynamicMex m(N)  0..N-1 の値の多重集合（範囲外の値は数えるだけで mex に影響しない）。insert / erase / mex()。
//   O(log N)
// - OrderedMultiset<T> s  乱択 treap。insert、erase（1 個、あれば真）、count_less(x)、count(x)、kth(k)（0 始まり）、size。
//   各 期待 O(log n)
// - IntegerSet s(N)  [0, N) の整数集合を 64 分木のビット列で持つ。insert / erase / contains / next(x)（x 以上の最小、
//   無ければ -1）/ prev(x)（x 以下の最大、無ければ -1）/ size。各 O(log_64 N)
// 型の既定: DoubleEndedPQ・MedianKeeper・TopKSum・IntervalSet・IntervalMap<T, V>・OrderedMultiset の型を省略すると long long。

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <map>
#include <optional>
#include <queue>
#include <set>
#include <tuple>
#include <utility>
#include <vector>

#include "../random/random.hpp"

namespace amentorimaru {

/// 両端に出し入れでき、全体を op で畳んだ値を取れる deque（SWAG）
template <typename T, typename Op>
struct SWAGDeque {
  // front 側: f は先頭に近いほど末尾、fa[i] = f[i] から先頭方向… の積（f[i] op … op f[0] の順序に注意）
  std::vector<T> f, b, fa, ba;  // fa[i] = f[i] * f[i-1] * … * f[0]（列の順序で）、ba[i] = b[0] * … * b[i]
  Op op;
  T e;

  /// 結合的な op と単位元 e で空の deque を作る
  SWAGDeque(Op op_, T e_) : op(op_), e(e_) {}
  /// 要素数を返す。O(1)
  std::size_t size() const { return f.size() + b.size(); }
  /// 空か。O(1)
  bool empty() const { return size() == 0; }
  /// 先頭に追加する。償却 O(1)
  void push_front(const T& x) {
    f.push_back(x);
    fa.push_back(fa.empty() ? x : op(x, fa.back()));
  }
  /// 末尾に追加する。償却 O(1)
  void push_back(const T& x) {
    b.push_back(x);
    ba.push_back(ba.empty() ? x : op(ba.back(), x));
  }
  // 列全体 (f の逆順) + b を、先頭側 k 個を f、残りを b に分け直す
  void rebuild(std::vector<T> all, std::size_t k) {
    f.clear(), fa.clear(), b.clear(), ba.clear();
    for (std::size_t i = k; i-- > 0;) push_front(all[i]);
    for (std::size_t i = k; i < all.size(); i++) push_back(all[i]);
  }
  /// 中身を先頭から順に返す。O(n)
  std::vector<T> sequence() const {
    std::vector<T> all(f.rbegin(), f.rend());
    all.insert(all.end(), b.begin(), b.end());
    return all;
  }
  /// 先頭を返す。O(1)
  const T& front() const { return f.empty() ? b.front() : f.back(); }
  /// 末尾を返す。O(1)
  const T& back() const { return b.empty() ? f.front() : b.back(); }
  /// 先頭を削除する。償却 O(1)
  void pop_front() {
    assert(!empty());
    if (f.empty()) {
      auto all = sequence();
      rebuild(all, (all.size() + 1) / 2);
    }
    f.pop_back();
    fa.pop_back();
  }
  /// 末尾を削除する。償却 O(1)
  void pop_back() {
    assert(!empty());
    if (b.empty()) {
      auto all = sequence();
      rebuild(all, all.size() / 2);
    }
    b.pop_back();
    ba.pop_back();
  }
  /// 先頭から順に op で畳んだ値を返す（空なら e）。O(1)
  T fold() const {
    if (f.empty()) return ba.empty() ? e : ba.back();
    if (b.empty()) return fa.back();
    return op(fa.back(), ba.back());
  }
};

/// 任意の値を削除できるヒープ（既定は最大が top）
template <typename T, typename Cmp = std::less<T>>
struct ErasableHeap {
  std::priority_queue<T, std::vector<T>, Cmp> q, del;
  std::size_t n = 0;

  void normalize() {
    while (!del.empty() && !q.empty() && !Cmp{}(q.top(), del.top()) && !Cmp{}(del.top(), q.top())) q.pop(), del.pop();
  }
  /// x を追加する。O(log n)
  void push(const T& x) { q.push(x), n++; }
  /// 入っている値 x を 1 個削除する。償却 O(log n)
  void erase(const T& x) { del.push(x), n--, normalize(); }
  /// 先頭（既定は最大）を返す。償却 O(log n)
  const T& top() {
    normalize();
    return q.top();
  }
  /// 先頭を削除する。償却 O(log n)
  void pop() {
    normalize();
    q.pop();
    n--;
    normalize();
  }
  /// 要素数を返す。O(1)
  std::size_t size() const { return n; }
  /// 空か。O(1)
  bool empty() const { return n == 0; }
};

/// 併合できるヒープ（Leftist Heap）。ヒープは根の節点番号で表し、−1 が空
template <typename T, typename Cmp = std::less<T>>
struct LeftistHeap {
  struct Node {
    T val;
    int l, r, rank;
  };
  std::vector<Node> t;
  Cmp cmp;

  /// x だけのヒープを作り、その根を返す。O(1)
  int make(const T& x) {
    t.push_back(Node{x, -1, -1, 1});
    return static_cast<int>(t.size()) - 1;
  }
  int rk(int x) const { return x < 0 ? 0 : t[static_cast<std::size_t>(x)].rank; }
  /// ヒープ a と b を併合した根を返す（破壊的）。O(log n)
  int meld(int a, int b) {
    if (a < 0) return b;
    if (b < 0) return a;
    // 右の背骨に沿って併合する（再帰なし）
    std::vector<int> path;
    int root = -1, cur = -1;
    while (a >= 0 && b >= 0) {
      if (cmp(t[static_cast<std::size_t>(b)].val, t[static_cast<std::size_t>(a)].val)) std::swap(a, b);
      if (cur < 0) root = a;
      else t[static_cast<std::size_t>(cur)].r = a;
      path.push_back(a);
      cur = a;
      a = t[static_cast<std::size_t>(a)].r;
    }
    t[static_cast<std::size_t>(cur)].r = a >= 0 ? a : b;
    for (std::size_t i = path.size(); i-- > 0;) {
      Node& nd = t[static_cast<std::size_t>(path[i])];
      if (rk(nd.l) < rk(nd.r)) std::swap(nd.l, nd.r);
      nd.rank = rk(nd.r) + 1;
    }
    return root;
  }
  /// ヒープ a の最小（Cmp の意味で）を返す。O(1)
  const T& top(int a) const { return t[static_cast<std::size_t>(a)].val; }
  /// ヒープ a の先頭を削除し、新しい根を返す。O(log n)
  int pop(int a) { return meld(t[static_cast<std::size_t>(a)].l, t[static_cast<std::size_t>(a)].r); }
  /// ヒープ a に x を追加し、新しい根を返す。O(log n)
  int push(int a, const T& x) { return meld(a, make(x)); }
};

/// 最小と最大の両方を取り出せる優先度付きキュー
template <typename T = long long>
struct DoubleEndedPQ {
  std::multiset<T> s;
  /// x を追加する。O(log n)
  void push(const T& x) { s.insert(x); }
  /// 最小値を返す。O(1)
  const T& min() const { return *s.begin(); }
  /// 最大値を返す。O(1)
  const T& max() const { return *s.rbegin(); }
  /// 最小値を 1 個削除する。O(log n)
  void pop_min() { s.erase(s.begin()); }
  /// 最大値を 1 個削除する。O(log n)
  void pop_max() { s.erase(std::prev(s.end())); }
  /// 要素数を返す。O(1)
  std::size_t size() const { return s.size(); }
  /// 空か。O(1)
  bool empty() const { return s.empty(); }
};

/// 中央値と、中央値からの絶対偏差の和を保つ多重集合
template <typename T = long long>
struct MedianKeeper {
  std::multiset<T> lo, hi;  // lo の最大が中央値。|lo| = |hi| または |hi| + 1
  T slo{}, shi{};

  void balance() {
    while (lo.size() > hi.size() + 1) {
      auto it = std::prev(lo.end());
      slo -= *it, shi += *it;
      hi.insert(*it);
      lo.erase(it);
    }
    while (hi.size() > lo.size()) {
      auto it = hi.begin();
      shi -= *it, slo += *it;
      lo.insert(*it);
      hi.erase(it);
    }
  }
  /// x を追加する。O(log n)
  void insert(const T& x) {
    if (lo.empty() || !(*lo.rbegin() < x)) lo.insert(x), slo += x;
    else hi.insert(x), shi += x;
    balance();
  }
  /// 入っている値 x を 1 個削除する。O(log n)
  void erase(const T& x) {
    auto it = lo.find(x);
    if (it != lo.end()) {
      lo.erase(it), slo -= x;
    } else {
      auto jt = hi.find(x);
      assert(jt != hi.end());
      hi.erase(jt), shi -= x;
    }
    balance();
  }
  /// 要素数を返す。O(1)
  std::size_t size() const { return lo.size() + hi.size(); }
  /// 下側の中央値を返す（非空）。O(1)
  const T& median() const { return *lo.rbegin(); }
  /// Σ |x − 中央値| を返す。O(1)
  T abs_sum() const {
    const T m = median();
    return m * static_cast<T>(lo.size()) - slo + shi - m * static_cast<T>(hi.size());
  }
};

/// 大きい方から k 個の和を保つ多重集合
template <typename T = long long>
struct TopKSum {
  std::size_t k;
  std::multiset<T> top, rest;  // top は大きい方 k 個
  T s{};

  /// k を指定して作る
  explicit TopKSum(std::size_t k_) : k(k_) {}
  void balance() {
    while (top.size() > k) {
      auto it = top.begin();
      s -= *it;
      rest.insert(*it);
      top.erase(it);
    }
    while (top.size() < k && !rest.empty()) {
      auto it = std::prev(rest.end());
      s += *it;
      top.insert(*it);
      rest.erase(it);
    }
    if (!top.empty() && !rest.empty() && *top.begin() < *rest.rbegin()) {
      auto a = top.begin();
      auto b = std::prev(rest.end());
      const T x = *a, y = *b;
      top.erase(a), rest.erase(b);
      top.insert(y), rest.insert(x);
      s += y - x;
    }
  }
  /// x を追加する。O(log n)
  void insert(const T& x) {
    top.insert(x), s += x;
    balance();
  }
  /// 入っている値 x を 1 個削除する。O(log n)
  void erase(const T& x) {
    auto it = rest.find(x);
    if (it != rest.end()) {
      rest.erase(it);
    } else {
      auto jt = top.find(x);
      assert(jt != top.end());
      top.erase(jt), s -= x;
    }
    balance();
  }
  /// 大きい方から min(k, 個数) 個の和を返す。O(1)
  T sum() const { return s; }
  /// 要素数を返す。O(1)
  std::size_t size() const { return top.size() + rest.size(); }
};

/// 半開区間の和集合を互いに素な区間で持つ集合
template <typename T = long long>
struct IntervalSet {
  std::map<T, T> m;  // 左端 → 右端
  T total{};

  /// [l, r) を加える。O((触れた区間数 + 1) log n)
  void insert(T l, T r) {
    if (!(l < r)) return;
    auto it = m.upper_bound(l);
    if (it != m.begin()) {
      auto p = std::prev(it);
      if (!(p->second < l)) {  // 接するか重なる
        l = p->first;
        r = std::max(r, p->second);
        total -= p->second - p->first;
        it = m.erase(p);
      }
    }
    while (it != m.end() && !(r < it->first)) {
      r = std::max(r, it->second);
      total -= it->second - it->first;
      it = m.erase(it);
    }
    m[l] = r;
    total += r - l;
  }
  /// [l, r) を取り除く。O((触れた区間数 + 1) log n)
  void erase(T l, T r) {
    if (!(l < r)) return;
    auto it = m.upper_bound(l);
    if (it != m.begin()) {
      auto p = std::prev(it);
      if (l < p->second) {
        const T pl = p->first, pr = p->second;
        total -= pr - pl;
        m.erase(p);
        if (pl < l) m[pl] = l, total += l - pl;
        if (r < pr) m[r] = pr, total += pr - r;
        it = m.upper_bound(l);
      }
    }
    while (it != m.end() && it->first < r) {
      const T pl = it->first, pr = it->second;
      total -= pr - pl;
      it = m.erase(it);
      if (r < pr) {
        m[r] = pr;
        total += pr - r;
        break;
      }
    }
  }
  /// x を含む区間を返す（無ければ nullopt）。O(log n)
  std::optional<std::pair<T, T>> find(T x) const {
    auto it = m.upper_bound(x);
    if (it == m.begin()) return std::nullopt;
    --it;
    if (x < it->second) return std::make_pair(it->first, it->second);
    return std::nullopt;
  }
  /// x が含まれるか。O(log n)
  bool contains(T x) const { return find(x).has_value(); }
  /// 被覆された長さの合計を返す。O(1)
  T covered() const { return total; }
  /// x 以上で含まれない最小の値を返す。O(log n)
  T next_free(T x) const {
    auto f = find(x);
    return f ? f->second : x;
  }
  /// 区間の一覧を昇順で返す。O(区間数)
  std::vector<std::pair<T, T>> intervals() const { return {m.begin(), m.end()}; }
};

/// [lo, hi) を区間ごとに色で塗り分けて持つ（隣接する同色は併合）
template <typename T = long long, typename V = long long>
struct IntervalMap {
  std::map<T, V> m;  // 左端 → 色（右端は次のキー）
  T lo, hi;

  /// [lo, hi) 全体を init で塗った状態で作る
  IntervalMap(T lo_, T hi_, V init) : lo(lo_), hi(hi_) {
    assert(lo_ < hi_);
    m[lo] = init;
    m[hi] = init;  // 番兵
  }
  typename std::map<T, V>::iterator split(T x) {
    auto it = m.lower_bound(x);
    if (it != m.end() && it->first == x) return it;
    --it;
    return m.emplace_hint(std::next(it), x, it->second);
  }
  /// [l, r) を v で塗り、上書きされた各区間で f(l', r', 旧色) を呼ぶ。O((区間数 + 1) log n)
  template <typename F>
  void assign(T l, T r, V v, F f) {
    assert(lo <= l && l <= r && r <= hi);
    if (!(l < r)) return;
    auto a = split(l), b = split(r);
    for (auto it = a; it != b; ++it) f(it->first, std::next(it)->first, it->second);
    m.erase(a, b);
    auto it = m.emplace(l, v).first;
    // 同色の隣を併合（番兵 hi は残す）
    auto nx = std::next(it);
    if (nx->first != hi && nx->second == v) m.erase(nx);
    if (it != m.begin() && std::prev(it)->second == v) m.erase(it);
  }
  /// [l, r) を v で塗る。O((区間数 + 1) log n)
  void assign(T l, T r, V v) {
    assign(l, r, v, [](T, T, const V&) {});
  }
  /// x の色を返す。O(log n)
  const V& get(T x) const {
    assert(lo <= x && x < hi);
    return std::prev(m.upper_bound(x))->second;
  }
  /// [l, r) 内の {l', r', 色} の列を返す。O(区間数 + log n)
  std::vector<std::tuple<T, T, V>> segments(T l, T r) const {
    std::vector<std::tuple<T, T, V>> res;
    if (!(l < r)) return res;
    auto it = std::prev(m.upper_bound(l));
    for (; it->first < r; ++it) {
      const T a = std::max(l, it->first), b = std::min(r, std::next(it)->first);
      if (a < b) res.emplace_back(a, b, it->second);
    }
    return res;
  }
};

/// 多重集合の mex を保つ（値 0..N−1 が対象）
struct DynamicMex {
  int n;
  std::vector<int> cnt;
  std::set<int> missing;
  std::map<long long, int> outside;

  /// 値の範囲 N を指定して作る。O(N log N)
  explicit DynamicMex(int n_) : n(n_), cnt(static_cast<std::size_t>(n_), 0) {
    for (int i = 0; i <= n; i++) missing.insert(i);
  }
  /// x を追加する。O(log N)
  void insert(long long x) {
    if (x < 0 || x >= n) {
      outside[x]++;
      return;
    }
    if (cnt[static_cast<std::size_t>(x)]++ == 0) missing.erase(static_cast<int>(x));
  }
  /// x を 1 個削除する。O(log N)
  void erase(long long x) {
    if (x < 0 || x >= n) {
      auto it = outside.find(x);
      assert(it != outside.end());
      if (--it->second == 0) outside.erase(it);
      return;
    }
    assert(cnt[static_cast<std::size_t>(x)] > 0);
    if (--cnt[static_cast<std::size_t>(x)] == 0) missing.insert(static_cast<int>(x));
  }
  /// 含まれない最小の非負整数を返す。O(1)
  int mex() const { return *missing.begin(); }
};

/// 順序統計つき多重集合（乱択 treap）
template <typename T = long long>
struct OrderedMultiset {
  struct Node {
    T key;
    std::uint64_t pri;
    int l, r, sz;
  };
  std::vector<Node> t;
  std::vector<int> free_ids;
  int root = -1;

  int sz(int x) const { return x < 0 ? 0 : t[static_cast<std::size_t>(x)].sz; }
  void upd(int x) { t[static_cast<std::size_t>(x)].sz = 1 + sz(t[static_cast<std::size_t>(x)].l) + sz(t[static_cast<std::size_t>(x)].r); }
  // key < x を左、それ以外を右へ（strict）または key <= x を左（!strict）
  std::pair<int, int> split(int x, const T& k, bool strict) {
    if (x < 0) return {-1, -1};
    Node& nd = t[static_cast<std::size_t>(x)];
    const bool left = strict ? nd.key < k : !(k < nd.key);
    if (left) {
      auto [a, b] = split(nd.r, k, strict);
      t[static_cast<std::size_t>(x)].r = a;
      upd(x);
      return {x, b};
    }
    auto [a, b] = split(nd.l, k, strict);
    t[static_cast<std::size_t>(x)].l = b;
    upd(x);
    return {a, x};
  }
  int merge(int a, int b) {
    if (a < 0) return b;
    if (b < 0) return a;
    if (t[static_cast<std::size_t>(a)].pri > t[static_cast<std::size_t>(b)].pri) {
      t[static_cast<std::size_t>(a)].r = merge(t[static_cast<std::size_t>(a)].r, b);
      upd(a);
      return a;
    }
    t[static_cast<std::size_t>(b)].l = merge(a, t[static_cast<std::size_t>(b)].l);
    upd(b);
    return b;
  }
  /// 要素数を返す。O(1)
  int size() const { return sz(root); }
  /// k を追加する。期待 O(log n)
  void insert(const T& k) {
    int id;
    if (!free_ids.empty()) {
      id = free_ids.back();
      free_ids.pop_back();
      t[static_cast<std::size_t>(id)] = Node{k, random::rng(), -1, -1, 1};
    } else {
      id = static_cast<int>(t.size());
      t.push_back(Node{k, random::rng(), -1, -1, 1});
    }
    auto [a, b] = split(root, k, true);
    root = merge(merge(a, id), b);
  }
  /// k を 1 個削除し、削除できたら true。期待 O(log n)
  bool erase(const T& k) {
    auto [a, bc] = split(root, k, true);
    auto [b, c] = split(bc, k, false);  // b はちょうど k の節点
    bool ok = false;
    if (b >= 0) {
      ok = true;
      free_ids.push_back(b);
      b = merge(t[static_cast<std::size_t>(b)].l, t[static_cast<std::size_t>(b)].r);
    }
    root = merge(merge(a, b), c);
    return ok;
  }
  /// k 未満の個数を返す。期待 O(log n)
  int count_less(const T& k) const {
    int x = root, res = 0;
    while (x >= 0) {
      const Node& nd = t[static_cast<std::size_t>(x)];
      if (nd.key < k) res += sz(nd.l) + 1, x = nd.r;
      else x = nd.l;
    }
    return res;
  }
  /// k 以下の個数を返す。期待 O(log n)
  int count_less_equal(const T& k) const {
    int x = root, res = 0;
    while (x >= 0) {
      const Node& nd = t[static_cast<std::size_t>(x)];
      if (!(k < nd.key)) res += sz(nd.l) + 1, x = nd.r;
      else x = nd.l;
    }
    return res;
  }
  /// k の個数を返す。期待 O(log n)
  int count(const T& k) const { return count_less_equal(k) - count_less(k); }
  /// 小さい方から k 番目（0 始まり）を返す。期待 O(log n)
  const T& kth(int k) const {
    assert(0 <= k && k < size());
    int x = root;
    while (true) {
      const Node& nd = t[static_cast<std::size_t>(x)];
      if (k < sz(nd.l)) {
        x = nd.l;
      } else if (k == sz(nd.l)) {
        return nd.key;
      } else {
        k -= sz(nd.l) + 1;
        x = nd.r;
      }
    }
  }
};

/// [0, N) の整数集合（64 分木のビット列、前後の要素を高速に探す）
struct IntegerSet {
  int n, cnt = 0;
  std::vector<std::vector<std::uint64_t>> b;  // b[0] が葉の段

  /// 範囲 N を指定して作る。O(N / 64)
  explicit IntegerSet(int n_) : n(n_) {
    std::size_t m = static_cast<std::size_t>(n);
    do {
      m = (m + 63) / 64;
      b.emplace_back(std::max<std::size_t>(m, 1), 0);
    } while (m > 1);
  }
  /// x が含まれるか。O(1)
  bool contains(int x) const {
    return b[0][static_cast<std::size_t>(x) >> 6] >> (static_cast<unsigned>(x) & 63) & 1;
  }
  /// x を追加し、新規なら true。O(log_64 N)
  bool insert(int x) {
    assert(0 <= x && x < n);
    if (contains(x)) return false;
    std::size_t i = static_cast<std::size_t>(x);
    for (auto& lv : b) {
      lv[i >> 6] |= std::uint64_t{1} << (i & 63);
      i >>= 6;
    }
    cnt++;
    return true;
  }
  /// x を削除し、あれば true。O(log_64 N)
  bool erase(int x) {
    assert(0 <= x && x < n);
    if (!contains(x)) return false;
    std::size_t i = static_cast<std::size_t>(x);
    for (auto& lv : b) {
      lv[i >> 6] &= ~(std::uint64_t{1} << (i & 63));
      if (lv[i >> 6]) break;
      i >>= 6;
    }
    cnt--;
    return true;
  }
  /// 要素数を返す。O(1)
  int size() const { return cnt; }
  /// x 以上の最小の要素を返す（無ければ −1）。O(log_64 N)
  int next(int x) const {
    if (x < 0) x = 0;
    if (x >= n) return -1;
    std::size_t i = static_cast<std::size_t>(x);
    for (std::size_t d = 0; d < b.size(); d++) {
      if ((i >> 6) >= b[d].size()) return -1;
      const std::uint64_t w = b[d][i >> 6] & (~std::uint64_t{0} << (i & 63));
      if (w) {
        i = (i >> 6 << 6) + static_cast<std::size_t>(__builtin_ctzll(w));
        for (std::size_t e = d; e-- > 0;) i = (i << 6) + static_cast<std::size_t>(__builtin_ctzll(b[e][i]));
        return static_cast<int>(i);
      }
      i = (i >> 6) + 1;
    }
    return -1;
  }
  /// x 以下の最大の要素を返す（無ければ −1）。O(log_64 N)
  int prev(int x) const {
    if (x >= n) x = n - 1;
    if (x < 0) return -1;
    std::size_t i = static_cast<std::size_t>(x);
    for (std::size_t d = 0; d < b.size(); d++) {
      const std::uint64_t mask = (i & 63) == 63 ? ~std::uint64_t{0} : (std::uint64_t{1} << ((i & 63) + 1)) - 1;
      const std::uint64_t w = b[d][i >> 6] & mask;
      if (w) {
        i = (i >> 6 << 6) + static_cast<std::size_t>(63 - __builtin_clzll(w));
        for (std::size_t e = d; e-- > 0;) i = (i << 6) + static_cast<std::size_t>(63 - __builtin_clzll(b[e][i]));
        return static_cast<int>(i);
      }
      if ((i >> 6) == 0) return -1;
      i = (i >> 6) - 1;
    }
    return -1;
  }
};

}  // namespace amentorimaru
// END cpp/include/data_structure/collections.hpp
