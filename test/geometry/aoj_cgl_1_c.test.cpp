#define PROBLEM "https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=CGL_1_C"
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
  P a = rp(), b = rp();
  int q = ri();
  while (q--) {
    int c = A::ccw(a, b, rp());
    std::puts(c == 1 ? "COUNTER_CLOCKWISE" : c == -1 ? "CLOCKWISE" : c == 2 ? "ONLINE_BACK" : c == -2 ? "ONLINE_FRONT" : "ON_SEGMENT");
  }
}
