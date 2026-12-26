#pragma once
// BEGIN https://github.com/amentorimaru/library/blob/main/cpp/include/graph/mst.hpp

// MST-01 Kruskal 法
// kruskal(n, edges)  無向辺 Edge{from, to, cost, id} の列から最小全域森を作る。cost は総和、
// edges は採用した辺の ID（費用の昇順、同費用は入力順）。連結でなければ各成分の全域木の和。
// Graph g なら kruskal(g.size(), g.edges)。O(n + m log m)
// 型の既定: SpanningForest の型を省略すると long long。

#include <algorithm>
#include <cstddef>
#include <numeric>
#include <vector>

#include "dsu.hpp"
#include "graph.hpp"

namespace amentorimaru {

/// 全域森（費用の総和 cost と採用した辺番号 edges）
template <typename T = long long>
struct SpanningForest {
  T cost = 0;
  std::vector<int> edges;
};

/// 最小全域森を返す（Kruskal 法）。O(n + m log m)
template <typename T>
SpanningForest<T> kruskal(int n, const std::vector<Edge<T>>& edges) {
  std::vector<std::size_t> ord(edges.size());
  std::iota(ord.begin(), ord.end(), std::size_t{0});
  std::stable_sort(ord.begin(), ord.end(), [&](std::size_t a, std::size_t b) { return edges[a].cost < edges[b].cost; });
  DSU d(n);
  SpanningForest<T> res;
  for (std::size_t i : ord) {
    if (d.same(edges[i].from, edges[i].to)) continue;
    d.merge(edges[i].from, edges[i].to);
    res.cost += edges[i].cost;
    res.edges.push_back(edges[i].id);
  }
  return res;
}

}  // namespace amentorimaru
// END cpp/include/graph/mst.hpp
