#define PROBLEM "https://judge.yosupo.jp/problem/directedmst"
#include <cstdio>

#include "../../cpp/include/graph/mst_extra.hpp"

int main() {
  int n, m, s;
  if (std::scanf("%d %d %d", &n, &m, &s) != 3) return 1;
  std::vector<amentorimaru::Edge<long long>> es;
  for (int i = 0; i < m; i++) {
    int a, b;
    long long c;
    if (std::scanf("%d %d %lld", &a, &b, &c) != 3) return 1;
    es.push_back({a, b, c, i});
  }
  auto r = amentorimaru::directed_mst(n, es, s);
  if (!r) return 1;  // 問題の制約で必ず存在する
  std::printf("%lld\n", r->cost);
  for (int v = 0; v < n; v++) std::printf("%d%c", v == s ? s : r->parent[static_cast<std::size_t>(v)], v + 1 == n ? '\n' : ' ');
}
