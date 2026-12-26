#define PROBLEM "https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=CGL_5_A"
#define ERROR 1e-6
#include <algorithm>
#include <cstdio>
#include <vector>

#include "../../cpp/include/geometry/circle.hpp"
#include "../../cpp/include/geometry/geometry.hpp"

namespace A = amentorimaru;
using P = A::Point2<long long>;
using D = A::PointD;
static P rp() { P p; if (std::scanf("%lld %lld", &p.x, &p.y) != 2) p = {0, 0}; return p; }
static D rd() { D p; if (std::scanf("%lf %lf", &p.x, &p.y) != 2) p = {0, 0}; return p; }
static int ri() { int x; if (std::scanf("%d", &x) != 1) x = 0; return x; }

int main() {
  (void)rp, (void)rd, (void)ri;
  int n = ri();
  std::vector<D> g(static_cast<std::size_t>(n));
  for (auto& p : g) p = rd();
  auto [d, i, j] = A::closest_pair(g);
  (void)i, (void)j;
  std::printf("%.10f\n", std::sqrt(d));
}
