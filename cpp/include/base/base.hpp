#pragma once
// BEGIN https://github.com/amentorimaru/library/blob/main/cpp/include/base/base.hpp

// BASE-01 整数型と INF 定数 / BASE-02 chmin・chmax / BASE-03 多次元 vector 生成 / BASE-05 再帰ラムダ
// BASE-06 符号付きサイズ取得 / BASE-07 添字付き走査 / BASE-08 固定容量 vector / BASE-09 多次元配列の一次元化
// （BASE-04 デバッグ出力は base/debug.hpp）
//
// - ll, ull, i128, u128
// - infinity<T>()  整数は max()/2（INF + INF があふれない番兵）、浮動小数点は +∞
//   INF32 = infinity<int>() = 1073741823、INF64 = infinity<long long>() = 4611686018427387903
// - chmin(a, b) / chmax(a, b)  b の方が真に良ければ a = b として真、そうでなければ偽。O(1)
// - make_vec<T>(d1, ..., dk, init)  d1×…×dk の入れ子の vector を init で埋める。例 make_vec<int>(2, 3, -1)
// - rec_lambda(f)  f(self, args...) を自己参照できる関数にする。例 rec_lambda([&](auto&& dfs, int v) -> void {...})(0)
// - isize(c)  c.size() を int にする（空でも 0 から引ける）
// - enumerate(c)  for (auto [i, x] : enumerate(v)) で添字 i（size_t）と要素の参照 x を順に得る
// - StaticVector<T, N>  容量 N の固定長配列上の vector。push_back・pop_back・[]・size・clear・begin/end。各 O(1)
// - FlatIndex<K> f({d1, ..., dK})  f(i1, ..., iK) は行優先の通し番号、f.size() は総要素数、f.unflatten(id) は逆変換
// 型の既定: infinity<T>() の T を省略すると long long。

#include <array>
#include <cassert>
#include <cstddef>
#include <iterator>
#include <limits>
#include <type_traits>
#include <utility>
#include <vector>

namespace amentorimaru {

/// long long の短縮名
using ll = long long;
/// unsigned long long の短縮名
using ull = unsigned long long;
/// __int128 の短縮名
using i128 = __int128;
/// unsigned __int128 の短縮名
using u128 = unsigned __int128;

/// 番兵用の大きな値を返す（整数は max/2 で INF + INF があふれない、浮動小数点は +∞）。O(1)
template <typename T = long long>
constexpr T infinity() {
  if constexpr (std::is_floating_point<T>::value) {
    return std::numeric_limits<T>::infinity();
  } else {
    return std::numeric_limits<T>::max() / 2;
  }
}

/// int の番兵（1073741823）
inline constexpr int INF32 = infinity<int>();
/// long long の番兵（4611686018427387903）
inline constexpr long long INF64 = infinity<long long>();

/// b < a なら a = b として true を返す。O(1)
template <typename T, typename U>
bool chmin(T& a, const U& b) {
  if (b < a) {
    a = b;
    return true;
  }
  return false;
}

/// a < b なら a = b として true を返す。O(1)
template <typename T, typename U>
bool chmax(T& a, const U& b) {
  if (a < b) {
    a = b;
    return true;
  }
  return false;
}

template <typename T>
std::vector<T> make_vec(std::size_t n, const T& init) {
  return std::vector<T>(n, init);
}
/// make_vec<T>(d1, ..., dk, init) で d1×…×dk の入れ子 vector を init で埋めて作る。O(要素数)
template <typename T, typename... Args>
auto make_vec(std::size_t n, Args... rest) {
  static_assert(sizeof...(Args) >= 2);
  return std::vector<decltype(make_vec<T>(rest...))>(n, make_vec<T>(rest...));
}

template <typename F>
struct RecLambda {
  F f;
  template <typename... Args>
  decltype(auto) operator()(Args&&... args) const {
    return f(*this, std::forward<Args>(args)...);
  }
  template <typename... Args>
  decltype(auto) operator()(Args&&... args) {
    return f(*this, std::forward<Args>(args)...);
  }
};
/// f(self, args...) の形のラムダを再帰呼び出しできる関数にする。O(1)
template <typename F>
RecLambda<std::decay_t<F>> rec_lambda(F&& f) {
  return {std::forward<F>(f)};
}

/// c.size() を int で返す。O(1)
template <typename C>
int isize(const C& c) {
  assert(c.size() <= static_cast<std::size_t>(std::numeric_limits<int>::max()));
  return static_cast<int>(c.size());
}

template <typename C>
struct Enumerate {
  C c;
  using It = decltype(std::begin(std::declval<C&>()));
  struct iterator {
    std::size_t i;
    It it;
    auto operator*() const { return std::pair<std::size_t, decltype(*it)>(i, *it); }
    iterator& operator++() {
      ++i, ++it;
      return *this;
    }
    bool operator!=(const iterator& o) const { return it != o.it; }
    bool operator==(const iterator& o) const { return it == o.it; }
  };
  iterator begin() { return {0, std::begin(c)}; }
  iterator end() { return {0, std::end(c)}; }
};
// 左辺値は参照で持ち、右辺値は中に移して持つ
/// for (auto [i, x] : enumerate(v)) で添字と要素の参照を順に得る。O(1)
template <typename C>
Enumerate<C> enumerate(C&& c) {
  return {std::forward<C>(c)};
}

/// 容量 N の固定長配列上の vector（push_back・pop_back・[]・size・clear・begin/end）。各 O(1)
template <typename T, std::size_t N>
struct StaticVector {
  std::array<T, N> a{};
  std::size_t n = 0;
  std::size_t size() const { return n; }
  bool empty() const { return n == 0; }
  static constexpr std::size_t capacity() { return N; }
  void push_back(const T& x) {
    assert(n < N);
    a[n++] = x;
  }
  void pop_back() {
    assert(n > 0);
    --n;
  }
  void clear() { n = 0; }
  T& back() {
    assert(n > 0);
    return a[n - 1];
  }
  T& operator[](std::size_t i) {
    assert(i < n);
    return a[i];
  }
  const T& operator[](std::size_t i) const {
    assert(i < n);
    return a[i];
  }
  T* begin() { return a.data(); }
  T* end() { return a.data() + n; }
  const T* begin() const { return a.data(); }
  const T* end() const { return a.data() + n; }
};

/// K 次元の添字と行優先の通し番号を相互変換する
template <std::size_t K>
struct FlatIndex {
  std::array<std::size_t, K> dims;
  /// 各次元の大きさ d を指定して作る。O(K)
  explicit FlatIndex(const std::array<std::size_t, K>& d) : dims(d) {}
  /// 総要素数を返す。O(K)
  std::size_t size() const {
    std::size_t s = 1;
    for (auto d : dims) s *= d;
    return s;
  }
  /// 添字 (i1, ..., iK) の通し番号を返す。O(K)
  template <typename... I>
  std::size_t operator()(I... idx) const {
    static_assert(sizeof...(I) == K);
    std::array<std::size_t, K> v = {static_cast<std::size_t>(idx)...};
    std::size_t id = 0;
    for (std::size_t k = 0; k < K; k++) {
      assert(v[k] < dims[k]);
      id = id * dims[k] + v[k];
    }
    return id;
  }
  /// 通し番号 id を添字の組に戻す。O(K)
  std::array<std::size_t, K> unflatten(std::size_t id) const {
    assert(id < size());
    std::array<std::size_t, K> v{};
    for (std::size_t k = K; k-- > 0;) {
      v[k] = id % dims[k];
      id /= dims[k];
    }
    return v;
  }
};

}  // namespace amentorimaru
// END cpp/include/base/base.hpp
