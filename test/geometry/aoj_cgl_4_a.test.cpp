#define PROBLEM "https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=CGL_4_A"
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
  std::vector<P> g(static_cast<std::size_t>(n));
  for (auto& p : g) p = rp();
  auto h = A::convex_hull(g, true);
  auto it = std::min_element(h.begin(), h.end(), [](const P& a, const P& b) { return a.y != b.y ? a.y < b.y : a.x < b.x; });
  std::rotate(h.begin(), it, h.end());
  std::printf("%zu\n", h.size());
  for (auto& p : h) std::printf("%lld %lld\n", p.x, p.y);
}
