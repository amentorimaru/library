#define PROBLEM "https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=CGL_7_G"
#define ERROR 1e-5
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
  auto t = *A::common_tangents({a, r1}, {b, r2});
  std::vector<D> v;
  for (auto& e : t) v.push_back(e.first);
  std::sort(v.begin(), v.end(), [](const D& p, const D& q) { return std::abs(p.x - q.x) > 1e-9 ? p.x < q.x : p.y < q.y; });
  for (auto& p : v) std::printf("%.10f %.10f\n", p.x, p.y);
}
