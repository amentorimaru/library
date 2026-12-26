#define PROBLEM "https://judge.yosupo.jp/problem/cycle_detection_undirected"
#include <cstdio>
#include <vector>

#include "../../cpp/include/graph/graph_extra.hpp"

int main() {
  int n, m;
  if (std::scanf("%d %d", &n, &m) != 2) return 1;
  amentorimaru::Graph<int> g(n);
  for (int i = 0; i < m; i++) {
    int u, v;
    if (std::scanf("%d %d", &u, &v) != 2) return 1;
    g.add_undirected_edge(u, v);
  }
  auto c = amentorimaru::undirected_cycle(g);
  if (!c) {
    std::printf("-1\n");
    return 0;
  }
  const auto& e0 = g.edges[static_cast<std::size_t>((*c)[0])];
  int cur = e0.from;
  if (c->size() >= 2) {
    const auto& e1 = g.edges[static_cast<std::size_t>((*c)[1])];
    if (e0.from == e1.from || e0.from == e1.to) cur = e0.to;  // 2 本目と共有しない方が始点
  }
  std::vector<int> vs;
  for (int id : *c) {
    vs.push_back(cur);
    const auto& e = g.edges[static_cast<std::size_t>(id)];
    cur = e.from == cur ? e.to : e.from;
  }
  std::printf("%zu\n", c->size());
  for (std::size_t i = 0; i < vs.size(); i++) std::printf("%d%c", vs[i], i + 1 == vs.size() ? '\n' : ' ');
  for (std::size_t i = 0; i < c->size(); i++) std::printf("%d%c", (*c)[i], i + 1 == c->size() ? '\n' : ' ');
}
