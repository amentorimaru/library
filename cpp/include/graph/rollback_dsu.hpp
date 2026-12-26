#pragma once
// BEGIN https://github.com/amentorimaru/library/blob/main/cpp/include/graph/rollback_dsu.hpp

// UF-03 復元可能 DSU（経路圧縮なし、サイズ併合）
//
// RollbackDSU d(n)
// - merge(a, b)  併合して真、既に同じ成分なら偽。どちらの場合も履歴に 1 件積む。O(log n)
// - undo()       最後の merge を取り消す。O(1)
// - snapshot()   現在の履歴位置。rollback(t) でその時点まで戻す（取り消した回数に比例）
// - leader / same / size / count。O(log n)（count は O(1)）

#include <cassert>
#include <utility>
#include <vector>

namespace amentorimaru {

/// 併合を取り消せる Union-Find
struct RollbackDSU {
  /// n 個の単点集合で作る。O(n)
  explicit RollbackDSU(int n = 0) : _n(n), _count(n), parent_or_size(static_cast<std::size_t>(n), -1) { assert(0 <= n); }

  /// 代表元を返す。O(log n)
  int leader(int v) const {
    assert(0 <= v && v < _n);
    while (parent_or_size[static_cast<std::size_t>(v)] >= 0) v = parent_or_size[static_cast<std::size_t>(v)];
    return v;
  }
  /// 同じ成分か。O(log n)
  bool same(int a, int b) const { return leader(a) == leader(b); }
  /// 成分の大きさを返す。O(log n)
  int size(int v) const { return -parent_or_size[static_cast<std::size_t>(leader(v))]; }
  /// 成分の数を返す。O(1)
  int count() const { return _count; }

  /// 併合して true（同じ成分なら false）。どちらも履歴に積む。O(log n)
  bool merge(int a, int b) {
    int x = leader(a), y = leader(b);
    if (x == y) {
      history.push_back({-1, 0});
      return false;
    }
    if (-parent_or_size[static_cast<std::size_t>(x)] < -parent_or_size[static_cast<std::size_t>(y)]) std::swap(x, y);
    history.push_back({y, parent_or_size[static_cast<std::size_t>(y)]});
    parent_or_size[static_cast<std::size_t>(x)] += parent_or_size[static_cast<std::size_t>(y)];
    parent_or_size[static_cast<std::size_t>(y)] = x;
    --_count;
    return true;
  }

  /// 最後の merge を取り消す。O(1)
  void undo() {
    assert(!history.empty());
    auto [y, old] = history.back();
    history.pop_back();
    if (y < 0) return;
    int x = parent_or_size[static_cast<std::size_t>(y)];
    parent_or_size[static_cast<std::size_t>(x)] -= old;
    parent_or_size[static_cast<std::size_t>(y)] = old;
    ++_count;
  }

  /// 現在の履歴位置を返す。O(1)
  int snapshot() const { return static_cast<int>(history.size()); }
  /// 履歴位置 t まで戻す。O(取り消す回数)
  void rollback(int t) {
    assert(0 <= t && t <= snapshot());
    while (snapshot() > t) undo();
  }

 private:
  int _n, _count;
  std::vector<int> parent_or_size;
  std::vector<std::pair<int, int>> history;  // (併合された根, その旧値)。-1 は何もしなかった merge
};

}  // namespace amentorimaru
// END cpp/include/graph/rollback_dsu.hpp
