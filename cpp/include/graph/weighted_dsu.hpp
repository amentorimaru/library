#pragma once
// BEGIN https://github.com/amentorimaru/library/blob/main/cpp/include/graph/weighted_dsu.hpp

// UF-02 重み付き DSU（ポテンシャル付き Union-Find）
//
// WeightedDSU<T> d(n)  各頂点に未知の値 x[v] があり、x[b] - x[a] = w という関係を足していく。
// - merge(a, b, w)  関係を加える。既知の関係と矛盾したら false（状態は変えない）、それ以外は true
// - diff(a, b)      同じ成分なら x[b] - x[a]、別の成分なら std::nullopt（未確定）
// - same / leader / size / count は DSU と同じ。各操作 償却 O(α(n))
// T は加減算ができる型（long long、modint など）。省略すると long long。

#include <cassert>
#include <optional>
#include <utility>
#include <vector>

namespace amentorimaru {

/// ポテンシャル付き Union-Find（x[b] − x[a] = w の関係を管理する）
template <typename T = long long>
struct WeightedDSU {
  /// n 個の単点集合で作る。O(n)
  explicit WeightedDSU(int n = 0) : _n(n), _count(n), parent_or_size(static_cast<std::size_t>(n), -1), pot(static_cast<std::size_t>(n), T(0)) {
    assert(0 <= n);
  }

  /// 代表元を返す。償却 O(α(n))
  int leader(int v) {
    assert(0 <= v && v < _n);
    auto& p = parent_or_size[static_cast<std::size_t>(v)];
    if (p < 0) return v;
    int r = leader(p);
    pot[static_cast<std::size_t>(v)] += pot[static_cast<std::size_t>(p)];  // 親までの差に親から根までの差を足す
    p = r;
    return r;
  }
  // x[v] - x[leader(v)]
  /// x[v] − x[代表元] を返す。償却 O(α(n))
  T weight(int v) {
    leader(v);
    return pot[static_cast<std::size_t>(v)];
  }
  /// 同じ成分か。償却 O(α(n))
  bool same(int a, int b) { return leader(a) == leader(b); }
  /// 成分の大きさを返す。償却 O(α(n))
  int size(int v) { return -parent_or_size[static_cast<std::size_t>(leader(v))]; }
  /// 成分の数を返す。O(1)
  int count() const { return _count; }

  /// 同じ成分なら x[b] − x[a] を返す（別なら nullopt）。償却 O(α(n))
  std::optional<T> diff(int a, int b) {
    if (!same(a, b)) return std::nullopt;
    return weight(b) - weight(a);
  }

  /// x[b] − x[a] = w を加え、矛盾すれば false（状態は変えない）。償却 O(α(n))
  bool merge(int a, int b, T w) {
    // x[b] - x[a] = w を根同士の関係 x[rb] - x[ra] = w + weight(a) - weight(b) に直す
    w += weight(a);
    w -= weight(b);
    int ra = leader(a), rb = leader(b);
    if (ra == rb) return w == T(0);
    auto A = static_cast<std::size_t>(ra), B = static_cast<std::size_t>(rb);
    if (-parent_or_size[A] < -parent_or_size[B]) {
      std::swap(ra, rb), std::swap(A, B);
      w = -w;
    }
    parent_or_size[A] += parent_or_size[B];
    parent_or_size[B] = ra;
    pot[B] = w;
    --_count;
    return true;
  }

 private:
  int _n, _count;
  std::vector<int> parent_or_size;
  std::vector<T> pot;  // 親との差 x[v] - x[parent]
};

}  // namespace amentorimaru
// END cpp/include/graph/weighted_dsu.hpp
