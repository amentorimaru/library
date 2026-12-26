#define PROBLEM "https://judge.yosupo.jp/problem/two_sat"
#include <cstdio>
#include <cstdlib>

#include "../../cpp/include/graph/connectivity.hpp"

int main() {
  int n, m;
  if (std::scanf(" p cnf %d %d", &n, &m) != 2) return 1;
  amentorimaru::TwoSat ts(n);
  for (int i = 0; i < m; i++) {
    int a, b, z;
    if (std::scanf("%d %d %d", &a, &b, &z) != 3) return 1;
    ts.add_clause(std::abs(a) - 1, a > 0, std::abs(b) - 1, b > 0);
  }
  if (!ts.satisfiable()) {
    std::printf("s UNSATISFIABLE\n");
    return 0;
  }
  std::printf("s SATISFIABLE\nv");
  for (int i = 0; i < n; i++) std::printf(" %d", ts.answer()[static_cast<std::size_t>(i)] ? i + 1 : -(i + 1));
  std::printf(" 0\n");
}
