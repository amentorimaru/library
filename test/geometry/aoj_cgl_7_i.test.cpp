#define PROBLEM "https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=CGL_7_I"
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
  D a = rd();
  double r1;
  if (std::scanf("%lf", &r1) != 1) return 1;
  D b = rd();
  double r2;
  if (std::scanf("%lf", &r2) != 1) return 1;
  std::printf("%.10f\n", A::circle_intersection_area({a, r1}, {b, r2}));
}
