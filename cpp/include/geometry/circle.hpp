#pragma once
// BEGIN https://github.com/amentorimaru/library/blob/main/cpp/include/geometry/circle.hpp

// CIRCLE-01 円の位置関係 / CIRCLE-02 円と直線・円同士の交点 / CIRCLE-03 接線と共通接線 / CIRCLE-04 外心・内心・垂心
// CIRCLE-05 最小包含円 / CIRCLE-06 円の共通部分面積 / CIRCLE-07 凸多角形の切断 / CIRCLE-08 半平面共通部分
// CIRCLE-09 Minkowski 和 / CIRCLE-10 Voronoi 図 / CIRCLE-11 Delaunay 三角形分割 / CIRCLE-12 Manhattan 距離の座標変換
// CIRCLE-13 三次元ベクトルと外積 / CIRCLE-14 三次元凸包
// 円は Circle{中心 c, 半径 r}（double）。点と直線は geometry.hpp のもの。
//
// - circle_relation(c1, c2)  AOJ CGL_7_A と同じ値：4 離れている、3 外接、2 交わる、1 内接、0 含む。一致は -1
// - circle_line_intersection(c, a, b)  交点（0〜2 個、接するとき 1 個）
//   circle_circle_intersection(c1, c2)  交点（0〜2 個）。同じ円なら std::nullopt
// - tangent_points(c, p)  p から引いた接線の接点（p が円外なら 2 個、円周上なら 1 個、内部なら 0 個）
//   common_tangents(c1, c2)  共通接線を {c1 上の接点, c2 上の接点}（接点が一致するときは c1 上の点と方向を示す 2 点目）の列で。
//   同じ円なら std::nullopt
// - circumcenter(a, b, c)、incenter(a, b, c)、orthocenter(a, b, c)（一直線上でない 3 点）、circumcircle、incircle
// - min_enclosing_circle(ps)  乱択増分法で期待 O(n)（入力は内部で並べ替えた写しを使う）
// - circle_intersection_area(c1, c2)  共通部分の面積
// - convex_cut(poly, a, b)  凸多角形（反時計回り）を有向直線 a→b で切り、左側（線上を含む）を返す。O(n)
// - half_plane_intersection(box, hs)  有界凸多角形 box から各半平面（有向直線 {a, b} の左側）を順に切る。O(n²)
// - minkowski_sum(P, Q)  反時計回り凸多角形の和（反時計回り、convex_hull と同じく (x, y) 最小の頂点から）。O(n + m)
// - delaunay(ps)  long long 座標の相異なる点（3 点以上で一直線上でない）の Delaunay 三角形分割。
//   三角形を反時計回りの添字 3 つ組で返す。共円点はどれか一つの分割。Quad-Edge の分割統治で O(n log n)
//   （内部の判定は __int128。|座標| <= 5e8 程度まで）
// - voronoi(ps, lo, hi)  各母点の Voronoi 領域を矩形 [lo, hi] で切った凸多角形（反時計回り）。
//   Delaunay の隣接点だけで切るので O(n log n + Σ 次数²)（母点が 2 点以下なら全点で切る）
// - to_chebyshev(p)  (x + y, x - y)。Manhattan 距離 = 変換後の各座標差の絶対値の最大
// - Point3<T>  + - スカラー倍、dot3、cross3、norm3
// - convex_hull3d(ps)  4 点以上で同一平面上にない点列の凸包の面（外向きに反時計回りの添字 3 つ組）。
//   4 点以上が同一平面上にあると面が三角形に分かれる。各点の追加で全面を走査して O(n²)
// 型の既定: Point3<T> の T を省略すると long long。Point3 q{1, 2, 3} は C++17・C++20 とも Point3<long long>、
// 初期値の型は std::common_type で決めた共通型に default_sum_t をかける（整数だけなら long long、double を含めば double、float だけなら float、long double を含めば long double）。

#include <algorithm>
#include <array>
#include <cassert>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <deque>
#include <limits>
#include <numeric>
#include <optional>
#include <utility>
#include <vector>

#include "../random/random.hpp"
#include "geometry.hpp"

namespace amentorimaru {

/// 円（中心 c、半径 r）
struct Circle {
  PointD c;
  double r;
};

/// 2 円の位置関係（4 離れる、3 外接、2 交わる、1 内接、0 含む、−1 一致）を返す。O(1)
inline int circle_relation(const Circle& a, const Circle& b) {
  double d = abs(a.c - b.c);
  if (sgn(d) == 0 && sgn(a.r - b.r) == 0) return -1;
  if (sgn(d - (a.r + b.r)) > 0) return 4;
  if (sgn(d - (a.r + b.r)) == 0) return 3;
  if (sgn(d - std::abs(a.r - b.r)) > 0) return 2;
  if (sgn(d - std::abs(a.r - b.r)) == 0) return 1;
  return 0;
}

/// 円と直線 ab の交点（0〜2 個）を返す。O(1)
inline std::vector<PointD> circle_line_intersection(const Circle& c, const PointD& a, const PointD& b) {
  PointD h = projection(c.c, a, b);
  double d2 = norm2(h - c.c), r2 = c.r * c.r;
  if (sgn(d2 - r2) > 0) return {};
  PointD u = (b - a) / abs(b - a);
  if (sgn(d2 - r2) == 0) return {h};
  double t = std::sqrt(std::max(0.0, r2 - d2));
  return {h - u * t, h + u * t};
}

/// 2 円の交点を返す（同じ円なら nullopt）。O(1)
inline std::optional<std::vector<PointD>> circle_circle_intersection(const Circle& a, const Circle& b) {
  int rel = circle_relation(a, b);
  if (rel == -1) return std::nullopt;
  if (rel == 4 || rel == 0) return std::vector<PointD>{};
  PointD v = b.c - a.c;
  double d = abs(v);
  double x = (d * d + a.r * a.r - b.r * b.r) / (2 * d);
  double y2 = a.r * a.r - x * x;
  PointD e = v / d, base = a.c + e * x;
  if (rel == 3 || rel == 1) return std::vector<PointD>{base};
  double y = std::sqrt(std::max(0.0, y2));
  PointD n{-e.y, e.x};
  return std::vector<PointD>{base - n * y, base + n * y};
}

/// p から引いた接線の接点を返す。O(1)
inline std::vector<PointD> tangent_points(const Circle& c, const PointD& p) {
  double d2 = norm2(p - c.c), r2 = c.r * c.r;
  if (sgn(d2 - r2) < 0) return {};
  if (sgn(d2 - r2) == 0) return {p};
  // 接点は中心 p、半径 sqrt(d² - r²) の円との交点
  Circle q{p, std::sqrt(d2 - r2)};
  auto r = circle_circle_intersection(c, q);
  return r ? *r : std::vector<PointD>{};
}

/// 2 円の共通接線を返す（同じ円なら nullopt）。O(1)
inline std::optional<std::vector<std::pair<PointD, PointD>>> common_tangents(const Circle& a, const Circle& b) {
  if (circle_relation(a, b) == -1) return std::nullopt;
  std::vector<std::pair<PointD, PointD>> res;
  PointD v = b.c - a.c;
  double d2 = norm2(v);
  // 外接線（sign = 1）と内接線（sign = -1）
  for (int s : {1, -1}) {
    double dr = a.r - s * b.r;
    double h2 = d2 - dr * dr;
    if (sgn(h2) < 0) continue;
    double h = std::sqrt(std::max(0.0, h2));
    for (int t : {1, -1}) {
      PointD n = (v * dr + PointD{-v.y, v.x} * (h * t)) / d2;
      PointD p1 = a.c + n * a.r, p2 = b.c + n * (s * b.r);
      if (sgn(h) == 0) {
        p2 = p1 + PointD{-v.y, v.x};  // 接点が一点：方向を示す 2 点目
        res.push_back({p1, p2});
        break;
      }
      res.push_back({p1, p2});
    }
  }
  return res;
}

/// 外心を返す。O(1)
inline PointD circumcenter(const PointD& a, const PointD& b, const PointD& c) {
  PointD u = b - a, v = c - a;
  double d = 2 * cross(u, v);
  assert(sgn(d) != 0);
  double u2 = norm2(u), v2 = norm2(v);
  return a + PointD{v.y * u2 - u.y * v2, u.x * v2 - v.x * u2} / d;
}
/// 外接円を返す。O(1)
inline Circle circumcircle(const PointD& a, const PointD& b, const PointD& c) {
  PointD o = circumcenter(a, b, c);
  return {o, abs(a - o)};
}
/// 内心を返す。O(1)
inline PointD incenter(const PointD& a, const PointD& b, const PointD& c) {
  double la = abs(b - c), lb = abs(c - a), lc = abs(a - b);
  return (a * la + b * lb + c * lc) / (la + lb + lc);
}
/// 内接円を返す。O(1)
inline Circle incircle(const PointD& a, const PointD& b, const PointD& c) {
  PointD i = incenter(a, b, c);
  return {i, dist_point_line(i, a, b)};
}
/// 垂心を返す。O(1)
inline PointD orthocenter(const PointD& a, const PointD& b, const PointD& c) {
  PointD o = circumcenter(a, b, c);
  return a + b + c - o * 2.0;
}

/// 最小包含円を返す。期待 O(n)
inline Circle min_enclosing_circle(std::vector<PointD> ps) {
  assert(!ps.empty());
  for (std::size_t i = ps.size(); i > 1; i--) std::swap(ps[i - 1], ps[static_cast<std::size_t>(random::rng() % i)]);
  auto inside = [](const Circle& c, const PointD& p) { return abs(p - c.c) <= c.r + 1e-7 * std::max(1.0, c.r); };
  Circle c{ps[0], 0};
  for (std::size_t i = 1; i < ps.size(); i++) {
    if (inside(c, ps[i])) continue;
    c = {ps[i], 0};
    for (std::size_t j = 0; j < i; j++) {
      if (inside(c, ps[j])) continue;
      c = {(ps[i] + ps[j]) / 2.0, abs(ps[i] - ps[j]) / 2};
      for (std::size_t k = 0; k < j; k++) {
        if (inside(c, ps[k])) continue;
        if (sgn(cross(ps[j] - ps[i], ps[k] - ps[i])) == 0) {
          // 一直線上：最も離れた 2 点の円
          PointD p = ps[i], q = ps[j];
          for (const PointD& x : {ps[i], ps[j], ps[k]})
            for (const PointD& y : {ps[i], ps[j], ps[k]})
              if (norm2(x - y) > norm2(p - q)) p = x, q = y;
          c = {(p + q) / 2.0, abs(p - q) / 2};
        } else {
          c = circumcircle(ps[i], ps[j], ps[k]);
        }
      }
    }
  }
  return c;
}

/// 2 円の共通部分の面積を返す。O(1)
inline double circle_intersection_area(const Circle& a, const Circle& b) {
  double d = abs(a.c - b.c);
  if (sgn(d - (a.r + b.r)) >= 0) return 0.0;
  const double PI = std::acos(-1.0);
  if (sgn(d - std::abs(a.r - b.r)) <= 0) {
    double r = std::min(a.r, b.r);
    return PI * r * r;
  }
  auto part = [&](double r, double R) {
    double t = std::acos(std::clamp((d * d + r * r - R * R) / (2 * d * r), -1.0, 1.0));
    return r * r * (t - std::sin(2 * t) / 2);
  };
  return part(a.r, b.r) + part(b.r, a.r);
}

/// 凸多角形を有向直線 a → b で切った左側を返す。O(n)
template <typename T>
std::vector<PointD> convex_cut(const std::vector<Point2<T>>& poly, const Point2<T>& a, const Point2<T>& b) {
  std::vector<PointD> res;
  const std::size_t n = poly.size();
  for (std::size_t i = 0; i < n; i++) {
    PointD p = to_double(poly[i]), q = to_double(poly[(i + 1) % n]);
    PointD A = to_double(a), B = to_double(b);
    int sp = sgn(cross(B - A, p - A)), sq = sgn(cross(B - A, q - A));
    if (sp >= 0) res.push_back(p);
    if (sp * sq < 0) res.push_back(*line_intersection(p, q, A, B));
  }
  return res;
}

/// box から半平面（有向直線の左側）を順に切った凸多角形を返す。O(n²)
inline std::vector<PointD> half_plane_intersection(std::vector<PointD> box, const std::vector<std::pair<PointD, PointD>>& hs) {
  for (const auto& [a, b] : hs) {
    box = convex_cut(box, a, b);
    if (box.empty()) break;
  }
  return box;
}

/// 凸多角形の Minkowski 和を返す。O(n + m)
template <typename T>
std::vector<Point2<T>> minkowski_sum(std::vector<Point2<T>> P, std::vector<Point2<T>> Q) {
  auto rot = [](std::vector<Point2<T>>& v) {
    std::size_t k = 0;
    for (std::size_t i = 1; i < v.size(); i++)
      if (v[i].y < v[k].y || (v[i].y == v[k].y && v[i].x < v[k].x)) k = i;
    std::rotate(v.begin(), v.begin() + static_cast<long>(k), v.end());
  };
  if (P.empty() || Q.empty()) return {};
  rot(P), rot(Q);
  const std::size_t n = P.size(), m = Q.size();
  std::vector<Point2<T>> res;
  std::size_t i = 0, j = 0;
  while (i < n || j < m) {
    res.push_back(P[i % n] + Q[j % m]);
    Point2<T> e1 = P[(i + 1) % n] - P[i % n], e2 = Q[(j + 1) % m] - Q[j % m];
    int c = sgn(cross(e1, e2));
    if (j >= m || (i < n && c > 0)) i++;
    else if (i >= n || c < 0) j++;
    else i++, j++;
  }
  // 一直線に並んだ頂点を除く
  std::vector<Point2<T>> out;
  for (std::size_t k = 0; k < res.size(); k++) {
    const auto& prev = out.empty() ? res.back() : out.back();
    if (!out.empty() && res[k] == prev) continue;
    out.push_back(res[k]);
  }
  if (out.size() >= 3) {
    std::vector<Point2<T>> h;
    for (std::size_t k = 0; k < out.size(); k++) {
      const auto& a = out[(k + out.size() - 1) % out.size()];
      const auto& c = out[(k + 1) % out.size()];
      if (orientation(a, out[k], c) != 0) h.push_back(out[k]);
    }
    out = h;
  }
  if (!out.empty()) std::rotate(out.begin(), std::min_element(out.begin(), out.end()), out.end());
  return out;
}

namespace delaunay_detail {
using P = Point2<long long>;
using I128 = __int128;
struct Quad {
  Quad* rot = nullptr;
  Quad* o = nullptr;
  P p{std::numeric_limits<long long>::max(), std::numeric_limits<long long>::max()};
  bool mark = false;
  P& F() { return r()->p; }
  Quad*& r() { return rot->rot; }
  Quad* prev() { return rot->o->rot; }
  Quad* next() { return r()->prev(); }
};
struct Builder {
  std::deque<std::array<Quad, 4>> pool;
  Quad* freed = nullptr;  // 削除した辺の連結リスト（o でつなぐ）
  static I128 cross3(const P& o, const P& a, const P& b) { return static_cast<I128>(a.x - o.x) * (b.y - o.y) - static_cast<I128>(a.y - o.y) * (b.x - o.x); }
  // p が三角形 abc（反時計回り）の外接円の内部にあるか。p を原点に移した 3×3 行列式
  static bool circ(const P& p, const P& a, const P& b, const P& c) {
    auto d2 = [&](const P& q) { return static_cast<I128>(q.x - p.x) * (q.x - p.x) + static_cast<I128>(q.y - p.y) * (q.y - p.y); };
    return cross3(p, a, b) * d2(c) + cross3(p, b, c) * d2(a) + cross3(p, c, a) * d2(b) > 0;
  }
  Quad* make_edge(const P& orig, const P& dest) {
    Quad* r;
    if (freed) {
      r = freed;
      freed = r->o;
    } else {
      pool.emplace_back();
      auto& g = pool.back();
      for (int i = 0; i < 4; i++) g[static_cast<std::size_t>(i)].rot = &g[static_cast<std::size_t>((i + 1) & 3)];
      r = &g[0];
    }
    const P arb{std::numeric_limits<long long>::max(), std::numeric_limits<long long>::max()};
    for (int i = 0; i < 4; i++) {
      r = r->rot;
      r->p = arb;
      r->mark = false;
      r->o = (i & 1) ? r : r->r();
    }
    r->p = orig;
    r->F() = dest;
    return r;
  }
  static void splice(Quad* a, Quad* b) {
    std::swap(a->o->rot->o, b->o->rot->o);
    std::swap(a->o, b->o);
  }
  Quad* connect(Quad* a, Quad* b) {
    Quad* q = make_edge(a->F(), b->p);
    splice(q, a->next());
    splice(q->r(), b);
    return q;
  }
  void kill(Quad* e) {
    splice(e, e->prev());
    splice(e->r(), e->r()->prev());
    e->o = freed;
    freed = e;
  }
  std::pair<Quad*, Quad*> rec(const std::vector<P>& s, std::size_t lo, std::size_t hi) {
    const std::size_t n = hi - lo;
    if (n <= 3) {
      Quad* a = make_edge(s[lo], s[lo + 1]);
      Quad* b = make_edge(s[lo + 1], s[hi - 1]);
      if (n == 2) return {a, a->r()};
      splice(a->r(), b);
      I128 side = cross3(s[lo], s[lo + 1], s[lo + 2]);
      Quad* c = side ? connect(b, a) : nullptr;
      return {side < 0 ? c->r() : a, side < 0 ? c : b->r()};
    }
    auto valid = [&](Quad* e, Quad* base) { return cross3(e->F(), base->F(), base->p) > 0; };
    const std::size_t half = n / 2;
    auto [ra, A] = rec(s, lo, hi - half);
    auto [B, rb] = rec(s, hi - half, hi);
    while (true) {
      if (cross3(B->p, A->F(), A->p) < 0) {
        A = A->next();
        continue;
      }
      if (cross3(A->p, B->F(), B->p) > 0) {
        B = B->r()->o;
        continue;
      }
      break;
    }
    Quad* base = connect(B->r(), A);
    if (A->p == ra->p) ra = base->r();
    if (B->p == rb->p) rb = base;
    while (true) {
      Quad* LC = base->r()->o;
      if (valid(LC, base))
        while (circ(LC->o->F(), base->F(), base->p, LC->F())) {
          Quad* t = LC->o;
          kill(LC);
          LC = t;
        }
      Quad* RC = base->prev();
      if (valid(RC, base))
        while (circ(RC->prev()->F(), base->F(), base->p, RC->F())) {
          Quad* t = RC->prev();
          kill(RC);
          RC = t;
        }
      bool vl = valid(LC, base), vr = valid(RC, base);
      if (!vl && !vr) break;
      if (!vl || (vr && circ(RC->F(), RC->p, LC->F(), LC->p)))
        base = connect(RC, base->r());
      else
        base = connect(base->r(), LC->r());
    }
    return {ra, rb};
  }
};
}  // namespace delaunay_detail

/// Delaunay 三角形分割（反時計回りの添字 3 つ組）を返す。O(n log n)
inline std::vector<std::array<int, 3>> delaunay(const std::vector<Point2<long long>>& ps) {
  using namespace delaunay_detail;
  const std::size_t n = ps.size();
  std::vector<int> ord(n);
  std::iota(ord.begin(), ord.end(), 0);
  std::sort(ord.begin(), ord.end(), [&](int a, int b) { return ps[static_cast<std::size_t>(a)] < ps[static_cast<std::size_t>(b)]; });
  std::vector<P> s(n);
  for (std::size_t i = 0; i < n; i++) s[i] = ps[static_cast<std::size_t>(ord[i])];
  for (std::size_t i = 1; i < n; i++) assert(!(s[i] == s[i - 1]));
  std::vector<std::array<int, 3>> res;
  if (n < 3) return res;
  Builder bd;
  Quad* e = bd.rec(s, 0, n).first;
  std::vector<Quad*> q{e};
  while (Builder::cross3(e->o->F(), e->F(), e->p) < 0) e = e->o;
  std::vector<P> tri;
  auto add = [&](Quad* st) {
    Quad* c = st;
    do {
      c->mark = true;
      tri.push_back(c->p);
      q.push_back(c->r());
      c = c->next();
    } while (c != st);
  };
  add(e);
  tri.clear();
  for (std::size_t qi = 0; qi < q.size(); qi++) {
    e = q[qi];
    if (!e->mark) add(e);
  }
  // 点から元の添字へ
  auto id = [&](const P& p) {
    std::size_t k = static_cast<std::size_t>(std::lower_bound(s.begin(), s.end(), p) - s.begin());
    return ord[k];
  };
  for (std::size_t i = 0; i + 2 < tri.size(); i += 3) res.push_back({id(tri[i]), id(tri[i + 1]), id(tri[i + 2])});
  return res;
}

/// 矩形 [lo, hi] で切った各母点の Voronoi 領域を返す。O(n log n + Σ 次数²)
inline std::vector<std::vector<PointD>> voronoi(const std::vector<Point2<long long>>& ps, const PointD& lo, const PointD& hi) {
  const std::size_t n = ps.size();
  std::vector<std::vector<int>> adj(n);
  bool use_all = n <= 2;
  if (!use_all) {
    bool col = true;
    for (std::size_t i = 2; i < n && col; i++) col = orientation(ps[0], ps[1], ps[i]) == 0;
    use_all = col;
  }
  if (use_all) {
    for (std::size_t i = 0; i < n; i++)
      for (std::size_t j = 0; j < n; j++)
        if (i != j) adj[i].push_back(static_cast<int>(j));
  } else {
    for (auto& t : delaunay(ps))
      for (int k = 0; k < 3; k++) adj[static_cast<std::size_t>(t[static_cast<std::size_t>(k)])].push_back(t[static_cast<std::size_t>((k + 1) % 3)]),
                                  adj[static_cast<std::size_t>(t[static_cast<std::size_t>((k + 1) % 3)])].push_back(t[static_cast<std::size_t>(k)]);
  }
  std::vector<std::vector<PointD>> cells(n);
  for (std::size_t i = 0; i < n; i++) {
    std::sort(adj[i].begin(), adj[i].end());
    adj[i].erase(std::unique(adj[i].begin(), adj[i].end()), adj[i].end());
    std::vector<PointD> cell{{lo.x, lo.y}, {hi.x, lo.y}, {hi.x, hi.y}, {lo.x, hi.y}};
    PointD p = to_double(ps[i]);
    for (int j : adj[i]) {
      PointD q = to_double(ps[static_cast<std::size_t>(j)]);
      PointD m = (p + q) / 2.0, d = q - p;
      // 垂直二等分線の p 側：m を通り方向 (-d.y, d.x) の直線の左側
      cell = convex_cut(cell, m, m + PointD{-d.y, d.x});
      if (cell.empty()) break;
    }
    cells[i] = cell;
  }
  return cells;
}

/// (x + y, x − y) を返す（Manhattan 距離を Chebyshev 距離にする）。O(1)
template <typename T>
Point2<T> to_chebyshev(const Point2<T>& p) {
  return {p.x + p.y, p.x - p.y};
}

/// 三次元の点・ベクトル
template <typename T = long long>
struct Point3 {
  T x = T(), y = T(), z = T();
  /// 和・差・スカラー倍・比較 + − * ==。O(1)
  Point3 operator+(const Point3& o) const { return {x + o.x, y + o.y, z + o.z}; }
  Point3 operator-(const Point3& o) const { return {x - o.x, y - o.y, z - o.z}; }
  Point3 operator*(T k) const { return {x * k, y * k, z * k}; }
  bool operator==(const Point3& o) const { return x == o.x && y == o.y && z == o.z; }
};
// 初期値からの推論（C++17・C++20 共通）。int だけなら long long、double を含めば double
template <typename U>
Point3(U, U, U) -> Point3<default_coord_t<U>>;
template <typename U, typename V, typename W>
Point3(U, V, W) -> Point3<default_coord_t<U, V, W>>;
/// 内積を返す。O(1)
template <typename T>
T dot3(const Point3<T>& a, const Point3<T>& b) {
  return a.x * b.x + a.y * b.y + a.z * b.z;
}
/// 外積を返す。O(1)
template <typename T>
Point3<T> cross3(const Point3<T>& a, const Point3<T>& b) {
  return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x};
}
/// 長さを返す。O(1)
template <typename T>
double norm3(const Point3<T>& a) {
  return std::sqrt(static_cast<double>(dot3(a, a)));
}

/// 三次元凸包の面（外向き反時計回りの添字 3 つ組）を返す。O(n²)
template <typename T>
std::vector<std::array<int, 3>> convex_hull3d(const std::vector<Point3<T>>& ps) {
  const std::size_t n = ps.size();
  assert(n >= 4);
  // 同一平面上にない 4 点を先頭へ
  std::vector<int> ord(n);
  std::iota(ord.begin(), ord.end(), 0);
  auto P = [&](std::size_t i) -> const Point3<T>& { return ps[static_cast<std::size_t>(ord[i])]; };
  auto is_zero = [](T v) { return sgn(v) == 0; };
  for (std::size_t i = 1; i < n; i++)
    if (!(P(i) == P(0))) {
      std::swap(ord[1], ord[i]);
      break;
    }
  for (std::size_t i = 2; i < n; i++) {
    auto c = cross3(P(1) - P(0), P(i) - P(0));
    if (!is_zero(c.x) || !is_zero(c.y) || !is_zero(c.z)) {
      std::swap(ord[2], ord[i]);
      break;
    }
  }
  for (std::size_t i = 3; i < n; i++)
    if (!is_zero(dot3(cross3(P(1) - P(0), P(2) - P(0)), P(i) - P(0)))) {
      std::swap(ord[3], ord[i]);
      break;
    }
  assert(!is_zero(dot3(cross3(P(1) - P(0), P(2) - P(0)), P(3) - P(0))));
  struct PR {
    int a = -1, b = -1;
    void ins(int x) { (a == -1 ? a : b) = x; }
    void rem(int x) { (a == x ? a : b) = -1; }
    int cnt() const { return (a != -1) + (b != -1); }
  };
  struct F {
    Point3<T> q;
    int a, b, c;
  };
  std::vector<std::vector<PR>> E(n, std::vector<PR>(n));
  auto e = [&](int x, int y) -> PR& { return E[static_cast<std::size_t>(x)][static_cast<std::size_t>(y)]; };
  std::vector<F> fs;
  auto mf = [&](int i, int j, int k, int l) {
    Point3<T> q = cross3(P(static_cast<std::size_t>(j)) - P(static_cast<std::size_t>(i)), P(static_cast<std::size_t>(k)) - P(static_cast<std::size_t>(i)));
    if (dot3(q, P(static_cast<std::size_t>(l))) > dot3(q, P(static_cast<std::size_t>(i)))) q = q * T(-1);
    F f{q, i, j, k};
    e(f.a, f.b).ins(k), e(f.a, f.c).ins(j), e(f.b, f.c).ins(i);
    fs.push_back(f);
  };
  for (int i = 0; i < 4; i++)
    for (int j = i + 1; j < 4; j++)
      for (int k = j + 1; k < 4; k++) mf(i, j, k, 6 - i - j - k);
  for (int i = 4; i < static_cast<int>(n); i++) {
    for (std::size_t j = 0; j < fs.size(); j++) {
      F f = fs[j];
      if (sgn(dot3(f.q, P(static_cast<std::size_t>(i))) - dot3(f.q, P(static_cast<std::size_t>(f.a)))) > 0) {
        e(f.a, f.b).rem(f.c), e(f.a, f.c).rem(f.b), e(f.b, f.c).rem(f.a);
        std::swap(fs[j], fs.back());
        fs.pop_back();
        j--;
      }
    }
    const std::size_t nw = fs.size();
    for (std::size_t j = 0; j < nw; j++) {
      F f = fs[j];
      if (e(f.a, f.b).cnt() != 2) mf(f.a, f.b, i, f.c);
      if (e(f.a, f.c).cnt() != 2) mf(f.a, f.c, i, f.b);
      if (e(f.b, f.c).cnt() != 2) mf(f.b, f.c, i, f.a);
    }
  }
  std::vector<std::array<int, 3>> res;
  for (auto& f : fs) {
    if (sgn(dot3(cross3(P(static_cast<std::size_t>(f.b)) - P(static_cast<std::size_t>(f.a)), P(static_cast<std::size_t>(f.c)) - P(static_cast<std::size_t>(f.a))), f.q)) <= 0) std::swap(f.b, f.c);
    res.push_back({ord[static_cast<std::size_t>(f.a)], ord[static_cast<std::size_t>(f.b)], ord[static_cast<std::size_t>(f.c)]});
  }
  return res;
}

}  // namespace amentorimaru

// END cpp/include/geometry/circle.hpp
