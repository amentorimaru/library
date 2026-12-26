#pragma once
// BEGIN https://github.com/amentorimaru/library/blob/main/cpp/include/graph/dsu.hpp

// UF-01 DSU と成分数
//
// amentorimaru::DSU。頂点は 0 始まりの int、頂点引数は [0, n)。前提違反は assert で検出。
// | explicit DSU(int n = 0) | n >= 0。単点集合 n 個。時間・空間 O(n)
// | int leader(int v)       | 代表元。併合で変わりうる
// | int merge(int a, int b) | 併合後の代表元。同一成分なら成分数は不変
// | bool same(int a, int b) | 同一成分か
// | int size(int v)         | v の属する成分の頂点数
// | int count() const       | 現在の成分数。O(1)
// | groups()                | 空集合を除く全成分。各成分内は昇順、成分間の順序は不問。時間・追加空間 O(n)
// leader・merge・same・size は償却 O(α(n))。サイズ併合と経路圧縮。
// 親と負のサイズを一配列に収める（根なら -サイズ、それ以外は親）。

#include <cassert>
#include <utility>
#include <vector>

namespace amentorimaru {

/// Union-Find（素集合データ構造）
struct DSU {
 public:
  /// n 個の単点集合で作る。O(n)
  explicit DSU(int n = 0) : _n(n), _count(n) {
    assert(0 <= n);
    parent_or_size.assign(n, -1);
  }

  /// a と b の成分を併合し、代表元を返す。償却 O(α(n))
  int merge(int a, int b) {
    assert(0 <= a && a < _n);
    assert(0 <= b && b < _n);
    int x = leader(a), y = leader(b);
    if (x == y) return x;
    if (-parent_or_size[x] < -parent_or_size[y]) std::swap(x, y);
    parent_or_size[x] += parent_or_size[y];
    parent_or_size[y] = x;
    --_count;
    return x;
  }

  /// 同じ成分か。償却 O(α(n))
  bool same(int a, int b) {
    assert(0 <= a && a < _n);
    assert(0 <= b && b < _n);
    return leader(a) == leader(b);
  }

  /// 代表元を返す。償却 O(α(n))
  int leader(int v) {
    assert(0 <= v && v < _n);
    int root = v;
    while (parent_or_size[root] >= 0) root = parent_or_size[root];
    while (parent_or_size[v] >= 0) {
      int next = parent_or_size[v];
      parent_or_size[v] = root;
      v = next;
    }
    return root;
  }

  /// v の成分の大きさを返す。償却 O(α(n))
  int size(int v) {
    assert(0 <= v && v < _n);
    return -parent_or_size[leader(v)];
  }

  /// 成分の数を返す。O(1)
  int count() const { return _count; }

  /// 全成分の頂点の列（各成分は昇順）を返す。O(n)
  std::vector<std::vector<int>> groups() {
    std::vector<int> leader_buf(_n), slot(_n, -1);
    int k = 0;
    for (int v = 0; v < _n; v++) {
      leader_buf[v] = leader(v);
      if (slot[leader_buf[v]] < 0) slot[leader_buf[v]] = k++;
    }
    std::vector<std::vector<int>> result(k);
    for (int v = 0; v < _n; v++) {
      if (leader_buf[v] == v) result[slot[v]].reserve(-parent_or_size[v]);
    }
    for (int v = 0; v < _n; v++) result[slot[leader_buf[v]]].push_back(v);
    return result;
  }

 private:
  int _n;
  int _count;
  std::vector<int> parent_or_size;
};

}  // namespace amentorimaru
// END cpp/include/graph/dsu.hpp
