#pragma once
// BEGIN https://github.com/amentorimaru/library/blob/main/cpp/include/data_structure/queue.hpp

// QUEUE-01 単調スタック / QUEUE-02 スライド最小・最大 / QUEUE-03 SWAG キュー
//
// - next_greater(a) / next_smaller(a) / prev_greater(a) / prev_smaller(a)
//   各 i について、右（左）側で最初に a[j] > a[i]（< a[i]）となる j。無ければ n（-1）。
//   nearest(a, comp, right) は comp(a[i], a[j]) が真になる最も近い j を返す一般形。O(n)
// - sliding_min(a, k) / sliding_max(a, k)  幅 k の全窓 [i, i+k) の最小値・最大値（n-k+1 個）。1 <= k <= n。O(n)
//   例 [4,2,5,1] を幅 3 で → 最小 [2,1]
// - SWAG<T, Op> q(op, e)  push(x) で末尾に追加、pop() で先頭を削除、fold() は先頭から順に op で畳んだ値
//   （空なら e）。op は結合的であればよく、可換でなくてよい。各操作 償却 O(1)

#include <cassert>
#include <cstddef>
#include <deque>
#include <functional>
#include <utility>
#include <vector>

namespace amentorimaru {

/// 各 i について comp(a[i], a[j]) が真になる最も近い j を右（right = true）か左に探す（無ければ n か −1）。O(n)
template <typename T, typename Comp>
std::vector<int> nearest(const std::vector<T>& a, Comp comp, bool right) {
  const int n = static_cast<int>(a.size());
  std::vector<int> res(a.size(), right ? n : -1), st;
  for (int k = 0; k < n; k++) {
    int i = right ? n - 1 - k : k;
    // st には「i より手前側で、まだ答えになり得る位置」が残る
    while (!st.empty() && !comp(a[static_cast<std::size_t>(i)], a[static_cast<std::size_t>(st.back())])) st.pop_back();
    if (!st.empty()) res[static_cast<std::size_t>(i)] = st.back();
    st.push_back(i);
  }
  return res;
}

/// 各 i の右側で最初に a[j] > a[i] となる j を返す（無ければ n）。O(n)
template <typename T>
std::vector<int> next_greater(const std::vector<T>& a) {
  return nearest(a, std::less<T>(), true);
}
/// 各 i の右側で最初に a[j] < a[i] となる j を返す（無ければ n）。O(n)
template <typename T>
std::vector<int> next_smaller(const std::vector<T>& a) {
  return nearest(a, std::greater<T>(), true);
}
/// 各 i の左側で最初に a[j] > a[i] となる j を返す（無ければ −1）。O(n)
template <typename T>
std::vector<int> prev_greater(const std::vector<T>& a) {
  return nearest(a, std::less<T>(), false);
}
/// 各 i の左側で最初に a[j] < a[i] となる j を返す（無ければ −1）。O(n)
template <typename T>
std::vector<int> prev_smaller(const std::vector<T>& a) {
  return nearest(a, std::greater<T>(), false);
}

/// 幅 k の全窓で better の意味の最良値を返す。O(n)
template <typename T, typename Comp>
std::vector<T> sliding_best(const std::vector<T>& a, int k, Comp better) {
  const int n = static_cast<int>(a.size());
  assert(1 <= k && k <= n);
  std::deque<int> dq;
  std::vector<T> res;
  res.reserve(static_cast<std::size_t>(n - k + 1));
  for (int i = 0; i < n; i++) {
    while (!dq.empty() && !better(a[static_cast<std::size_t>(dq.back())], a[static_cast<std::size_t>(i)])) dq.pop_back();
    dq.push_back(i);
    if (dq.front() <= i - k) dq.pop_front();
    if (i >= k - 1) res.push_back(a[static_cast<std::size_t>(dq.front())]);
  }
  return res;
}
/// 幅 k の全窓の最小値を返す（n − k + 1 個）。O(n)
template <typename T>
std::vector<T> sliding_min(const std::vector<T>& a, int k) {
  return sliding_best(a, k, std::less<T>());
}
/// 幅 k の全窓の最大値を返す（n − k + 1 個）。O(n)
template <typename T>
std::vector<T> sliding_max(const std::vector<T>& a, int k) {
  return sliding_best(a, k, std::greater<T>());
}

/// 全体を op で畳んだ値を取れるキュー（SWAG。op は結合的なら非可換でよい）
template <typename T, typename Op>
struct SWAG {
  Op op;
  T e;
  std::vector<T> front_vals, front_fold;  // front は逆順に積む。front_fold[i] は front_vals[i] から先頭までの畳み
  std::vector<T> back_vals;
  T back_fold;

  /// 結合的な op と単位元 e で空のキューを作る
  SWAG(Op op_, T e_) : op(op_), e(e_), back_fold(e_) {}
  /// 要素数を返す。O(1)
  std::size_t size() const { return front_vals.size() + back_vals.size(); }
  /// 空か。O(1)
  bool empty() const { return size() == 0; }
  /// 末尾に x を追加する。O(1)
  void push(const T& x) {
    back_vals.push_back(x);
    back_fold = op(back_fold, x);
  }
  /// 先頭を削除する。償却 O(1)
  void pop() {
    assert(!empty());
    if (front_vals.empty()) {
      while (!back_vals.empty()) {
        T x = std::move(back_vals.back());
        back_vals.pop_back();
        front_fold.push_back(front_fold.empty() ? x : op(x, front_fold.back()));
        front_vals.push_back(std::move(x));
      }
      back_fold = e;
    }
    front_vals.pop_back();
    front_fold.pop_back();
  }
  /// 先頭から順に op で畳んだ値を返す（空なら e）。O(1)
  T fold() const { return front_fold.empty() ? back_fold : op(front_fold.back(), back_fold); }
};

}  // namespace amentorimaru
// END cpp/include/data_structure/queue.hpp
